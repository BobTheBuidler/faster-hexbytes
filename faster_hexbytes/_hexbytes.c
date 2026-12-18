/*
 * faster_hexbytes._hexbytes
 *
 * Hand-written C implementation of ``faster_hexbytes.main.HexBytes``.
 *
 * The class keeps the Python-level behaviour of the mypyc-compiled class it
 * replaces (same results, same exception types and messages, same pickles,
 * same instance layout, subclassable, monkeypatchable); the few deliberate
 * differences are listed at the end of this comment.  What changes is how a
 * call gets from the interpreter to the work:
 *
 *   - ``HexBytes(x)`` enters through ``tp_vectorcall``.  No argument tuple,
 *     no ``__new__`` lookup, no ``__init__`` call, no trip through
 *     ``bytes.__new__``.  The shortcut is only taken while ``__new__`` and
 *     ``__init__`` are the class's own (see hb_class_ok); otherwise the call
 *     is handed to ``type.__call__`` exactly as before.
 *   - exact ``bytes``/``str``/``int``/``bool``/``bytearray``/``memoryview``
 *     inputs are converted straight into the new object, with no temporary
 *     ``bytes``, and so are instances of bytes subclasses that do not
 *     override ``__bytes__`` (the upstream class, a HexBytes subclass, ...).
 *     Anything else (subclasses of the other types, junk, invalid hex) runs
 *     the original code, ``bytes.__new__`` and ``to_bytes``, so results and
 *     errors cannot drift.
 *   - ``__getitem__``, ``__repr__`` and ``to_0x_hex`` are C slots/methods.
 *   - Python subclasses get the same conversions from ``HexBytes.__new__``,
 *     and direct slicing / hex output whenever the subclass does not override
 *     the pieces involved.
 *
 * ``tp_new`` is deliberately NOT defined: it stays the inherited
 * ``slot_tp_new``, because a C-level ``tp_new`` would make
 * ``bytes.__new__(HexBytes, raw)`` fail CPython's "is not safe" check, and
 * that call is what ``__reduce__`` (and every existing pickle) relies on.
 *
 * Deliberate differences from the mypyc-compiled class, all outside normal use
 * (tests/core/test_reference_equivalence.py pins everything else):
 *
 *   - ``__getitem__``, ``__repr__``, ``to_0x_hex`` and ``__reduce__`` no longer
 *     take their arguments by keyword: ``hb.__getitem__(key=0)`` and
 *     ``HexBytes.to_0x_hex(self=hb)`` raise TypeError.  ``HexBytes(val=...)``
 *     and ``HexBytes.__new__(cls=..., val=...)`` still work.
 *   - calling those four with the wrong number of arguments, or unbound on an
 *     object that is not a HexBytes, still raises TypeError, but in CPython's
 *     wording for C methods instead of mypyc's.
 *   - tracebacks no longer show ``main.py`` frames for ``__new__`` and
 *     ``__getitem__``, and the class has its real docstring.
 *   - on GIL builds the class dict has ``__setattr__`` and ``__dict__`` entries
 *     of its own (see "keeping instances out of the cyclic garbage collector").
 */

#define PY_SSIZE_T_CLEAN
#include <Python.h>

#include <stdint.h>
#include <string.h>

/* SSE2 is part of the x86-64 baseline, so no runtime dispatch is needed.
   Every other target (and -DHB_NO_SIMD) uses the portable loops. */
#if !defined(HB_NO_SIMD) \
    && (defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2))
#  include <emmintrin.h>
#  define HB_SSE2 1
#else
#  define HB_SSE2 0
#endif

/*
 * HB_HEX_DIRECT_MAX: longest value (in bytes) whose hex string this module
 * builds itself when it has no SIMD encoder.  CPython 3.15 vectorised
 * bytes.hex() on x86-64 and ARM64, and the scalar loop here cannot keep up
 * with that for long values, so those go through bytes.hex() instead.  Not
 * defined (no limit) when the SSE2 encoder is compiled in, or before 3.15
 * where bytes.hex() is a scalar loop as well.
 */
#if !defined(HB_HEX_DIRECT_MAX) && !HB_SSE2 && PY_VERSION_HEX >= 0x030F0000
#  define HB_HEX_DIRECT_MAX 32
#endif

#if defined(__GNUC__) || defined(__clang__)
#  define HB_LIKELY(x) __builtin_expect(!!(x), 1)
#  define HB_UNLIKELY(x) __builtin_expect(!!(x), 0)
#  define HB_NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
#  define HB_LIKELY(x) (x)
#  define HB_UNLIKELY(x) (x)
#  define HB_NOINLINE __declspec(noinline)
#else
#  define HB_LIKELY(x) (x)
#  define HB_UNLIKELY(x) (x)
#  define HB_NOINLINE
#endif

/*
 * HB_UNTRACK: leave instances of the exact class out of the cyclic garbage
 * collector until they could take part in a reference cycle (see the comment
 * above hb_setattr).  Not used on free-threaded builds, where it measured as
 * no gain and tracking state is shared between threads.
 */
#ifndef HB_UNTRACK
#  ifdef Py_GIL_DISABLED
#    define HB_UNTRACK 0
#  else
#    define HB_UNTRACK 1
#  endif
#endif

/* ------------------------------------------------------------------------
 * module state (one interpreter, set once at import)
 * ---------------------------------------------------------------------- */

static PyTypeObject *HexBytes_Type = NULL;   /* the exact class */
static PyObject *hb_bytes_new = NULL;        /* bytes.__new__ */
static PyObject *hb_to_bytes = NULL;         /* faster_hexbytes._utils.to_bytes */
static PyObject *hb_own_new = NULL;          /* our __new__ function object */
static PyObject *hb_own_new_raw = NULL;      /* the class-dict entry that wraps it */
static PyObject *hb_bytes_hex = NULL;        /* bytes.hex descriptor */
static PyObject *hb_bytes_dunder = NULL;     /* bytes.__bytes__ descriptor, or NULL (3.10) */
static PyObject *hb_str_hex = NULL;
static PyObject *hb_str_new = NULL;
static PyObject *hb_str_bytes = NULL;
static PyObject *hb_str_module = NULL;
static PyObject *hb_str_qualname = NULL;
static PyObject *hb_kw_cls = NULL;
static PyObject *hb_kw_val = NULL;
static PyObject *hb_kwtuple = NULL;
static newfunc hb_saved_tp_new = NULL;
static Py_ssize_t hb_dictoffset = 0;         /* tp_dictoffset when the dict lives in the object */
static int hb_inobj_dict = 0;                /* 3.10/3.11: __dict__ slot at the end of the object */
static int hb_fast_enabled = 0;              /* layout recognised and fast paths not disabled */
#if HB_UNTRACK
static PyObject *hb_base_dict_descr = NULL;  /* hexbytes.HexBytes.__dict__['__dict__'] */
#endif

/* ------------------------------------------------------------------------
 * small helpers
 * ---------------------------------------------------------------------- */

static inline void
hb_set_hash(PyObject *op, Py_hash_t h)
{
    _Py_COMP_DIAG_PUSH
    _Py_COMP_DIAG_IGNORE_DEPR_DECLS
    ((PyBytesObject *)op)->ob_shash = h;
    _Py_COMP_DIAG_POP
}

static inline Py_hash_t
hb_get_hash(PyObject *op)
{
    Py_hash_t h;
    _Py_COMP_DIAG_PUSH
    _Py_COMP_DIAG_IGNORE_DEPR_DECLS
#ifdef Py_GIL_DISABLED
    h = _Py_atomic_load_ssize_relaxed(&((PyBytesObject *)op)->ob_shash);
#else
    h = ((PyBytesObject *)op)->ob_shash;
#endif
    _Py_COMP_DIAG_POP
    return h;
}

