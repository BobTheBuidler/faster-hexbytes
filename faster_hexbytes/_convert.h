/*
 * faster_hexbytes/_convert.h
 *
 * What the two hand-written C modules of this package have in common:
 *
 *   _hexbytes.c   the HexBytes class
 *   _utils.c      to_bytes() and hexstr_to_bytes()
 *
 * Both turn hex text and integers into bytes, so the loops that do it live
 * here once.  So do the pieces both modules need to keep what callers saw of
 * the mypyc-compiled code they replace: the wording of its errors (the
 * argument parser and the "X object expected" message) and the traceback
 * entries of its functions.
 *
 * Everything is `static`: each module compiles its own copy and the two
 * extension modules do not depend on each other at link time.
 */

#ifndef FASTER_HEXBYTES_CONVERT_H
#define FASTER_HEXBYTES_CONVERT_H

#include <Python.h>
#include <frameobject.h>   /* PyFrame_New */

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

/* HB_ALWAYS_INLINE: `static inline`, minus the compiler's right to say no. */
#if defined(__GNUC__) || defined(__clang__)
#  define HB_LIKELY(x) __builtin_expect(!!(x), 1)
#  define HB_UNLIKELY(x) __builtin_expect(!!(x), 0)
#  define HB_NOINLINE __attribute__((noinline))
#  define HB_COLD __attribute__((cold))
#  define HB_ALWAYS_INLINE static inline __attribute__((always_inline))
#elif defined(_MSC_VER)
#  include <intrin.h>
#  define HB_LIKELY(x) (x)
#  define HB_UNLIKELY(x) (x)
#  define HB_NOINLINE __declspec(noinline)
#  define HB_COLD
#  define HB_ALWAYS_INLINE static __forceinline
#else
#  define HB_LIKELY(x) (x)
#  define HB_UNLIKELY(x) (x)
#  define HB_NOINLINE
#  define HB_COLD
#  define HB_ALWAYS_INLINE static inline
#endif

/* ------------------------------------------------------------------------
 * hex text -> bytes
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

/*
 * The hex digits of an exact str: where they start and how many there are,
 * with one leading "0x" or "0X" skipped.  Returns 0 when the string cannot be
 * hex at all (it holds a character above U+00FF, or is not ready to be read).
 */
static inline int
hb_hex_digits(PyObject *s, const unsigned char **digits, Py_ssize_t *ndigits)
{
#if PY_VERSION_HEX < 0x030C0000
    if (HB_UNLIKELY(!PyUnicode_IS_READY(s))) {
        return 0;
    }
#endif
    if (HB_UNLIKELY(PyUnicode_KIND(s) != PyUnicode_1BYTE_KIND)) {
        return 0;
    }
    const unsigned char *p = PyUnicode_1BYTE_DATA(s);
    Py_ssize_t len = PyUnicode_GET_LENGTH(s);
    if (len >= 2 && p[0] == '0' && (p[1] | 0x20) == 'x') {
        p += 2;
        len -= 2;
    }
    *digits = p;
    *ndigits = len;
    return 1;
}

/*
 * Decode `ndigits` hex characters into (ndigits + 1) / 2 bytes.  An odd count
 * is read as if it had a leading "0".  Returns 1 on success and 0 when any
 * character is not in [0-9a-fA-F] (output is then garbage).
 */
static inline int
hb_hex_decode_digits(unsigned char *out, const unsigned char *digits, Py_ssize_t ndigits)
{
    if (ndigits & 1) {
        unsigned int lo = hb_hexval[*digits++];
        if (HB_UNLIKELY(lo > 15)) {
            return 0;
        }
        *out++ = (unsigned char)lo;
        ndigits--;
    }
    return hb_hex_decode(out, digits, ndigits >> 1);
}

/* ------------------------------------------------------------------------
 * int -> big-endian bytes
 *
 *     hb_int st;
 *     if (hb_int_open(val, &st)) {        // val: any int object
 *         ... make room for st.nbytes bytes ...
 *         hb_int_write(&st, room);
 *     }
 *
 * hb_int_open() returns 0 for a value it does not convert: a negative one, or
 * one too wide for the portable variant.  It never leaves an exception set;
 * the caller then runs the original code, which raises what it always raised.
 * st.nbytes is the length of the shortest big-endian form, and 1 for zero:
 * max(1, (val.bit_length() + 7) // 8).
 *
 * Two variants:
 *
 *   HB_INT_DIGITS=1  reads the int's digits straight out of the object.  The
 *                    layout is spelled out in CPython's own (non-limited)
 *                    headers and is the same from 3.12 to 3.15, with the older
 *                    one for 3.10 and 3.11, so this is the default up to 3.15.
 *   HB_INT_DIGITS=0  goes through PyLong_AsNativeBytes (3.13+).  It is what a
 *                    CPython newer than the ones above gets until its layout
 *                    has been checked, and can be forced on 3.13+ to test it.
 * ---------------------------------------------------------------------- */

