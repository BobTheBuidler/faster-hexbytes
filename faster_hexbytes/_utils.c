/*
 * faster_hexbytes._utils
 *
 * Hand-written C implementation of ``to_bytes()`` and ``hexstr_to_bytes()``.
 * They were compiled from ``_utils.py`` by mypyc before; that file is gone and
 * this one builds the same module.  Results, exception types, messages and
 * accepted call forms are the same; the deliberate differences are listed at
 * the end of this comment.
 *
 * Every conversion has two routes.
 *
 * The direct route covers normal use: an exact ``str`` of valid hex, an exact
 * non-negative ``int``, an exact ``bytearray`` or ``memoryview``.  It reads the
 * input once and creates one object, the result.  For a hex string the old
 * code created three (the string without its prefix, its ASCII encoding, the
 * result of ``binascii.unhexlify``) and read the text four times.
 *
 * The original route is the old function body, statement by statement, done
 * through the same objects as before (``hexstr[2:]``, ``str.encode``,
 * ``int.bit_length``, ``int.to_bytes``, ``bytes(x)``), including the places
 * where mypyc-compiled code behaves differently from the same lines run by the
 * interpreter.  Whatever the direct route declines goes there: subclasses of
 * the supported types, invalid hex, negative numbers, unsupported types.
 * Errors therefore come out of the code that always produced them.  The one
 * step done differently is the last one for hex text, ``unhexlify(ascii_hex)``:
 * the digits are decoded here, and a character that is not a hex digit raises
 * the ``binascii.Error`` that ``unhexlify`` raises for it.  Setting
 * FASTER_HEXBYTES_DISABLE_FASTPATH in the environment sends every call down
 * this route.
 *
 * An error raised in or passing through either function adds the function to
 * the traceback, as the mypyc-compiled functions did: UT_RETURN_FAIL below.
 *
 * Deliberate differences from the mypyc-compiled module:
 *
 *   - a one-byte result is CPython's shared object for that byte instead of a
 *     new object each time (same value; only ``is`` can tell);
 *   - a negative int below -2**62 (-2**30 on 32-bit) no longer leaks one
 *     reference to the int: that was a leak in mypyc's runtime;
 *   - an int subclass whose ``__lt__`` raises gets that exception, where the
 *     compiled module aborted the interpreter;
 *   - the direct route does not look ``memoryview`` up in ``builtins``, so
 *     replacing that name no longer changes what a real memoryview converts to;
 *   - ``binascii.unhexlify`` is not called any more, which only shows if it
 *     was replaced before this package was imported;
 *   - the traceback entries of the two functions give this file and its line
 *     numbers instead of ``_utils.py`` and its line numbers;
 *   - the module no longer carries the names its imports left behind
 *     (``Final``, ``Union``, ``binascii``, ``unhexlify``).
 */

#define PY_SSIZE_T_CLEAN
#include <Python.h>

#include "_convert.h"   /* the conversion loops shared with _hexbytes.c */

/* ------------------------------------------------------------------------
 * module state (one interpreter, set once at import)
 * ---------------------------------------------------------------------- */

static PyObject *ut_globals = NULL;          /* this module's dict */
static PyObject *ut_builtins = NULL;         /* the builtins module */
static PyObject *ut_binascii_error = NULL;   /* binascii.Error, captured at import */
static PyObject *ut_int_bit_length = NULL;   /* int.bit_length */
static PyObject *ut_int_to_bytes = NULL;     /* int.to_bytes */
static PyObject *ut_zero = NULL;             /* 0 */
static PyObject *ut_byte_false = NULL;       /* b"\x00" */
static PyObject *ut_byte_true = NULL;        /* b"\x01" */
static PyObject *ut_empty_bytes = NULL;      /* b"" */
static PyObject *ut_empty_str = NULL;        /* "" */
static PyObject *ut_str_0x = NULL;
static PyObject *ut_str_0X = NULL;
static PyObject *ut_str_0 = NULL;
static PyObject *ut_str_big = NULL;
static PyObject *ut_str_format = NULL;
static PyObject *ut_fmt_repr = NULL;         /* "{!r:{}}" */
static PyObject *ut_fmt_plain = NULL;        /* "{:{}}" */
static PyObject *ut_str_memoryview = NULL;
static PyObject *ut_str_ValueError = NULL;
static PyObject *ut_str_TypeError = NULL;
static PyObject *ut_str_UnicodeDecodeError = NULL;
static PyObject *ut_kw_val = NULL;
static PyObject *ut_kw_hexstr = NULL;
static PyObject *ut_kwtuple_val = NULL;
static PyObject *ut_kwtuple_hexstr = NULL;
static int ut_fast_enabled = 0;