/* Port of mypyc's CPy_TypeError so messages stay byte-identical. */
static PyObject *
hb_get_type_name(PyObject *type)
{
    PyObject *module = NULL, *name = NULL, *full = NULL;

    module = PyObject_GetAttr(type, hb_str_module);
    if (!module || !PyUnicode_Check(module)) {
        goto out;
    }
    name = PyObject_GetAttr(type, hb_str_qualname);
    if (!name || !PyUnicode_Check(name)) {
        goto out;
    }
    if (PyUnicode_CompareWithASCIIString(module, "builtins") == 0) {
        Py_INCREF(name);
        full = name;
    }
    else {
        full = PyUnicode_FromFormat("%U.%U", module, name);
    }
out:
    Py_XDECREF(module);
    Py_XDECREF(name);
    return full;
}

static PyObject *
hb_format_type_name(PyObject *value)
{
    if (value == Py_None) {
        return PyUnicode_FromString("None");
    }
    if (!PyTuple_CheckExact(value)) {
        return hb_get_type_name((PyObject *)Py_TYPE(value));
    }
    if (PyTuple_GET_SIZE(value) > 10) {
        return PyUnicode_FromFormat("tuple[<%d items>]", (int)PyTuple_GET_SIZE(value));
    }
    PyObject *output = PyUnicode_FromString("tuple[");
    if (!output) {
        return NULL;
    }
    for (Py_ssize_t i = 0; i < PyTuple_GET_SIZE(value); i++) {
        PyObject *s = hb_format_type_name(PyTuple_GET_ITEM(value, i));
        if (!s) {
            Py_DECREF(output);
            return NULL;
        }
        PyObject *next = PyUnicode_FromFormat(
            "%U%U%s", output, s, i + 1 == PyTuple_GET_SIZE(value) ? "]" : ", ");
        Py_DECREF(output);
        Py_DECREF(s);
        if (!next) {
            return NULL;
        }
        output = next;
    }
    return output;
}

static HB_NOINLINE void
hb_type_error(const char *expected, PyObject *value)
{
    PyObject *out = hb_format_type_name(value);
    if (out) {
        PyErr_Format(PyExc_TypeError, "%s object expected; got %U", expected, out);
        Py_DECREF(out);
    }
    else {
        PyErr_Format(PyExc_TypeError,
                     "%s object expected; and errored formatting real type!", expected);
    }
}

/* ------------------------------------------------------------------------
 * "is the class still as we made it?" checks
 *
 * HexBytes is an ordinary mutable class: `HexBytes.__init__ = f`,
 * `HexBytes.hex = g`, or the same on the upstream base class, must keep
 * working.  Each shortcut therefore re-checks the few class attributes it
 * skips over.  CPython bumps a type's version tag whenever the type or one of
 * its bases is modified, so a successful check is remembered for as long as
 * the tag stays the same and the common case costs one comparison.
 *
 * A class can run out of version tags (3.13+ stops handing them out after a
 * class has been modified 1000 times).  The checks then run on every call;
 * they are kept small for that reason: slot comparisons plus one MRO lookup.
 * ---------------------------------------------------------------------- */

enum { HB_CHECK_CTOR = 0, HB_CHECK_HEX = 1 };
static unsigned int hb_verified_tag[2] = {0, 0};   /* tag each check last passed for */

static inline unsigned int
hb_current_tag(void)
{
#if PY_VERSION_HEX < 0x030C0000
    /* before 3.12 a stale tag value can outlive the "valid" flag */
    if (!(HexBytes_Type->tp_flags & Py_TPFLAGS_VALID_VERSION_TAG)) {
        return 0;
    }
#endif
#ifdef Py_GIL_DISABLED
    return _Py_atomic_load_uint_relaxed(&HexBytes_Type->tp_version_tag);
#else
    return HexBytes_Type->tp_version_tag;
#endif
}

/* the class-dict entry `name` resolves to through the MRO (borrowed, may be NULL) */
static inline PyObject *
hb_class_entry(PyObject *name)
{
    PyObject *entry = _PyType_Lookup(HexBytes_Type, name);
    if (HB_UNLIKELY(entry == NULL && PyErr_Occurred())) {
        PyErr_Clear();
    }
    return entry;
}

static HB_NOINLINE int
hb_verify(int which)
{
    PyTypeObject *tp = HexBytes_Type;
    if (!hb_fast_enabled) {
        return 0;
    }
#if PY_VERSION_HEX >= 0x030C0000
    (void)PyUnstable_Type_AssignVersionTag(tp);
#else
    (void)hb_class_entry(hb_str_new);   /* any lookup assigns a tag as a side effect */
#endif
    unsigned int before = hb_current_tag();
    int ok;
    if (which == HB_CHECK_CTOR) {
        /* HexBytes(x) is `HexBytes.__new__(HexBytes, x)` and nothing else */
        ok = tp->tp_init == PyBaseObject_Type.tp_init
            && tp->tp_new == hb_saved_tp_new
            && hb_class_entry(hb_str_new) == hb_own_new_raw;
    }
    else {
        /* `self.hex()` on an instance without a shadowing attribute is bytes.hex(self) */
        ok = tp->tp_getattro == PyObject_GenericGetAttr
            && hb_class_entry(hb_str_hex) == hb_bytes_hex;
    }
    unsigned int after = hb_current_tag();
    if (ok && before != 0 && before == after) {
#ifdef Py_GIL_DISABLED
        _Py_atomic_store_uint_relaxed(&hb_verified_tag[which], before);
#else
        hb_verified_tag[which] = before;
#endif
    }
    return ok;
}

static inline int
hb_class_ok(int which)
{
    unsigned int tag = hb_current_tag();
#ifdef Py_GIL_DISABLED
    unsigned int good = _Py_atomic_load_uint_relaxed(&hb_verified_tag[which]);
#else
    unsigned int good = hb_verified_tag[which];
#endif
    if (HB_LIKELY(tag != 0 && tag == good)) {
        return 1;
    }
    return hb_verify(which);
}

/*
 * 1 when the instance's own __dict__ certainly does not shadow `name`.
 * (Instances of bytes subclasses never keep attributes anywhere else: the
 * "inline values" of 3.13+ need a fixed-size object.)
 */
static inline int
hb_no_instance_attr(PyObject *self, PyObject *name)
{
    PyObject **dictptr = _PyObject_GetDictPtr(self);
    if (dictptr == NULL) {
        return 1;
    }
#ifdef Py_GIL_DISABLED
    /* another thread may swap the dict under us: only "no dict" is safe */
    (void)name;
    return _Py_atomic_load_ptr_relaxed(dictptr) == NULL;
#else
    PyObject *dict = *dictptr;
    if (HB_LIKELY(dict == NULL)) {
        return 1;
    }
    int has = PyDict_Contains(dict, name);
    if (has < 0) {
        PyErr_Clear();
        return 0;
    }
    return !has;
#endif
}

/*
 * 1 when `bytes(x)` and `bytes.__new__(cls, x)` simply copy the buffer of an
 * instance `x` of the bytes subclass `vt`: its `__bytes__` is the builtin one
 * (3.11+), or, on 3.10 where bytes has no `__bytes__`, the class has neither
 * `__bytes__` nor `__index__` and still exports bytes' own buffer.
 */
static inline int
hb_plain_bytes_copy(PyTypeObject *vt)
{
    PyObject *dunder = _PyType_Lookup(vt, hb_str_bytes);   /* borrowed */
    if (HB_UNLIKELY(dunder == NULL && PyErr_Occurred())) {
        PyErr_Clear();
        return 0;
    }
    if (hb_bytes_dunder != NULL) {
        return dunder == hb_bytes_dunder;
    }
    return dunder == NULL
        && (vt->tp_as_number == NULL || vt->tp_as_number->nb_index == NULL)
        && vt->tp_as_buffer != NULL
        && vt->tp_as_buffer->bf_getbuffer == PyBytes_Type.tp_as_buffer->bf_getbuffer;
}

/*
 * 1 when `bytes.__new__(cls, raw)` is nothing more than `cls->tp_alloc(cls, n)`
 * plus a copy for this subclass, i.e. when every check that call makes would
 * pass: `cls` is a type, a subclass of bytes (here: of HexBytes), and the
 * nearest base that is not a Python-level class is bytes itself.
 */