#ifndef HB_INT_DIGITS
#  if PY_VERSION_HEX < 0x03100000   /* hexadecimal: 0x0310 is Python 3.16 */
#    define HB_INT_DIGITS 1
#  else
#    define HB_INT_DIGITS 0
#  endif
#endif

#if HB_INT_DIGITS

#if PY_VERSION_HEX >= 0x030C0000
#  define HB_LONG_TAG(v) (((PyLongObject *)(v))->long_value.lv_tag)
#  define HB_LONG_NEGATIVE(v) ((HB_LONG_TAG(v) & _PyLong_SIGN_MASK) == 2)
#  define HB_LONG_NDIGITS(v) ((Py_ssize_t)(HB_LONG_TAG(v) >> _PyLong_NON_SIZE_BITS))
#  define HB_LONG_DIGITS(v) (((PyLongObject *)(v))->long_value.ob_digit)
#else
#  define HB_LONG_NEGATIVE(v) (Py_SIZE(v) < 0)
#  define HB_LONG_NDIGITS(v) (Py_SIZE(v) < 0 ? -Py_SIZE(v) : Py_SIZE(v))
#  define HB_LONG_DIGITS(v) (((PyLongObject *)(v))->ob_digit)
#endif

typedef struct {
    Py_ssize_t nbytes;
    const digit *digits;   /* least significant first, PyLong_SHIFT bits each */
    Py_ssize_t ndigits;
} hb_int;

/* number of bits needed for a non-zero digit */
static inline unsigned int
hb_digit_bits(digit d)
{
#if defined(__GNUC__) || defined(__clang__)
    return 32u - (unsigned int)__builtin_clz((unsigned int)d);
#elif defined(_MSC_VER)
    unsigned long index;
    _BitScanReverse(&index, (unsigned long)d);
    return (unsigned int)index + 1u;
#else
    unsigned int bits = 0;
    while (d) {
        bits++;
        d >>= 1;
    }
    return bits;
#endif
}

static inline int
hb_int_open(PyObject *val, hb_int *st)
{
    if (HB_UNLIKELY(HB_LONG_NEGATIVE(val))) {
        return 0;
    }
    const Py_ssize_t ndigits = HB_LONG_NDIGITS(val);
    st->digits = HB_LONG_DIGITS(val);
    st->ndigits = ndigits;
    if (ndigits == 0) {
        st->nbytes = 1;   /* zero is one zero byte */
        return 1;
    }
    if (HB_UNLIKELY((size_t)(ndigits - 1) > (SIZE_MAX - 64) / PyLong_SHIFT)) {
        return 0;   /* the bit count does not fit: the original raises OverflowError */
    }
    size_t bits = (size_t)(ndigits - 1) * PyLong_SHIFT + hb_digit_bits(st->digits[ndigits - 1]);
    st->nbytes = (Py_ssize_t)((bits + 7) >> 3);
    return 1;
}

/* Write exactly st->nbytes bytes at `out`, most significant byte first. */
static inline void
hb_int_write(const hb_int *st, unsigned char *out)
{
    const digit *digits = st->digits;
    const Py_ssize_t ndigits = st->ndigits;
    unsigned char *p = out + st->nbytes;   /* filled from the end backwards */
    uint64_t acc = 0;                      /* bits collected and not written yet */
    unsigned int bits = 0;                 /* how many of them */
    Py_ssize_t i = 0;

    /* four bytes at a time while there is room for them */
    while (p - out >= 4) {
        while (bits < 32 && i < ndigits) {
            acc |= (uint64_t)digits[i++] << bits;
            bits += PyLong_SHIFT;
        }
        p -= 4;
        p[0] = (unsigned char)(acc >> 24);
        p[1] = (unsigned char)(acc >> 16);
        p[2] = (unsigned char)(acc >> 8);
        p[3] = (unsigned char)acc;
        acc >>= 32;
        bits = (bits >= 32) ? bits - 32 : 0;
    }
    while (p > out) {
        if (bits < 8 && i < ndigits) {
            acc |= (uint64_t)digits[i++] << bits;
            bits += PyLong_SHIFT;
        }
        *--p = (unsigned char)acc;
        acc >>= 8;
        bits = (bits >= 8) ? bits - 8 : 0;
    }
}

#else /* !HB_INT_DIGITS */

#if PY_VERSION_HEX < 0x030D0000
#  error "HB_INT_DIGITS=0 needs PyLong_AsNativeBytes, which is new in Python 3.13"
#endif

enum { HB_INT_BUF = 64, HB_INT_FIRST = 33 };

typedef struct {
    Py_ssize_t nbytes;
    unsigned char buf[HB_INT_BUF];   /* the value, right-aligned */
} hb_int;