/*
 * UT_TRACEBACK("to_bytes") adds the entry "in to_bytes" for this line to the
 * traceback of the error that is set; UT_RETURN_FAIL("to_bytes") does that and
 * leaves the function with NULL.
 */
#define UT_TRACEBACK(function) HB_TRACEBACK(ut_globals, "faster_hexbytes/_utils.c", function)
#define UT_RETURN_FAIL(function)                                                \
    do {                                                                        \
        UT_TRACEBACK(function);                                                 \
        return NULL;                                                            \
    } while (0)

/* ------------------------------------------------------------------------
 * the direct route
 *
 * Each converter returns the result, or NULL.  NULL without an exception set
 * means "not mine": the caller runs the original route, which either converts
 * the value or raises the error the old code raised.
 * ---------------------------------------------------------------------- */

/* exact str */
static inline PyObject *
ut_from_hex(PyObject *s)
{
    const unsigned char *digits;
    Py_ssize_t ndigits;
    if (HB_UNLIKELY(!hb_hex_digits(s, &digits, &ndigits))) {
        return NULL;   /* holds a character above U+00FF: never valid hex */
    }
    const Py_ssize_t n = (ndigits + 1) >> 1;
    if (HB_UNLIKELY(n <= 1)) {
        /* nothing or a single byte: CPython keeps shared objects for those */
        if (n == 0) {
            return Py_NewRef(ut_empty_bytes);
        }
        /* one digit, or two */
        const unsigned int hi = (ndigits == 2) ? hb_hexval[digits[0]] : 0;
        const unsigned int lo = hb_hexval[digits[ndigits - 1]];
        if (HB_UNLIKELY((hi | lo) > 15)) {
            return NULL;
        }
        const char byte = (char)((hi << 4) | lo);
        return PyBytes_FromStringAndSize(&byte, 1);
    }
    PyObject *op = PyBytes_FromStringAndSize(NULL, n);
    if (HB_UNLIKELY(op == NULL)) {
        return NULL;   /* MemoryError is set */
    }
    if (HB_LIKELY(hb_hex_decode_digits((unsigned char *)PyBytes_AS_STRING(op),
                                       digits, ndigits))) {
        return op;
    }
    Py_DECREF(op);
    return NULL;
}

/* exact int */
static inline PyObject *
ut_from_int(PyObject *val)
{
    hb_int st;
    if (HB_UNLIKELY(!hb_int_open(val, &st))) {
        return NULL;   /* negative, or too wide for this build: the original decides */
    }
    if (st.nbytes == 1) {
        unsigned char byte;
        hb_int_write(&st, &byte);
        return PyBytes_FromStringAndSize((const char *)&byte, 1);
    }
    PyObject *op = PyBytes_FromStringAndSize(NULL, st.nbytes);
    if (HB_LIKELY(op != NULL)) {
        hb_int_write(&st, (unsigned char *)PyBytes_AS_STRING(op));
    }
    return op;
}

/* exact memoryview, and exact bytearray on free-threaded builds: the function
   bytes(val) ends up in for an object that exports a buffer */
static inline PyObject *
ut_from_exporter(PyObject *val)
{
    PyObject *res = PyBytes_FromObject(val);
    if (HB_UNLIKELY(res == NULL)) {
        PyErr_Clear();   /* e.g. a released memoryview: the original raises */
    }
    return res;
}