static inline int
hb_plain_subclass(PyObject *cls)
{
    if (HB_UNLIKELY(!PyType_Check(cls))) {
        return 0;
    }
    PyTypeObject *tp = (PyTypeObject *)cls;
    if (HB_UNLIKELY(!PyType_IsSubtype(tp, HexBytes_Type))) {
        return 0;
    }
    PyTypeObject *sb = tp;
    while (sb != NULL && sb->tp_new == hb_saved_tp_new) {
        sb = sb->tp_base;
    }
    return sb != NULL && sb->tp_new == PyBytes_Type.tp_new;
}

/*
 * 1 when calling `cls(x)` does nothing but run `HexBytes.__new__(cls, x)`:
 * the metaclass is `type` itself, `__new__` is ours and `__init__` is
 * object's.
 */
static inline int
hb_plain_ctor(PyTypeObject *cls)
{
    return Py_TYPE(cls) == &PyType_Type
        && cls->tp_new == hb_saved_tp_new
        && cls->tp_init == PyBaseObject_Type.tp_init
        && cls->tp_vectorcall == NULL
        && _PyType_Lookup(cls, hb_str_new) == hb_own_new_raw;
}

/* ------------------------------------------------------------------------
 * allocation
 * ---------------------------------------------------------------------- */

static inline void
hb_maybe_track(PyObject *op)
{
#if HB_UNTRACK
    (void)op;
#else
    PyObject_GC_Track(op);
#endif
}

/*
 * New exact-class instance with room for `n` bytes.  The data area is NOT
 * initialised; the terminating NUL, the cached hash and (where it lives in the
 * object) the __dict__ slot are.
 */
static inline PyObject *
hb_alloc(Py_ssize_t n)
{
    PyBytesObject *op = PyObject_GC_NewVar(PyBytesObject, HexBytes_Type, n);
    if (HB_UNLIKELY(op == NULL)) {
        return NULL;
    }
    hb_set_hash((PyObject *)op, -1);
    op->ob_sval[n] = '\0';
    if (hb_inobj_dict) {
        size_t size = _PyObject_VAR_SIZE(HexBytes_Type, n);
        *(PyObject **)((char *)op + (Py_ssize_t)size + hb_dictoffset) = NULL;
    }
    hb_maybe_track((PyObject *)op);
    return (PyObject *)op;
}

/*
 * New instance with room for `n` bytes; `sub` is NULL for the exact class.
 * For a subclass this is the allocation `bytes.__new__(sub, raw)` performs:
 * zero-filled and, like every instance of a Python subclass, GC-tracked.
 *
 * Callers may still decide the input is not theirs and drop the object again,
 * which is only unobservable while the class has no finaliser; see
 * hb_construct_impl.
 */
static inline PyObject *
hb_alloc_for(PyTypeObject *sub, Py_ssize_t n)
{
    if (sub == NULL) {
        return hb_alloc(n);
    }
    PyObject *op = sub->tp_alloc(sub, n);
    if (HB_LIKELY(op != NULL)) {
        hb_set_hash(op, -1);
    }
    return op;
}

/*
 * tp_alloc.  `bytes.__new__(HexBytes, raw)` (unpickling, subclass-free direct
 * calls) allocates through here.  Same contract as PyType_GenericAlloc: the
 * whole object body is zeroed.  Python subclasses do not inherit this slot
 * (type() always installs PyType_GenericAlloc), so they stay GC-tracked.
 */
static PyObject *
hb_tp_alloc(PyTypeObject *type, Py_ssize_t nitems)
{
    if (HB_LIKELY(type == HexBytes_Type && hb_fast_enabled)) {
        PyBytesObject *op = PyObject_GC_NewVar(PyBytesObject, type, nitems);
        if (op == NULL) {
            return NULL;
        }
        size_t size = _PyObject_VAR_SIZE(type, nitems);
        memset((char *)op + sizeof(PyVarObject), 0, size - sizeof(PyVarObject));
        hb_maybe_track((PyObject *)op);
        return (PyObject *)op;
    }
    return PyType_GenericAlloc(type, nitems);
}

/* ------------------------------------------------------------------------
 * hex kernels
 * ---------------------------------------------------------------------- */

#define XX 0xFF
static const unsigned char hb_hexval[256] = {
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  XX, XX, XX, XX, XX, XX,
    XX, 10, 11, 12, 13, 14, 15, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, 10, 11, 12, 13, 14, 15, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
    XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX, XX,
};
#undef XX

static const char hb_hexdigits[] = "0123456789abcdef";

/*
 * Decode 2*nbytes hex characters into nbytes bytes.  Returns 1 on success and
 * 0 when any character is not in [0-9a-fA-F] (output is then garbage).
 */
static inline int
hb_hex_decode(unsigned char *out, const unsigned char *in, Py_ssize_t nbytes)
{
    unsigned int bad = 0;
#if HB_SSE2
    if (nbytes >= 8) {
        const __m128i c_zero = _mm_set1_epi8('0');
        const __m128i c_a = _mm_set1_epi8('a');
        const __m128i c_20 = _mm_set1_epi8(0x20);
        const __m128i c_9 = _mm_set1_epi8(9);
        const __m128i c_5 = _mm_set1_epi8(5);
        const __m128i c_10 = _mm_set1_epi8(10);
        const __m128i lo_nibble = _mm_set1_epi16(0x00F0);
        __m128i valid = _mm_set1_epi8((char)0xFF);
        do {
            __m128i v = _mm_loadu_si128((const __m128i *)in);
            /* '0'..'9' -> 0..9 */
            __m128i d = _mm_sub_epi8(v, c_zero);
            __m128i is_digit = _mm_cmpeq_epi8(_mm_min_epu8(d, c_9), d);
            /* 'a'..'f' and 'A'..'F' -> 0..5 */
            __m128i a = _mm_sub_epi8(_mm_or_si128(v, c_20), c_a);
            __m128i is_alpha = _mm_cmpeq_epi8(_mm_min_epu8(a, c_5), a);
            __m128i nib = _mm_or_si128(_mm_and_si128(is_digit, d),
                                       _mm_and_si128(is_alpha, _mm_add_epi8(a, c_10)));
            valid = _mm_and_si128(valid, _mm_or_si128(is_digit, is_alpha));
            /* each 16-bit lane holds hi | lo << 8; fold to (hi << 4) | lo */
            __m128i folded = _mm_or_si128(
                _mm_and_si128(_mm_slli_epi16(nib, 4), lo_nibble), _mm_srli_epi16(nib, 8));
            _mm_storel_epi64((__m128i *)out, _mm_packus_epi16(folded, folded));
            in += 16;
            out += 8;
            nbytes -= 8;
        } while (nbytes >= 8);
        bad = (_mm_movemask_epi8(valid) != 0xFFFF) ? 0xFFu : 0u;
    }
#endif
    for (Py_ssize_t i = 0; i < nbytes; i++) {
        unsigned int hi = hb_hexval[in[2 * i]];
        unsigned int lo = hb_hexval[in[2 * i + 1]];
        bad |= hi | lo;
        out[i] = (unsigned char)((hi << 4) | lo);
    }
    return bad <= 15;
}

/* Encode n bytes as 2*n lowercase hex characters. */
static inline void
hb_hex_encode(unsigned char *out, const unsigned char *in, Py_ssize_t n)
{
#if HB_SSE2
    if (n >= 16) {
        const __m128i mask = _mm_set1_epi8(0x0F);
        const __m128i c_zero = _mm_set1_epi8('0');
        const __m128i c_9 = _mm_set1_epi8(9);
        const __m128i c_alpha = _mm_set1_epi8('a' - '0' - 10);
        do {
            __m128i v = _mm_loadu_si128((const __m128i *)in);
            __m128i hi = _mm_and_si128(_mm_srli_epi16(v, 4), mask);
            __m128i lo = _mm_and_si128(v, mask);
            hi = _mm_add_epi8(_mm_add_epi8(hi, c_zero),
                              _mm_and_si128(_mm_cmpgt_epi8(hi, c_9), c_alpha));
            lo = _mm_add_epi8(_mm_add_epi8(lo, c_zero),
                              _mm_and_si128(_mm_cmpgt_epi8(lo, c_9), c_alpha));
            _mm_storeu_si128((__m128i *)out, _mm_unpacklo_epi8(hi, lo));
            _mm_storeu_si128((__m128i *)(out + 16), _mm_unpackhi_epi8(hi, lo));
            in += 16;
            out += 32;
            n -= 16;
        } while (n >= 16);
    }
#endif
    for (Py_ssize_t i = 0; i < n; i++) {
        out[2 * i] = (unsigned char)hb_hexdigits[in[i] >> 4];
        out[2 * i + 1] = (unsigned char)hb_hexdigits[in[i] & 0x0F];
    }
}