static inline int
hb_int_open(PyObject *val, hb_int *st)
{
    /*
     * PyLong_AsNativeBytes fills the whole buffer it is handed, so the value
     * is written right-aligned into `buf` using a small window first: 33 bytes
     * hold everything below 2**256 plus the extra byte the function may ask
     * for.  Wider values get the full 64 bytes.
     */
    const int flags = Py_ASNATIVEBYTES_BIG_ENDIAN | Py_ASNATIVEBYTES_UNSIGNED_BUFFER;
    int overflow = 0;
    long long small = PyLong_AsLongLongAndOverflow(val, &overflow);
    if (overflow == 0) {
        if (HB_UNLIKELY(small < 0)) {
            PyErr_Clear();   /* negative, or -1 with an error set */
            return 0;
        }
        unsigned long long u = (unsigned long long)small;
        Py_ssize_t n = 0;
        do {
            st->buf[HB_INT_BUF - 1 - n] = (unsigned char)(u & 0xFF);
            u >>= 8;
            n++;
        } while (u);
        st->nbytes = n;
        return 1;
    }
    if (overflow < 0) {
        return 0;
    }
    Py_ssize_t size = HB_INT_FIRST;
    Py_ssize_t need = PyLong_AsNativeBytes(val, st->buf + (HB_INT_BUF - HB_INT_FIRST),
                                           HB_INT_FIRST, flags);
    if (need > HB_INT_FIRST) {
        /* the size reported for a too-small buffer includes a byte for the
           sign, so a 512-bit value reports 65 here and 64 below */
        if (need > HB_INT_BUF + 1) {
            return 0;   /* wider than 512 bits */
        }
        size = HB_INT_BUF;
        need = PyLong_AsNativeBytes(val, st->buf, HB_INT_BUF, flags);
    }
    if (need < 0) {
        PyErr_Clear();
        return 0;
    }
    if (need > size) {
        return 0;   /* 513..519 bits: did not fit after all */
    }
    /* `need` bytes are enough for the value, so everything before them in the
       window is zero; it can still be one more than the minimum */
    Py_ssize_t skip = HB_INT_BUF - (need > 0 ? need : size);
    while (skip < HB_INT_BUF - 1 && st->buf[skip] == 0) {
        skip++;
    }
    st->nbytes = HB_INT_BUF - skip;
    return 1;
}

static inline void
hb_int_write(const hb_int *st, unsigned char *out)
{
    memcpy(out, st->buf + (HB_INT_BUF - st->nbytes), (size_t)st->nbytes);
}

#endif /* HB_INT_DIGITS */

/* ------------------------------------------------------------------------
 * mypyc's wording
 *
 * Both modules replace code that mypyc compiled, and callers can see the text
 * of the TypeErrors mypyc's runtime raised.  These are ports of the two
 * runtime routines involved, so the messages stay byte-identical.
 * ---------------------------------------------------------------------- */