/* ------------------------------------------------------------------------
 * the original route
 * ---------------------------------------------------------------------- */

/*
 * `raise <name>(message)`, where <name> is looked up in builtins at the moment
 * of the error and the result is raised the way mypyc's CPy_Raise does it.
 * Takes over the reference to `message` (NULL: an error is already set).
 * Always returns NULL.
 */
static HB_NOINLINE PyObject *
ut_raise(PyObject *name, PyObject *message)
{
    if (message == NULL) {
        return NULL;
    }
    PyObject *cls = PyObject_GetAttr(ut_builtins, name);
    if (cls != NULL) {
        PyObject *exc = PyObject_CallOneArg(cls, message);
        Py_DECREF(cls);
        if (exc != NULL) {
            /* an instance is raised as it is, a class is instantiated first */
            int is_class = PyObject_IsInstance(exc, (PyObject *)&PyType_Type);
            if (is_class > 0) {
                PyObject *instance = PyObject_CallNoArgs(exc);
                if (instance != NULL) {
                    PyErr_SetObject(exc, instance);
                    Py_DECREF(instance);
                }
            }
            else if (is_class == 0) {
                PyErr_SetObject((PyObject *)Py_TYPE(exc), exc);
            }
            Py_DECREF(exc);
        }
    }
    Py_DECREF(message);
    return NULL;
}

/* `return bytes(val)` in to_bytes(); bytes() must hand back a bytes object */
static PyObject *
ut_bytes_of(PyObject *val)
{
    PyObject *res = PyObject_CallOneArg((PyObject *)&PyBytes_Type, val);
    if (res == NULL) {
        UT_RETURN_FAIL("to_bytes");
    }
    if (HB_UNLIKELY(!PyBytes_Check(res))) {
        hb_type_error("bytes", res);
        Py_DECREF(res);
        UT_RETURN_FAIL("to_bytes");
    }
    return res;
}

/* The exception being raised, as an instance; the error indicator is cleared. */
static PyObject *
ut_take_exception(void)
{
#if PY_VERSION_HEX >= 0x030C0000
    return PyErr_GetRaisedException();
#else
    PyObject *type, *value, *tb;
    PyErr_Fetch(&type, &value, &tb);
    PyErr_NormalizeException(&type, &value, &tb);
    if (tb != NULL) {
        PyException_SetTraceback(value, tb);
        Py_DECREF(tb);
    }
    Py_XDECREF(type);
    return value;
#endif
}

/* Raise `exc` again, unchanged.  Takes over the reference. */
static void
ut_put_exception(PyObject *exc)
{
#if PY_VERSION_HEX >= 0x030C0000
    PyErr_SetRaisedException(exc);
#else
    PyErr_Restore(Py_NewRef((PyObject *)Py_TYPE(exc)), exc, PyException_GetTraceback(exc));
#endif
}

/*
 * Make `exc` the exception "being handled" (what sys.exc_info() reports), or
 * none at all for NULL.  Returns the one it replaces: a new reference or NULL.
 */
static PyObject *
ut_swap_handled(PyObject *exc)
{
#if PY_VERSION_HEX >= 0x030B0000
    PyObject *previous = PyErr_GetHandledException();
    PyErr_SetHandledException(exc);
    return previous;
#else
    PyObject *type, *previous, *tb;
    PyErr_GetExcInfo(&type, &previous, &tb);
    Py_XDECREF(type);
    Py_XDECREF(tb);
    if (previous == Py_None) {
        Py_CLEAR(previous);
    }
    if (exc != NULL) {
        PyErr_SetExcInfo(Py_NewRef((PyObject *)Py_TYPE(exc)), Py_NewRef(exc),
                         PyException_GetTraceback(exc));
    }
    else {
        PyErr_SetExcInfo(NULL, NULL, NULL);
    }
    return previous;
#endif
}