/* ------------------------------------------------------------------------
 * construction
 * ---------------------------------------------------------------------- */

/*
 * The original algorithm, called through the same objects the mypyc class
 * used.  Every input the direct converters below decline ends up here, so
 * results and exceptions are the originals by construction.
 */
static HB_NOINLINE PyObject *
hb_new_generic(PyObject *cls, PyObject *val)
{
    PyObject *res;
    if ((PyObject *)Py_TYPE(val) == cls) {
        res = Py_NewRef(val);
    }
    else if (PyBytes_Check(val)) {
        PyObject *stack[2] = {cls, val};
        res = PyObject_Vectorcall(hb_bytes_new, stack, 2, NULL);
    }
    else {
        PyObject *raw = PyObject_CallOneArg(hb_to_bytes, val);
        if (raw == NULL) {
            return NULL;
        }
        PyObject *stack[2] = {cls, raw};
        res = PyObject_Vectorcall(hb_bytes_new, stack, 2, NULL);
        Py_DECREF(raw);
    }
    if (res == NULL) {
        return NULL;
    }
    if (HB_UNLIKELY(!PyObject_TypeCheck(res, HexBytes_Type))) {
        hb_type_error("faster_hexbytes.main.HexBytes", res);
        Py_DECREF(res);
        return NULL;
    }
    return res;
}

/* exact str -> new instance; NULL without an exception means "not handled" */
static inline PyObject *
hb_from_str(PyTypeObject *sub, PyObject *s)
{
#if PY_VERSION_HEX < 0x030C0000
    if (HB_UNLIKELY(!PyUnicode_IS_READY(s))) {
        return NULL;
    }
#endif
    if (HB_UNLIKELY(PyUnicode_KIND(s) != PyUnicode_1BYTE_KIND)) {
        return NULL;   /* contains a character above U+00FF: never valid hex */
    }
    const unsigned char *p = PyUnicode_1BYTE_DATA(s);
    Py_ssize_t len = PyUnicode_GET_LENGTH(s);
    if (len >= 2 && p[0] == '0' && (p[1] | 0x20) == 'x') {
        p += 2;
        len -= 2;
    }
    Py_ssize_t n = (len + 1) >> 1;
    PyObject *op = hb_alloc_for(sub, n);
    if (HB_UNLIKELY(op == NULL)) {
        return NULL;   /* MemoryError is set */
    }
    unsigned char *out = (unsigned char *)PyBytes_AS_STRING(op);
    if (len & 1) {
        /* odd length: left-pad with a zero nibble */
        unsigned int lo = hb_hexval[*p++];
        if (HB_UNLIKELY(lo > 15)) {
            goto invalid;
        }
        *out++ = (unsigned char)lo;
        len--;
    }
    if (HB_LIKELY(hb_hex_decode(out, p, len >> 1))) {
        return op;
    }
invalid:
    Py_DECREF(op);
    return NULL;
}

static inline PyObject *
hb_from_buffer(PyTypeObject *sub, const char *data, Py_ssize_t n)
{
    PyObject *op = hb_alloc_for(sub, n);
    if (HB_LIKELY(op != NULL)) {
        memcpy(PyBytes_AS_STRING(op), data, (size_t)n);
    }
    return op;
}

/* exact int -> new instance; NULL without an exception means "not handled" */
static inline PyObject *
hb_from_int(PyTypeObject *sub, PyObject *val)
{
    int overflow = 0;
    long long sv = PyLong_AsLongLongAndOverflow(val, &overflow);
    if (overflow == 0) {
        if (HB_UNLIKELY(sv < 0)) {
            return NULL;   /* negative (or error): the original raises */
        }
        unsigned long long u = (unsigned long long)sv;
        Py_ssize_t n = 1;
        for (unsigned long long t = u >> 8; t; t >>= 8) {
            n++;
        }
        PyObject *op = hb_alloc_for(sub, n);
        if (HB_LIKELY(op != NULL)) {
            unsigned char *out = (unsigned char *)PyBytes_AS_STRING(op);
            for (Py_ssize_t i = n - 1; i >= 0; i--) {
                out[i] = (unsigned char)(u & 0xFF);
                u >>= 8;
            }
        }
        return op;
    }
    if (overflow < 0) {
        return NULL;   /* large negative: the original raises */
    }
#if PY_VERSION_HEX >= 0x030D0000
    {
        /*
         * PyLong_AsNativeBytes fills the whole buffer it is handed, so the
         * value is written right-aligned into `buf` using a small window
         * first: 33 bytes hold everything below 2**256 plus the extra byte
         * the function may ask for.  Wider values get the full 64 bytes.
         */
        enum { HB_INT_BUF = 64, HB_INT_FIRST = 33 };
        const int flags = Py_ASNATIVEBYTES_BIG_ENDIAN | Py_ASNATIVEBYTES_UNSIGNED_BUFFER;
        unsigned char buf[HB_INT_BUF];
        Py_ssize_t size = HB_INT_FIRST;
        Py_ssize_t need = PyLong_AsNativeBytes(val, buf + (HB_INT_BUF - HB_INT_FIRST),
                                               HB_INT_FIRST, flags);
        if (need > HB_INT_FIRST) {
            /* the size reported for a too-small buffer includes a byte for the
               sign, so a 512-bit value reports 65 here and 64 below */
            if (need > HB_INT_BUF + 1) {
                return NULL;   /* wider than 512 bits: let the original handle it */
            }
            size = HB_INT_BUF;
            need = PyLong_AsNativeBytes(val, buf, HB_INT_BUF, flags);
        }
        if (need < 0) {
            PyErr_Clear();
            return NULL;
        }
        if (need > size) {
            return NULL;   /* 513..519 bits: did not fit after all */
        }
        /* `need` bytes are enough for the value, so everything before them in
           the window is zero; it can still be one more than the minimum */
        Py_ssize_t skip = HB_INT_BUF - (need > 0 ? need : size);
        while (skip < HB_INT_BUF - 1 && buf[skip] == 0) {
            skip++;
        }
        return hb_from_buffer(sub, (const char *)buf + skip, HB_INT_BUF - skip);
    }
#else
    {
        size_t nbits = _PyLong_NumBits(val);
        if (nbits == (size_t)-1 && PyErr_Occurred()) {
            PyErr_Clear();
            return NULL;
        }
        Py_ssize_t n = (Py_ssize_t)((nbits + 7) / 8);
        PyObject *op = hb_alloc_for(sub, n);
        if (op == NULL) {
            return NULL;
        }
        if (_PyLong_AsByteArray((PyLongObject *)val,
                                (unsigned char *)PyBytes_AS_STRING(op), (size_t)n,
                                0 /* big endian */, 0 /* unsigned */) < 0) {
            PyErr_Clear();
            Py_DECREF(op);
            return NULL;
        }
        return op;
    }
#endif
}

/* exact memoryview (or, on free-threaded builds, bytearray) through the buffer API */
static inline PyObject *
hb_from_exporter(PyTypeObject *sub, PyObject *val)
{
    Py_buffer view;
    if (PyObject_GetBuffer(val, &view, PyBUF_FULL_RO) < 0) {
        PyErr_Clear();
        return NULL;   /* e.g. released memoryview: the original raises */
    }
    PyObject *op = hb_alloc_for(sub, view.len);
    if (op != NULL
        && PyBuffer_ToContiguous(PyBytes_AS_STRING(op), &view, view.len, 'C') < 0) {
        PyErr_Clear();
        Py_CLEAR(op);
        PyBuffer_Release(&view);
        return NULL;
    }
    PyBuffer_Release(&view);
    return op;
}