/* Port of CPy_GetTypeName: "module.QualName", or the bare name for builtins. */
static PyObject *
hb_get_type_name(PyObject *type)
{
    PyObject *module = NULL, *name = NULL, *full = NULL;

    module = PyObject_GetAttrString(type, "__module__");
    if (!module || !PyUnicode_Check(module)) {
        goto out;
    }
    name = PyObject_GetAttrString(type, "__qualname__");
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

/* Port of CPy_FormatTypeName: as above, with tuples spelled out per item. */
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

/* Port of CPy_TypeError: "<expected> object expected; got <type of value>". */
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

/*
 * Port of mypyc's argument parser (CPyArg_ParseStackAndKeywords) for the one
 * shape both modules use: `count` parameters, all required, each accepted by
 * position or by name.  Same checks in the same order, so a wrong call gets
 * the TypeError it got from the mypyc-compiled function.
 *
 * `names` holds the parameter names (interned str objects) and `names_tuple`
 * the same names as a tuple; `out` receives `count` borrowed references.
 * Returns 1 on success, 0 with an exception set.
 */
static HB_NOINLINE int
hb_parse_args(const char *fname, PyObject *const *names, PyObject *names_tuple, int count,
              PyObject *const *args, Py_ssize_t nargs, PyObject *kwnames, PyObject **out)
{
    Py_ssize_t nkwargs = kwnames ? PyTuple_GET_SIZE(kwnames) : 0;
    PyObject *const *kwstack = args + nargs;

    if (nargs + nkwargs > count) {
        PyErr_Format(PyExc_TypeError, "%.200s() takes at most %d %sargument%s (%zd given)",
                     fname, count, (nargs == 0) ? "keyword " : "", (count == 1) ? "" : "s",
                     nargs + nkwargs);
        return 0;
    }
    for (int i = 0; i < count; i++) {
        PyObject *current = NULL;
        if (i < nargs) {
            current = args[i];
        }
        else if (nkwargs) {
            current = hb_find_keyword(kwnames, kwstack, names[i]);
            if (current) {
                --nkwargs;
            }
        }
        if (current) {
            out[i] = current;
            continue;
        }
        PyErr_Format(PyExc_TypeError, "%.200s() missing required argument '%U' (pos %d)",
                     fname, names[i], i + 1);
        return 0;
    }
    if (nkwargs > 0) {
        for (int i = 0; i < Py_MIN(nargs, count); i++) {
            if (hb_find_keyword(kwnames, kwstack, names[i])) {
                PyErr_Format(PyExc_TypeError,
                             "argument for %.200s() given by name ('%U') and position (%d)",
                             fname, names[i], i + 1);
                return 0;
            }
        }
        for (Py_ssize_t j = 0; j < PyTuple_GET_SIZE(kwnames); j++) {
            PyObject *keyword = PyTuple_GET_ITEM(kwnames, j);
            int match = PySequence_Contains(names_tuple, keyword);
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

/* ------------------------------------------------------------------------
 * traceback entries
 *
 * A traceback lists the Python functions an exception passed through.  A C
 * function is not in it unless it adds the entry itself, which is what
 * mypyc-compiled functions do: an error raised in or passing through
 * `to_bytes` shows a line "in to_bytes".  Both modules keep those entries,
 * under the same function names.  The file and line they give are the C source
 * and the line that noticed the error.
 * ---------------------------------------------------------------------- */

/*
 * Port of mypyc's CPy_AddTraceback: add one entry (`filename`, `line`,
 * `function`) to the traceback of the exception being raised.  `globals` is
 * the dict of the module the function belongs to.  Call it with the exception
 * set, on the way out of the function.
 *
 * The entry is a frame of an empty code object whose first line is `line`.
 * mypyc creates that code object every time, which is most of what an entry
 * costs; here each place that reports errors keeps its own in `*site` after
 * the first time (it is never released, like everything else a module keeps).
 * If the entry cannot be created (out of memory), the exception simply goes
 * on without it.
 */
static HB_NOINLINE HB_COLD void
hb_add_traceback(PyObject *globals, const char *filename, const char *function, int line,
                 PyCodeObject **site)
{
    PyCodeObject *code;
    PyFrameObject *frame = NULL;
    /* creating a code object may run Python code (the codec for file names),
       which must not happen with an exception set: put it aside meanwhile */
#if PY_VERSION_HEX >= 0x030C0000
    PyObject *exc = PyErr_GetRaisedException();
#else
    PyObject *type, *value, *tb;
    PyErr_Fetch(&type, &value, &tb);
#endif

#ifdef Py_GIL_DISABLED
    code = (PyCodeObject *)_Py_atomic_load_ptr(site);
#else
    code = *site;
#endif
    /* one place can report for two functions (a helper inlined into both):
       the code object it kept is only good for the function it names */
    if (code != NULL && PyUnicode_CompareWithASCIIString(code->co_name, function) == 0) {
        Py_INCREF(code);
    }
    else {
        const int keep = (code == NULL);
        code = PyCode_NewEmpty(filename, function, line);
        if (code != NULL && keep) {
            Py_INCREF(code);   /* the reference `*site` holds */
#ifdef Py_GIL_DISABLED
            void *expected = NULL;
            if (!_Py_atomic_compare_exchange_ptr(site, &expected, code)) {
                Py_DECREF(code);   /* another thread was first; this one is used once */
            }
#else
            *site = code;
#endif
        }
    }
    if (code != NULL) {
        frame = PyFrame_New(PyThreadState_Get(), code, globals, NULL);
        Py_DECREF(code);
    }
    if (frame == NULL) {
        PyErr_Clear();
    }
#if PY_VERSION_HEX >= 0x030C0000
    PyErr_SetRaisedException(exc);
#else
    PyErr_Restore(type, value, tb);
#endif
    if (frame != NULL) {
        PyTraceBack_Here(frame);
        Py_DECREF(frame);
    }
}

/* Add the entry for this line, with this line's own place to keep the code object. */
#define HB_TRACEBACK(globals, filename, function)                               \
    do {                                                                        \
        static PyCodeObject *hb_site = NULL;                                    \
        hb_add_traceback(globals, filename, function, __LINE__, &hb_site);      \
    } while (0)

/* ------------------------------------------------------------------------
 * the off-switch
 * ---------------------------------------------------------------------- */

/*
 * Both modules read the same switch, once, when they are imported: with
 * FASTER_HEXBYTES_DISABLE_FASTPATH set to anything non-empty in the
 * environment, every direct route is skipped and only the original code runs.
 * Returns 1 when it is set, 0 when it is not, -1 with an exception set.
 */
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

#endif /* FASTER_HEXBYTES_CONVERT_H */