/*
 * `padded_hex.encode("ascii")` failed inside
 *
 *     try:
 *         ascii_hex = padded_hex.encode("ascii")
 *     except UnicodeDecodeError:
 *         raise ValueError(f"hex string {padded_hex} may only contain ...")
 *
 * A failed *en*code raises UnicodeEncodeError, which that clause does not
 * catch, so the error simply carries on.  The clause is still carried out as
 * written: the name is looked up in builtins, the error is the one "being
 * handled" while that happens, and a match raises the ValueError.
 *
 * Called with the error set, its traceback entry for the encode already
 * added.  Takes over the reference to `padded`.  Always returns NULL.
 */
static HB_NOINLINE PyObject *
ut_encode_failed(PyObject *padded)
{
    PyObject *error = ut_take_exception();
    PyObject *outer = ut_swap_handled(error);

    PyObject *decode_error = PyObject_GetAttr(ut_builtins, ut_str_UnicodeDecodeError);
    if (decode_error == NULL) {
        UT_TRACEBACK("hexstr_to_bytes");
    }
    else {
        int matches = PyErr_GivenExceptionMatches((PyObject *)Py_TYPE(error), decode_error);
        Py_DECREF(decode_error);
        if (matches) {
            ut_raise(ut_str_ValueError,
                     PyUnicode_FromFormat(
                         "hex string %U may only contain [0-9a-fA-F] characters", padded));
            UT_TRACEBACK("hexstr_to_bytes");
        }
        else {
            ut_put_exception(Py_NewRef(error));   /* as it is: no second entry */
        }
    }

    Py_XDECREF(ut_swap_handled(outer));
    Py_XDECREF(outer);
    Py_DECREF(error);
    Py_DECREF(padded);
    return NULL;
}

/* hexstr_to_bytes(hexstr) for any str, subclasses included */
static HB_NOINLINE PyObject *
ut_hexstr_original(PyObject *hexstr)
{
    PyObject *non_prefixed, *padded, *ascii, *res;
    int prefixed;

#if PY_VERSION_HEX < 0x030C0000
    if (PyUnicode_READY(hexstr) < 0) {
        UT_RETURN_FAIL("hexstr_to_bytes");
    }
#endif
    /* if hexstr.startswith("0x") or hexstr.startswith("0X"): on the text
       itself, an overridden startswith() is not consulted */
    prefixed = (int)PyUnicode_Tailmatch(hexstr, ut_str_0x, 0, PyUnicode_GET_LENGTH(hexstr), -1);
    if (prefixed == 0) {
        prefixed = (int)PyUnicode_Tailmatch(hexstr, ut_str_0X, 0,
                                            PyUnicode_GET_LENGTH(hexstr), -1);
    }
    if (prefixed < 0) {
        UT_RETURN_FAIL("hexstr_to_bytes");
    }
    if (prefixed) {
        /* non_prefixed_hex = hexstr[2:] */
        if (PyUnicode_CheckExact(hexstr)) {
            non_prefixed = PyUnicode_Substring(hexstr, 2, PY_SSIZE_T_MAX);
        }
        else {
            /* a subclass is sliced through its own __getitem__; the upper
               bound mypyc passes is the largest integer it keeps unboxed */
            PyObject *start = PyLong_FromLong(2);
            PyObject *stop = PyLong_FromSsize_t(PY_SSIZE_T_MAX >> 1);
            PyObject *slice = NULL;
            non_prefixed = NULL;
            if (start != NULL && stop != NULL) {
                slice = PySlice_New(start, stop, NULL);
            }
            Py_XDECREF(start);
            Py_XDECREF(stop);
            if (slice != NULL) {
                non_prefixed = PyObject_GetItem(hexstr, slice);
                Py_DECREF(slice);
            }
            if (non_prefixed != NULL && !PyUnicode_Check(non_prefixed)) {
                hb_type_error("str", non_prefixed);
                Py_CLEAR(non_prefixed);
            }
        }
        if (non_prefixed == NULL) {
            UT_RETURN_FAIL("hexstr_to_bytes");
        }
#if PY_VERSION_HEX < 0x030C0000
        if (PyUnicode_READY(non_prefixed) < 0) {
            Py_DECREF(non_prefixed);
            UT_RETURN_FAIL("hexstr_to_bytes");
        }
#endif
    }
    else {
        non_prefixed = Py_NewRef(hexstr);
    }

    /* if not non_prefixed_hex: return b"" */
    if (PyUnicode_GET_LENGTH(non_prefixed) == 0) {
        Py_DECREF(non_prefixed);
        return Py_NewRef(ut_empty_bytes);
    }

    /* an odd-length hex string is left-padded to an even length */
    if (PyUnicode_GET_LENGTH(non_prefixed) & 1) {
        padded = PyUnicode_Concat(ut_str_0, non_prefixed);
        Py_DECREF(non_prefixed);
        if (padded == NULL) {
            UT_RETURN_FAIL("hexstr_to_bytes");
        }
    }
    else {
        padded = non_prefixed;
    }

    ascii = PyUnicode_AsASCIIString(padded);
    if (ascii == NULL) {
        UT_TRACEBACK("hexstr_to_bytes");
        return ut_encode_failed(padded);
    }
    Py_DECREF(padded);

    /*
     * return unhexlify(ascii_hex)
     *
     * ascii_hex is never empty and always has an even length here, so the only
     * thing unhexlify can object to is a character that is not a hex digit.
     */
    const Py_ssize_t nbytes = PyBytes_GET_SIZE(ascii) >> 1;
    res = PyBytes_FromStringAndSize(NULL, nbytes);
    if (res == NULL) {
        Py_DECREF(ascii);
        UT_RETURN_FAIL("hexstr_to_bytes");
    }
    if (HB_UNLIKELY(!hb_hex_decode((unsigned char *)PyBytes_AS_STRING(res),
                                   (const unsigned char *)PyBytes_AS_STRING(ascii), nbytes))) {
        Py_DECREF(ascii);
        Py_DECREF(res);
        PyErr_SetString(ut_binascii_error, "Non-hexadecimal digit found");
        UT_RETURN_FAIL("hexstr_to_bytes");
    }
    Py_DECREF(ascii);
    return res;
}