/*
 * HexBytes.__new__(cls, val), with `sub` NULL when cls is the exact class and
 * otherwise a subclass that passed hb_plain_subclass().  Equivalent to the
 * original body (`type(val) is cls` / `bytes.__new__(cls, to_bytes(val))`)
 * for every input; only the route differs.
 */
static inline PyObject *
hb_construct_impl(PyTypeObject *sub, PyObject *val)
{
    PyTypeObject *cls = (sub != NULL) ? sub : HexBytes_Type;
    PyTypeObject *vt = Py_TYPE(val);
    PyObject *op = NULL;

    if (vt == cls) {
        return Py_NewRef(val);
    }
    /*
     * The converters allocate first and may then find out the input is not
     * theirs (invalid hex, say) and drop the object.  The original never
     * created an object in that case, so a class with a `__del__` would see
     * the difference: such classes always take the original route.
     */
    if (HB_UNLIKELY(!hb_fast_enabled || cls->tp_finalize != NULL || cls->tp_del != NULL)) {
        goto generic;
    }
    if (vt == &PyUnicode_Type) {
        op = hb_from_str(sub, val);
    }
    else if (vt == &PyBytes_Type) {
        op = hb_from_buffer(sub, PyBytes_AS_STRING(val), PyBytes_GET_SIZE(val));
        if (HB_LIKELY(op != NULL)) {
            hb_set_hash(op, hb_get_hash(val));
        }
        return op;
    }
    else if (vt == &PyLong_Type) {
        op = hb_from_int(sub, val);
    }
    else if (vt == &PyBool_Type) {
        op = hb_alloc_for(sub, 1);
        if (HB_LIKELY(op != NULL)) {
            PyBytes_AS_STRING(op)[0] = (val == Py_True);
        }
        return op;
    }
    else if (vt == &PyByteArray_Type) {
#ifdef Py_GIL_DISABLED
        op = hb_from_exporter(sub, val);
#else
        return hb_from_buffer(sub, PyByteArray_AS_STRING(val), PyByteArray_GET_SIZE(val));
#endif
    }
    else if (vt == &PyMemoryView_Type) {
        op = hb_from_exporter(sub, val);
    }
    else if (PyBytes_Check(val) && hb_plain_bytes_copy(vt)) {
        /* an instance of some bytes subclass (upstream hexbytes.HexBytes, one
           of our subclasses, ...): bytes.__new__(cls, val) copies its buffer */
        return hb_from_buffer(sub, PyBytes_AS_STRING(val), PyBytes_GET_SIZE(val));
    }
    if (op != NULL) {
        return op;
    }
    if (HB_UNLIKELY(PyErr_Occurred())) {
        return NULL;
    }
generic:
    return hb_new_generic((PyObject *)cls, val);
}

static inline PyObject *
hb_construct(PyObject *val)
{
    return hb_construct_impl(NULL, val);
}

static HB_NOINLINE PyObject *
hb_construct_sub(PyTypeObject *sub, PyObject *val)
{
    return hb_construct_impl(sub, val);
}

/* --- argument parsing for __new__, a port of mypyc's parser for "OO:__call__" --- */

static PyObject *
hb_find_keyword(PyObject *kwnames, PyObject *const *kwstack, PyObject *key)
{
    Py_ssize_t n = PyTuple_GET_SIZE(kwnames);
    for (Py_ssize_t i = 0; i < n; i++) {
        if (PyTuple_GET_ITEM(kwnames, i) == key) {
            return kwstack[i];
        }
    }
    for (Py_ssize_t i = 0; i < n; i++) {
        PyObject *kwname = PyTuple_GET_ITEM(kwnames, i);
        if (PyUnicode_Check(kwname) && PyUnicode_Compare(kwname, key) == 0) {
            return kwstack[i];
        }
    }
    return NULL;
}

static HB_NOINLINE int
hb_parse_new_args(PyObject *const *args, Py_ssize_t nargs, PyObject *kwnames,
                  PyObject **out)
{
    static const char fname[] = "__call__";
    PyObject *const keywords[2] = {hb_kw_cls, hb_kw_val};
    Py_ssize_t nkwargs = kwnames ? PyTuple_GET_SIZE(kwnames) : 0;
    PyObject *const *kwstack = args + nargs;

    if (nargs + nkwargs > 2) {
        PyErr_Format(PyExc_TypeError, "%.200s() takes at most %d %sargument%s (%zd given)",
                     fname, 2, (nargs == 0) ? "keyword " : "", "s", nargs + nkwargs);
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        PyObject *current = NULL;
        if (i < nargs) {
            current = args[i];
        }
        else if (nkwargs) {
            current = hb_find_keyword(kwnames, kwstack, keywords[i]);
            if (current) {
                --nkwargs;
            }
        }
        if (current) {
            out[i] = current;
            continue;
        }
        PyErr_Format(PyExc_TypeError, "%.200s() missing required argument '%U' (pos %d)",
                     fname, keywords[i], i + 1);
        return 0;
    }
    if (nkwargs > 0) {
        for (int i = 0; i < Py_MIN(nargs, 2); i++) {
            if (hb_find_keyword(kwnames, kwstack, keywords[i])) {
                PyErr_Format(PyExc_TypeError,
                             "argument for %.200s() given by name ('%U') and position (%d)",
                             fname, keywords[i], i + 1);
                return 0;
            }
        }
        for (Py_ssize_t j = 0; j < PyTuple_GET_SIZE(kwnames); j++) {
            PyObject *keyword = PyTuple_GET_ITEM(kwnames, j);
            int match = PySequence_Contains(hb_kwtuple, keyword);
            if (match <= 0) {
                if (!match) {
                    PyErr_Format(PyExc_TypeError,
                                 "'%S' is an invalid keyword argument for %.200s()",
                                 keyword, fname);
                }
                return 0;
            }
        }
    }
    return 1;
}

/* HexBytes.__new__(cls, val) -- a static method, as in the original class */
static PyObject *
hb_new(PyObject *Py_UNUSED(null), PyObject *const *args, Py_ssize_t nargs, PyObject *kwnames)
{
    PyObject *parsed[2];
    if (HB_LIKELY(kwnames == NULL && nargs == 2)) {
        parsed[0] = args[0];
        parsed[1] = args[1];
    }
    else if (!hb_parse_new_args(args, nargs, kwnames, parsed)) {
        return NULL;
    }
    if (HB_LIKELY(parsed[0] == (PyObject *)HexBytes_Type)) {
        return hb_construct(parsed[1]);
    }
    if (HB_LIKELY(hb_plain_subclass(parsed[0]))) {
        return hb_construct_sub((PyTypeObject *)parsed[0], parsed[1]);
    }
    return hb_new_generic(parsed[0], parsed[1]);
}

/* type.__call__(HexBytes, *args, **kwargs), spelled out */
static HB_NOINLINE PyObject *
hb_type_call_slow(PyObject *type, PyObject *const *args, size_t nargsf, PyObject *kwnames)
{
    Py_ssize_t nargs = PyVectorcall_NARGS(nargsf);
    PyObject *kwargs = NULL, *res = NULL;
    PyObject *tuple = PyTuple_New(nargs);
    if (tuple == NULL) {
        return NULL;
    }
    for (Py_ssize_t i = 0; i < nargs; i++) {
        PyTuple_SET_ITEM(tuple, i, Py_NewRef(args[i]));
    }
    if (kwnames != NULL && PyTuple_GET_SIZE(kwnames) > 0) {
        kwargs = PyDict_New();
        if (kwargs == NULL) {
            goto done;
        }
        for (Py_ssize_t i = 0; i < PyTuple_GET_SIZE(kwnames); i++) {
            if (PyDict_SetItem(kwargs, PyTuple_GET_ITEM(kwnames, i), args[nargs + i]) < 0) {
                goto done;
            }
        }
    }
    if (Py_EnterRecursiveCall(" while calling a Python object")) {
        goto done;
    }
    res = PyType_Type.tp_call(type, tuple, kwargs);
    Py_LeaveRecursiveCall();
done:
    Py_DECREF(tuple);
    Py_XDECREF(kwargs);
    return res;
}