/*
 * The int branch of to_bytes() for any int, subclasses included (bool is
 * handled before it):
 *
 *     if val < 0:
 *         raise ValueError(f"Cannot convert negative integer {val} to bytes")
 *     else:
 *         return val.to_bytes(max(1, (val.bit_length() + 7) // 8), "big")
 *
 * mypyc keeps an int as a plain machine number when it fits in a machine word
 * less one bit, and as the Python object otherwise.  Only the object form can
 * be told apart from a plain int: there `val < 0` and `{val}` go through the
 * object, so an int subclass that overrides `__lt__` or `__str__` is asked for
 * large values and never for small ones.  `bit_length` and `to_bytes` always
 * work on the number itself.
 */
static HB_NOINLINE PyObject *
ut_int_original(PyObject *val)
{
    const long long unboxed_max = (long long)(PY_SSIZE_T_MAX >> 1);
    int overflow = 0;
    long long small = PyLong_AsLongLongAndOverflow(val, &overflow);
    if (small == -1 && overflow == 0 && PyErr_Occurred()) {
        UT_RETURN_FAIL("to_bytes");
    }
    const int unboxed = overflow == 0 && small <= unboxed_max && small >= -unboxed_max - 1;
    int negative;

    if (unboxed) {
        negative = small < 0;
    }
    else {
        negative = PyObject_RichCompareBool(val, ut_zero, Py_LT);
        if (negative < 0) {
            UT_RETURN_FAIL("to_bytes");
        }
    }
    if (negative) {
        PyObject *text = unboxed ? PyUnicode_FromFormat("%lld", small) : PyObject_Str(val);
        if (text == NULL) {
            UT_RETURN_FAIL("to_bytes");
        }
        PyObject *message =
            PyUnicode_FromFormat("Cannot convert negative integer %U to bytes", text);
        Py_DECREF(text);
        ut_raise(ut_str_ValueError, message);
        UT_RETURN_FAIL("to_bytes");
    }

    PyObject *bits_obj = PyObject_CallOneArg(ut_int_bit_length, val);
    if (bits_obj == NULL) {
        UT_RETURN_FAIL("to_bytes");
    }
    Py_ssize_t bits = PyLong_AsSsize_t(bits_obj);
    Py_DECREF(bits_obj);
    if (bits == -1 && PyErr_Occurred()) {
        UT_RETURN_FAIL("to_bytes");
    }
    Py_ssize_t length = (bits >> 3) + ((bits & 7) != 0);
    PyObject *length_obj = PyLong_FromSsize_t(length > 1 ? length : 1);
    if (length_obj == NULL) {
        UT_RETURN_FAIL("to_bytes");
    }
    PyObject *res = PyObject_CallFunctionObjArgs(ut_int_to_bytes, val, length_obj, ut_str_big, NULL);
    Py_DECREF(length_obj);
    if (res == NULL) {
        UT_RETURN_FAIL("to_bytes");
    }
    if (HB_UNLIKELY(!PyBytes_Check(res))) {
        hb_type_error("bytes", res);
        Py_DECREF(res);
        UT_RETURN_FAIL("to_bytes");
    }
    return res;
}