/* HexBytes(...) */
static PyObject *
hb_vectorcall(PyObject *type, PyObject *const *args, size_t nargsf, PyObject *kwnames)
{
    if (HB_LIKELY(kwnames == NULL && PyVectorcall_NARGS(nargsf) == 1
                  && hb_class_ok(HB_CHECK_CTOR))) {
        return hb_construct(args[0]);
    }
    return hb_type_call_slow(type, args, nargsf, kwnames);
}

/* ------------------------------------------------------------------------
 * __getitem__
 * ---------------------------------------------------------------------- */

/* the tail of the original method: what to do with `bytes.__getitem__`'s result */
static PyObject *
hb_wrap_item(PyObject *self, PyObject *key, PyObject *item)
{
    PyObject *res;
    PyTypeObject *cls = Py_TYPE(self);
    if (cls == HexBytes_Type && PySlice_Check(key)) {
        /* skips __init__, as the original does */
        PyObject *stack[2] = {(PyObject *)HexBytes_Type, item};
        res = PyObject_Vectorcall(hb_bytes_new, stack, 2, NULL);
    }
    else {
        res = PyObject_CallOneArg((PyObject *)cls, item);
    }
    Py_DECREF(item);
    if (res != NULL && HB_UNLIKELY(!PyObject_TypeCheck(res, HexBytes_Type))) {
        hb_type_error("faster_hexbytes.main.HexBytes", res);
        Py_DECREF(res);
        return NULL;
    }
    return res;
}

static inline void
hb_copy_slice(char *dst, const char *src, Py_ssize_t start, Py_ssize_t step, Py_ssize_t n)
{
    if (step == 1) {
        memcpy(dst, src + start, (size_t)n);
    }
    else {
        size_t cur = (size_t)start;
        for (Py_ssize_t i = 0; i < n; i++, cur += (size_t)step) {
            dst[i] = src[cur];
        }
    }
}

static PyObject *
hb_subscript(PyObject *self, PyObject *key)
{
    if (!PySlice_Check(key) || HB_UNLIKELY(!hb_fast_enabled)) {
        PyObject *item = PyBytes_Type.tp_as_mapping->mp_subscript(self, key);
        if (item == NULL || PyLong_Check(item)) {
            return item;
        }
        return hb_wrap_item(self, key, item);
    }

    /* a slice: evaluate it first (this can run arbitrary __index__ code), and
       only then look at the class, in the order the original does */
    Py_ssize_t start, stop, step;
    if (PySlice_Unpack(key, &start, &stop, &step) < 0) {
        return NULL;
    }
    Py_ssize_t n = PySlice_AdjustIndices(PyBytes_GET_SIZE(self), &start, &stop, step);
    if (n < 0) {
        n = 0;
    }
    const char *src = PyBytes_AS_STRING(self);
    PyTypeObject *cls = Py_TYPE(self);
    PyObject *op;

    if (HB_LIKELY(cls == HexBytes_Type)) {
        /* bytes.__new__(HexBytes, slice): no __new__, no __init__ */
        op = hb_alloc(n);
    }
    else if (hb_plain_ctor(cls) && hb_plain_subclass((PyObject *)cls)) {
        /* cls(slice) is exactly bytes.__new__(cls, slice) */
        op = hb_alloc_for(cls, n);
    }
    else {
        /* cls(slice), whatever cls makes of it */
        PyObject *item = PyBytes_FromStringAndSize(NULL, n);
        if (item == NULL) {
            return NULL;
        }
        hb_copy_slice(PyBytes_AS_STRING(item), src, start, step, n);
        return hb_wrap_item(self, key, item);
    }
    if (HB_LIKELY(op != NULL)) {
        hb_copy_slice(PyBytes_AS_STRING(op), src, start, step, n);
    }
    return op;
}

/* ------------------------------------------------------------------------
 * __repr__ / to_0x_hex
 * ---------------------------------------------------------------------- */

/* `prefix + self.hex() + suffix`, through the dynamic `self.hex()` lookup */
static HB_NOINLINE PyObject *
hb_hex_generic(PyObject *self, const char *prefix, Py_ssize_t prefix_len,
               const char *suffix, Py_ssize_t suffix_len)
{
    PyObject *hex = PyObject_CallMethodNoArgs(self, hb_str_hex);
    if (hex == NULL) {
        return NULL;
    }
    if (!PyUnicode_Check(hex)) {
        hb_type_error("str", hex);
        Py_DECREF(hex);
        return NULL;
    }
    PyObject *res = NULL;
    int direct = PyUnicode_CheckExact(hex);
#if PY_VERSION_HEX < 0x030C0000
    direct = direct && PyUnicode_IS_READY(hex);
#endif
    if (direct && PyUnicode_IS_COMPACT_ASCII(hex)
        && PyUnicode_GET_LENGTH(hex) <= PY_SSIZE_T_MAX - prefix_len - suffix_len) {
        Py_ssize_t n = PyUnicode_GET_LENGTH(hex);
        res = PyUnicode_New(prefix_len + n + suffix_len, 127);
        if (res != NULL) {
            unsigned char *p = PyUnicode_1BYTE_DATA(res);
            memcpy(p, prefix, (size_t)prefix_len);
            memcpy(p + prefix_len, PyUnicode_1BYTE_DATA(hex), (size_t)n);
            memcpy(p + prefix_len + n, suffix, (size_t)suffix_len);
        }
    }
    else {
        res = PyUnicode_FromFormat("%s%U%s", prefix, hex, suffix);
    }
    Py_DECREF(hex);
    return res;
}

/* the hex string can be built directly when `self.hex()` is certainly bytes.hex(self) */
static inline int
hb_plain_hex(PyObject *self)
{
#ifdef HB_HEX_DIRECT_MAX
    if (PyBytes_GET_SIZE(self) > HB_HEX_DIRECT_MAX) {
        return 0;   /* bytes.hex() is faster than the scalar encoder here */
    }
#endif
    PyTypeObject *tp = Py_TYPE(self);
    if (HB_LIKELY(tp == HexBytes_Type)) {
        if (HB_UNLIKELY(!hb_class_ok(HB_CHECK_HEX))) {
            return 0;
        }
    }
    else if (!hb_fast_enabled
             || tp->tp_getattro != PyObject_GenericGetAttr
             || _PyType_Lookup(tp, hb_str_hex) != hb_bytes_hex) {
        return 0;
    }
    return hb_no_instance_attr(self, hb_str_hex);
}

static inline PyObject *
hb_hex_direct(PyObject *self, const char *prefix, Py_ssize_t prefix_len,
              const char *suffix, Py_ssize_t suffix_len)
{
    Py_ssize_t n = PyBytes_GET_SIZE(self);
    if (HB_UNLIKELY(n > (PY_SSIZE_T_MAX - prefix_len - suffix_len) / 2)) {
        return PyErr_NoMemory();
    }
    PyObject *res = PyUnicode_New(prefix_len + 2 * n + suffix_len, 127);
    if (HB_UNLIKELY(res == NULL)) {
        return NULL;
    }
    unsigned char *p = PyUnicode_1BYTE_DATA(res);
    memcpy(p, prefix, (size_t)prefix_len);
    hb_hex_encode(p + prefix_len, (const unsigned char *)PyBytes_AS_STRING(self), n);
    memcpy(p + prefix_len + 2 * n, suffix, (size_t)suffix_len);
    return res;
}

static PyObject *
hb_repr(PyObject *self)
{
    if (HB_LIKELY(hb_plain_hex(self))) {
        return hb_hex_direct(self, "HexBytes('0x", 12, "')", 2);
    }
    return hb_hex_generic(self, "HexBytes('0x", 12, "')", 2);
}

static PyObject *
hb_to_0x_hex(PyObject *self, PyObject *Py_UNUSED(ignored))
{
    if (HB_LIKELY(hb_plain_hex(self))) {
        return hb_hex_direct(self, "0x", 2, "", 0);
    }
    return hb_hex_generic(self, "0x", 2, "", 0);
}