/* to_bytes(val) for anything */
static HB_NOINLINE PyObject *
ut_to_bytes_original(PyObject *val)
{
    if (PyBytes_Check(val)) {
        return Py_NewRef(val);
    }
    if (PyUnicode_Check(val)) {
        /* return hexstr_to_bytes(val) */
        PyObject *res = ut_hexstr_original(val);
        if (res == NULL) {
            UT_RETURN_FAIL("to_bytes");
        }
        return res;
    }
    if (PyByteArray_Check(val)) {
        return ut_bytes_of(val);
    }
    if (PyBool_Check(val)) {
        return Py_NewRef(val == Py_True ? ut_byte_true : ut_byte_false);
    }
    if (PyLong_Check(val)) {
        return ut_int_original(val);
    }

    /* isinstance(val, memoryview), the name looked up in builtins as before */
    PyObject *memoryview = PyObject_GetAttr(ut_builtins, ut_str_memoryview);
    if (memoryview == NULL) {
        UT_RETURN_FAIL("to_bytes");
    }
    int is_memoryview = PyObject_IsInstance(val, memoryview);
    Py_DECREF(memoryview);
    if (is_memoryview < 0) {
        UT_RETURN_FAIL("to_bytes");
    }
    if (is_memoryview) {
        return ut_bytes_of(val);
    }

    /* raise TypeError(f"Cannot convert {val!r} of type {type(val)} to bytes") */
    PyObject *shown = PyObject_CallMethodObjArgs(ut_fmt_repr, ut_str_format, val, ut_empty_str, NULL);
    if (shown == NULL) {
        UT_RETURN_FAIL("to_bytes");
    }
    PyObject *type_shown = PyObject_CallMethodObjArgs(
        ut_fmt_plain, ut_str_format, (PyObject *)Py_TYPE(val), ut_empty_str, NULL);
    if (type_shown == NULL) {
        Py_DECREF(shown);
        UT_RETURN_FAIL("to_bytes");
    }
    PyObject *message =
        PyUnicode_FromFormat("Cannot convert %U of type %U to bytes", shown, type_shown);
    Py_DECREF(shown);
    Py_DECREF(type_shown);
    ut_raise(ut_str_TypeError, message);
    UT_TRACEBACK("to_bytes");
    return NULL;
}

/* ------------------------------------------------------------------------
 * the two functions
 * ---------------------------------------------------------------------- */

static PyObject *
ut_to_bytes(PyObject *Py_UNUSED(module), PyObject *const *args, Py_ssize_t nargs,
            PyObject *kwnames)
{
    PyObject *val, *res;
    if (HB_LIKELY(kwnames == NULL && nargs == 1)) {
        val = args[0];
    }
    else if (!hb_parse_args("to_bytes", &ut_kw_val, ut_kwtuple_val, 1, args, nargs, kwnames,
                            &val)) {
        return NULL;
    }

    /* bytes, and instances of its subclasses, are returned as they are */
    if (PyBytes_Check(val)) {
        return Py_NewRef(val);
    }
    if (HB_LIKELY(ut_fast_enabled)) {
        PyTypeObject *tp = Py_TYPE(val);
        if (tp == &PyUnicode_Type) {
            res = ut_from_hex(val);
        }
        else if (tp == &PyLong_Type) {
            res = ut_from_int(val);
        }
        else if (tp == &PyBool_Type) {
            return Py_NewRef(val == Py_True ? ut_byte_true : ut_byte_false);
        }
        else if (tp == &PyByteArray_Type) {
#ifdef Py_GIL_DISABLED
            res = ut_from_exporter(val);
#else
            res = PyBytes_FromStringAndSize(PyByteArray_AS_STRING(val),
                                            PyByteArray_GET_SIZE(val));
#endif
        }
        else if (tp == &PyMemoryView_Type) {
            res = ut_from_exporter(val);
        }
        else {
            return ut_to_bytes_original(val);
        }
        if (HB_LIKELY(res != NULL)) {
            return res;
        }
        if (HB_UNLIKELY(PyErr_Occurred())) {
            /* out of memory for the result */
            if (tp == &PyUnicode_Type) {
                UT_TRACEBACK("hexstr_to_bytes");
            }
            UT_RETURN_FAIL("to_bytes");
        }
    }
    return ut_to_bytes_original(val);
}

static PyObject *
ut_hexstr_to_bytes(PyObject *Py_UNUSED(module), PyObject *const *args, Py_ssize_t nargs,
                   PyObject *kwnames)
{
    PyObject *hexstr;
    if (HB_LIKELY(kwnames == NULL && nargs == 1)) {
        hexstr = args[0];
    }
    else if (!hb_parse_args("hexstr_to_bytes", &ut_kw_hexstr, ut_kwtuple_hexstr, 1, args, nargs,
                            kwnames, &hexstr)) {
        return NULL;
    }
    if (HB_UNLIKELY(!PyUnicode_Check(hexstr))) {
        hb_type_error("str", hexstr);
        UT_RETURN_FAIL("hexstr_to_bytes");
    }
    if (HB_LIKELY(ut_fast_enabled && PyUnicode_CheckExact(hexstr))) {
        PyObject *res = ut_from_hex(hexstr);
        if (HB_LIKELY(res != NULL)) {
            return res;
        }
        if (HB_UNLIKELY(PyErr_Occurred())) {
            UT_RETURN_FAIL("hexstr_to_bytes");   /* out of memory for the result */
        }
    }
    return ut_hexstr_original(hexstr);
}

static PyObject *
ut_fast_paths_enabled(PyObject *Py_UNUSED(module), PyObject *Py_UNUSED(ignored))
{
    return PyBool_FromLong(ut_fast_enabled);
}

/* ------------------------------------------------------------------------
 * module
 * ---------------------------------------------------------------------- */

/* The docstrings are the signature lines mypyc generated: they give the
   functions the same __text_signature__, and the same (empty) __doc__. */
static PyMethodDef ut_methods[] = {
    {"to_bytes", (PyCFunction)(void (*)(void))ut_to_bytes, METH_FASTCALL | METH_KEYWORDS,
     "to_bytes(val)\n--\n\n"},
    {"hexstr_to_bytes", (PyCFunction)(void (*)(void))ut_hexstr_to_bytes,
     METH_FASTCALL | METH_KEYWORDS, "hexstr_to_bytes(hexstr)\n--\n\n"},
    {"_fast_paths_enabled", ut_fast_paths_enabled, METH_NOARGS,
     "True while to_bytes() takes the direct C route (for tests)."},
    {NULL, NULL, 0, NULL},
};