/* ------------------------------------------------------------------------
 * __reduce__
 * ---------------------------------------------------------------------- */

static PyObject *
hb_reduce(PyObject *self, PyObject *Py_UNUSED(ignored))
{
    PyObject *raw;
    if (HB_LIKELY(hb_fast_enabled && hb_plain_bytes_copy(Py_TYPE(self)))) {
        raw = PyBytes_FromStringAndSize(PyBytes_AS_STRING(self), PyBytes_GET_SIZE(self));
    }
    else {
        /* bytes(self): honours a __bytes__ override */
        raw = PyObject_CallOneArg((PyObject *)&PyBytes_Type, self);
        if (raw != NULL && !PyBytes_Check(raw)) {
            hb_type_error("bytes", raw);
            Py_CLEAR(raw);
        }
    }
    if (raw == NULL) {
        return NULL;
    }
    return Py_BuildValue("(O(ON))", hb_bytes_new, (PyObject *)Py_TYPE(self), raw);
}

/* ------------------------------------------------------------------------
 * keeping instances out of the cyclic garbage collector
 * ---------------------------------------------------------------------- */

#if HB_UNTRACK
/*
 * An instance of the exact class references nothing but its class, so it
 * cannot be part of a reference cycle and the collector never needs to look
 * at it -- until it gets a __dict__.  Instances are therefore created
 * untracked and handed to the collector the first time something could create
 * that dict: attribute assignment (this hook, which also covers assigning
 * `__class__`) or any read/write of `__dict__` (hb_get_dict/hb_set_dict,
 * which is what vars(), dir() and inspect.getattr_static() go through).
 *
 * KNOWN, ACCEPTED HOLE: `object.__setattr__(hb, name, value)` calls
 * PyObject_GenericSetAttr directly and does not pass through here (the same
 * goes for a C extension that writes through _PyObject_GetDictPtr, or for
 * fetching the base class's `__dict__` descriptor by hand).  An instance that
 * gets its dict that way stays untracked.  Nothing misbehaves, but if that
 * instance later becomes part of a reference cycle (for example
 * `object.__setattr__(hb, "me", hb)`), the cycle is never collected: a
 * memory leak, not a crash.  Hooking the write at the C level instead
 * (tp_setattro) would close the hole, but CPython then makes
 * `object.__setattr__` raise TypeError for HexBytes and for every subclass,
 * which breaks e.g. frozen-dataclass subclasses.  That is why the hook is a
 * method in the class dict and not a slot.
 */
static inline void
hb_ensure_tracked(PyObject *self)
{
    if (!PyObject_GC_IsTracked(self)) {
        PyObject_GC_Track(self);
    }
}

static PyObject *
hb_setattr(PyObject *self, PyObject *const *args, Py_ssize_t nargs)
{
    if (nargs != 2) {
        /* the wording of object.__setattr__, which names itself only since 3.14 */
        PyErr_Format(PyExc_TypeError, "%s expected 2 arguments, got %zd",
                     PY_VERSION_HEX >= 0x030E0000 ? "__setattr__" : "", nargs);
        return NULL;
    }
    hb_ensure_tracked(self);
    if (PyObject_GenericSetAttr(self, args[0], args[1]) < 0) {
        return NULL;
    }
    Py_RETURN_NONE;
}

/*
 * `__dict__` itself is still served by the descriptor the upstream class got
 * from type(); these only make sure the collector knows the instance first.
 */
static PyObject *
hb_get_dict(PyObject *self, void *context)
{
    hb_ensure_tracked(self);
    if (HB_UNLIKELY(hb_base_dict_descr == NULL)) {
        return PyObject_GenericGetDict(self, context);
    }
    return Py_TYPE(hb_base_dict_descr)
        ->tp_descr_get(hb_base_dict_descr, self, (PyObject *)Py_TYPE(self));
}

static int
hb_set_dict(PyObject *self, PyObject *value, void *context)
{
    hb_ensure_tracked(self);
    if (HB_UNLIKELY(hb_base_dict_descr == NULL)) {
        return PyObject_GenericSetDict(self, value, context);
    }
    return Py_TYPE(hb_base_dict_descr)->tp_descr_set(hb_base_dict_descr, self, value);
}

static PyMethodDef hb_setattr_def = {
    "__setattr__", (PyCFunction)(void (*)(void))hb_setattr, METH_FASTCALL,
    "Implement setattr(self, name, value).",
};

static PyGetSetDef hb_getset[] = {
    {"__dict__", hb_get_dict, hb_set_dict, NULL, NULL},
    {NULL, NULL, NULL, NULL, NULL},
};
#endif /* HB_UNTRACK */

/* ------------------------------------------------------------------------
 * the type
 * ---------------------------------------------------------------------- */

PyDoc_STRVAR(hb_doc,
"HexBytes(val)\n"
"--\n"
"\n"
"Thin wrapper around the python built-in :class:`bytes` class.\n"
"\n"
"It has these changes:\n"
"    1. Accepts more initializing values: bool, bytearray, bytes, (non-negative) int,\n"
"       str, and memoryview\n"
"    2. The representation at console (__repr__) is 0x-prefixed\n"
"    3. ``to_0x_hex`` returns a 0x-prefixed hex string\n");

static PyMethodDef hb_methods[] = {
    {"__new__", (PyCFunction)(void (*)(void))hb_new,
     METH_STATIC | METH_FASTCALL | METH_KEYWORDS,
     "__new__(cls, val)\n--\n\nCreate and return a new HexBytes from ``val``."},
    {"to_0x_hex", hb_to_0x_hex, METH_NOARGS,
     "to_0x_hex($self, /)\n--\n\nConvert the bytes to a 0x-prefixed hex string"},
    {"__reduce__", hb_reduce, METH_NOARGS,
     "__reduce__($self, /)\n--\n\n"
     "An optimized ``__reduce__`` that bypasses the input validation in\n"
     "``HexBytes.__new__`` since an existing HexBytes instance has already been\n"
     "validated when created."},
    {NULL, NULL, 0, NULL},
};

static PyType_Slot hb_slots[] = {
    {Py_tp_doc, (void *)hb_doc},
    {Py_tp_repr, hb_repr},
    {Py_mp_subscript, hb_subscript},
    {Py_tp_methods, hb_methods},
    {Py_tp_alloc, hb_tp_alloc},
#if HB_UNTRACK
    {Py_tp_getset, hb_getset},
#endif
    {0, NULL},
};

static PyType_Spec hb_spec = {
    .name = "faster_hexbytes.main.HexBytes",
    .basicsize = 0,   /* inherit the instance layout from hexbytes.HexBytes */
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
    .slots = hb_slots,
};

/* ------------------------------------------------------------------------
 * module
 * ---------------------------------------------------------------------- */

static PyObject *
hb_fast_paths_enabled(PyObject *Py_UNUSED(module), PyObject *Py_UNUSED(ignored))
{
    return PyBool_FromLong(hb_fast_enabled && hb_class_ok(HB_CHECK_CTOR)
                           && hb_class_ok(HB_CHECK_HEX));
}

static PyMethodDef hb_module_methods[] = {
    {"_fast_paths_enabled", hb_fast_paths_enabled, METH_NOARGS,
     "True while HexBytes(...) takes the direct C route (for tests)."},
    {NULL, NULL, 0, NULL},
};

static struct PyModuleDef hb_moduledef = {
    PyModuleDef_HEAD_INIT,
    .m_name = "faster_hexbytes._hexbytes",
    .m_doc = "C implementation of faster_hexbytes.main.HexBytes.",
    .m_size = -1,
    .m_methods = hb_module_methods,
};

static PyObject *
hb_import_attr(const char *module, const char *attr)
{
    PyObject *mod = PyImport_ImportModule(module);
    if (mod == NULL) {
        return NULL;
    }
    PyObject *res = PyObject_GetAttrString(mod, attr);
    Py_DECREF(mod);
    return res;
}

static int
hb_env_disabled(void)
{
    PyObject *os = PyImport_ImportModule("os");
    if (os == NULL) {
        return -1;
    }
    PyObject *value = PyObject_CallMethod(os, "getenv", "s", "FASTER_HEXBYTES_DISABLE_FASTPATH");
    Py_DECREF(os);
    if (value == NULL) {
        return -1;
    }
    int truthy = PyObject_IsTrue(value);
    Py_DECREF(value);
    return truthy;
}

static int
hb_init_type(PyObject *module)
{
    PyObject *base = NULL, *bases = NULL, *name = NULL;
    PyTypeObject *tp = NULL;
    int disabled;

#define HB_INTERN(var, text)                              \
    do {                                                  \
        var = PyUnicode_InternFromString(text);           \
        if (var == NULL) { goto error; }                  \
    } while (0)
    HB_INTERN(hb_str_hex, "hex");
    HB_INTERN(hb_str_new, "__new__");
    HB_INTERN(hb_str_bytes, "__bytes__");
    HB_INTERN(hb_str_module, "__module__");
    HB_INTERN(hb_str_qualname, "__qualname__");
    HB_INTERN(hb_kw_cls, "cls");
    HB_INTERN(hb_kw_val, "val");
#undef HB_INTERN
    hb_kwtuple = PyTuple_Pack(2, hb_kw_cls, hb_kw_val);
    if (hb_kwtuple == NULL) {
        goto error;
    }

    hb_bytes_new = PyObject_GetAttr((PyObject *)&PyBytes_Type, hb_str_new);
    hb_bytes_hex = PyObject_GetAttr((PyObject *)&PyBytes_Type, hb_str_hex);
    if (hb_bytes_new == NULL || hb_bytes_hex == NULL) {
        goto error;
    }
    hb_bytes_dunder = PyObject_GetAttr((PyObject *)&PyBytes_Type, hb_str_bytes);
    if (hb_bytes_dunder == NULL) {
        PyErr_Clear();   /* bytes.__bytes__ is new in 3.11 */
    }
    hb_to_bytes = hb_import_attr("faster_hexbytes._utils", "to_bytes");
    if (hb_to_bytes == NULL) {
        goto error;
    }
    base = hb_import_attr("hexbytes.main", "HexBytes");
    if (base == NULL) {
        goto error;
    }
    if (!PyType_Check(base) || !PyType_IsSubtype((PyTypeObject *)base, &PyBytes_Type)) {
        PyErr_SetString(PyExc_TypeError, "hexbytes.main.HexBytes is not a bytes subclass");
        goto error;
    }
    bases = PyTuple_Pack(1, base);
    if (bases == NULL) {
        goto error;
    }
#if HB_UNTRACK
    {
        /* the `__dict__` descriptor type() gave the upstream class */
        PyObject *ns = PyObject_GetAttrString(base, "__dict__");
        if (ns == NULL) {
            goto error;
        }
        PyObject *descr = PyMapping_GetItemString(ns, "__dict__");
        Py_DECREF(ns);
        if (descr == NULL) {
            PyErr_Clear();
        }
        else if (Py_TYPE(descr)->tp_descr_get == NULL || Py_TYPE(descr)->tp_descr_set == NULL) {
            Py_DECREF(descr);
        }
        else {
            hb_base_dict_descr = descr;
        }
    }
#endif
    tp = (PyTypeObject *)PyType_FromSpecWithBases(&hb_spec, bases);
    if (tp == NULL) {
        goto error;
    }
    HexBytes_Type = tp;

    /* tp_name of a class statement is the bare name; error messages use it */
    name = PyUnicode_FromString("HexBytes");
    if (name == NULL || PyObject_SetAttrString((PyObject *)tp, "__name__", name) < 0) {
        goto error;
    }

    {
        /* a class statement leaves an (empty) __annotations__ in the class dict */
        PyObject *annotations = PyDict_New();
#if PY_VERSION_HEX >= 0x030C0000
        PyObject *ns = PyType_GetDict(tp);
#else
        PyObject *ns = Py_XNewRef(tp->tp_dict);
#endif
        int rc = -1;
        if (annotations != NULL && ns != NULL) {
            rc = PyDict_SetItemString(ns, "__annotations__", annotations);
        }
        Py_XDECREF(annotations);
        Py_XDECREF(ns);
        if (rc < 0) {
            goto error;
        }
        PyType_Modified(tp);
    }

#if HB_UNTRACK
    {
        /* installed through the class dict so the slot becomes the generic
           Python-level dispatcher; see the comment above hb_setattr */
        PyObject *descr = PyDescr_NewMethod(tp, &hb_setattr_def);
        if (descr == NULL) {
            goto error;
        }
        int rc = PyObject_SetAttrString((PyObject *)tp, "__setattr__", descr);
        Py_DECREF(descr);
        if (rc < 0) {
            goto error;
        }
    }
#endif

    hb_own_new = PyObject_GetAttr((PyObject *)tp, hb_str_new);
    if (hb_own_new == NULL) {
        goto error;
    }
    hb_own_new_raw = Py_XNewRef(_PyType_Lookup(tp, hb_str_new));
    if (hb_own_new_raw == NULL) {
        PyErr_SetString(PyExc_SystemError, "HexBytes.__new__ is missing from the class");
        goto error;
    }
    hb_saved_tp_new = tp->tp_new;
    if (tp->tp_new == NULL || tp->tp_new == PyBytes_Type.tp_new) {
        /* calls would never reach our __new__: the upstream class changed shape */
        PyErr_SetString(PyExc_ImportError,
                        "faster_hexbytes does not support this version of hexbytes");
        goto error;
    }

    /*
     * The direct paths assume the bytes-subclass layouts CPython 3.10-3.15
     * produce.  If a future CPython lays instances out differently, fall back
     * to the generic route everywhere instead of guessing.
     */
    disabled = hb_env_disabled();
    if (disabled < 0) {
        goto error;
    }
    {
        int managed = 0;
#ifdef Py_TPFLAGS_MANAGED_DICT
        managed = (tp->tp_flags & Py_TPFLAGS_MANAGED_DICT) != 0;
#endif
        int layout_ok = tp->tp_itemsize == 1
            && tp->tp_weaklistoffset == 0
            && (tp->tp_flags & Py_TPFLAGS_HAVE_GC)
            && tp->tp_new == ((PyTypeObject *)base)->tp_new
            && tp->tp_new != PyBytes_Type.tp_new
            && tp->tp_getattro == PyObject_GenericGetAttr
            && tp->tp_alloc == hb_tp_alloc;
#ifdef Py_TPFLAGS_INLINE_VALUES
        /* attributes would live outside __dict__ */
        layout_ok = layout_ok && !(tp->tp_flags & Py_TPFLAGS_INLINE_VALUES);
#endif
        if (managed) {
            layout_ok = layout_ok && tp->tp_basicsize == PyBytes_Type.tp_basicsize;
            hb_inobj_dict = 0;
        }
        else {
            layout_ok = layout_ok
                && tp->tp_dictoffset == -(Py_ssize_t)sizeof(PyObject *)
                && tp->tp_basicsize
                       == PyBytes_Type.tp_basicsize + (Py_ssize_t)sizeof(PyObject *);
            hb_inobj_dict = 1;
            hb_dictoffset = tp->tp_dictoffset;
        }
        hb_fast_enabled = layout_ok && !disabled;
    }
    tp->tp_vectorcall = hb_vectorcall;

    if (PyModule_AddObject(module, "HexBytes", Py_NewRef((PyObject *)tp)) < 0) {
        Py_DECREF(tp);
        goto error;
    }
    Py_DECREF(base);
    Py_DECREF(bases);
    Py_DECREF(name);
    return 0;

error:
    Py_XDECREF(base);
    Py_XDECREF(bases);
    Py_XDECREF(name);
    return -1;
}

PyMODINIT_FUNC
PyInit__hexbytes(void)
{
    PyObject *module = PyModule_Create(&hb_moduledef);
    if (module == NULL) {
        return NULL;
    }
#ifdef Py_GIL_DISABLED
    PyUnstable_Module_SetGIL(module, Py_MOD_GIL_NOT_USED);
#endif
    if (hb_init_type(module) < 0) {
        Py_DECREF(module);
        return NULL;
    }
    return module;
}