static struct PyModuleDef ut_moduledef = {
    PyModuleDef_HEAD_INIT,
    .m_name = "faster_hexbytes._utils",
    .m_doc = NULL,
    .m_size = -1,
    .m_methods = ut_methods,
};

static int
ut_init(PyObject *module)
{
    PyObject *binascii = NULL;
    int disabled;

    ut_globals = Py_XNewRef(PyModule_GetDict(module));
    if (ut_globals == NULL) {
        return -1;
    }

#define UT_INTERN(var, text)                              \
    do {                                                  \
        var = PyUnicode_InternFromString(text);           \
        if (var == NULL) { return -1; }                   \
    } while (0)
    UT_INTERN(ut_empty_str, "");
    UT_INTERN(ut_str_0x, "0x");
    UT_INTERN(ut_str_0X, "0X");
    UT_INTERN(ut_str_0, "0");
    UT_INTERN(ut_str_big, "big");
    UT_INTERN(ut_str_format, "format");
    UT_INTERN(ut_fmt_repr, "{!r:{}}");
    UT_INTERN(ut_fmt_plain, "{:{}}");
    UT_INTERN(ut_str_memoryview, "memoryview");
    UT_INTERN(ut_str_ValueError, "ValueError");
    UT_INTERN(ut_str_TypeError, "TypeError");
    UT_INTERN(ut_str_UnicodeDecodeError, "UnicodeDecodeError");
    UT_INTERN(ut_kw_val, "val");
    UT_INTERN(ut_kw_hexstr, "hexstr");
#undef UT_INTERN

    ut_kwtuple_val = PyTuple_Pack(1, ut_kw_val);
    ut_kwtuple_hexstr = PyTuple_Pack(1, ut_kw_hexstr);
    ut_zero = PyLong_FromLong(0);
    ut_byte_false = PyBytes_FromStringAndSize("\x00", 1);
    ut_byte_true = PyBytes_FromStringAndSize("\x01", 1);
    ut_empty_bytes = PyBytes_FromStringAndSize(NULL, 0);
    if (ut_kwtuple_val == NULL || ut_kwtuple_hexstr == NULL || ut_zero == NULL
        || ut_byte_false == NULL || ut_byte_true == NULL || ut_empty_bytes == NULL) {
        return -1;
    }

    ut_int_bit_length = PyObject_GetAttrString((PyObject *)&PyLong_Type, "bit_length");
    ut_int_to_bytes = PyObject_GetAttrString((PyObject *)&PyLong_Type, "to_bytes");
    ut_builtins = PyImport_ImportModule("builtins");
    if (ut_int_bit_length == NULL || ut_int_to_bytes == NULL || ut_builtins == NULL) {
        return -1;
    }

    /* the exception binascii.unhexlify raises for a character that is not a hex digit */
    binascii = PyImport_ImportModule("binascii");
    if (binascii == NULL) {
        return -1;
    }
    ut_binascii_error = PyObject_GetAttrString(binascii, "Error");
    Py_DECREF(binascii);
    if (ut_binascii_error == NULL) {
        return -1;
    }
    if (!PyExceptionClass_Check(ut_binascii_error)) {
        PyErr_SetString(PyExc_TypeError, "binascii.Error is not an exception class");
        return -1;
    }

    disabled = hb_env_disabled();
    if (disabled < 0) {
        return -1;
    }
    ut_fast_enabled = !disabled;
    return 0;
}

PyMODINIT_FUNC
PyInit__utils(void)
{
    PyObject *module = PyModule_Create(&ut_moduledef);
    if (module == NULL) {
        return NULL;
    }
#ifdef Py_GIL_DISABLED
    PyUnstable_Module_SetGIL(module, Py_MOD_GIL_NOT_USED);
#endif
    if (ut_init(module) < 0) {
        Py_DECREF(module);
        return NULL;
    }
    return module;
}
