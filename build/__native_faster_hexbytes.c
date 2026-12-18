#ifndef DIFFCHECK_PLACEHOLDER
#define DIFFCHECK_PLACEHOLDER 0
#endif
#include <init.c>
#include <getargs.c>
#include <getargsfast.c>
#include <int_ops.c>
#include <float_ops.c>
#include <str_ops.c>
#include <bytes_ops.c>
#include <list_ops.c>
#include <dict_ops.c>
#include <set_ops.c>
#include <tuple_ops.c>
#include <exc_ops.c>
#include <misc_ops.c>
#include <locks.c>
#include <generic_ops.c>
#include <pythonsupport.c>
#include <function_wrapper.c>
#include "__native_faster_hexbytes.h"
#include "__native_internal_faster_hexbytes.h"
static PyMethodDef faster_hexbytesmodule_methods[] = {
    {NULL, NULL, 0, NULL}
};

static int CPyExec_faster_hexbytes__impl(PyObject *module)
{
    PyObject* modname = NULL;
    modname = PyObject_GetAttrString((PyObject *)CPyModule_faster_hexbytes__internal, "__name__");
    CPyStatic_faster_hexbytes___globals = PyModule_GetDict(CPyModule_faster_hexbytes__internal);
    if (unlikely(CPyStatic_faster_hexbytes___globals == NULL))
        goto fail;
    char result = CPyDef_faster_hexbytes_____top_level__();
    if (result == 2)
        goto fail;
    Py_DECREF(modname);
    return 0;
    fail:
    Py_CLEAR(CPyModule_faster_hexbytes__internal);
    Py_CLEAR(modname);
    return -1;
}
int CPyExec_faster_hexbytes(PyObject *module)
{
    return CPyImport_Exec(module, CPyExec_faster_hexbytes__impl, &CPyImportState_faster_hexbytes, &CPyModule_faster_hexbytes);
}
static struct PyModuleDef faster_hexbytesmodule = {
    PyModuleDef_HEAD_INIT,
    "faster_hexbytes",
    NULL, /* docstring */
    0,       /* size of per-interpreter state of the module */
    faster_hexbytesmodule_methods,
    NULL,
};

PyObject *CPyInitOnly_faster_hexbytes(void)
{
    if (CPyModule_faster_hexbytes__internal) {
        Py_INCREF(CPyModule_faster_hexbytes__internal);
        return CPyModule_faster_hexbytes__internal;
    }
    CPyModule_faster_hexbytes__internal = PyModule_Create(&faster_hexbytesmodule);
    return CPyModule_faster_hexbytes__internal;
}

PyObject *CPyInit_faster_hexbytes(void)
{
    PyObject* modname = NULL;
    PyObject *initializing_spec = NULL;
    if (CPyModule_faster_hexbytes__internal) {
        Py_INCREF(CPyModule_faster_hexbytes__internal);
        return CPyModule_faster_hexbytes__internal;
    }
    CPyModule_faster_hexbytes__internal = PyModule_Create(&faster_hexbytesmodule);
    if (unlikely(CPyModule_faster_hexbytes__internal == NULL))
        goto fail;
    modname = PyUnicode_FromString("faster_hexbytes");
    if (modname == NULL) CPyError_OutOfMemory();
    int rv = 0;
    PyObject *mod_dict = PyImport_GetModuleDict();
    PyObject *shared_lib = NULL;
    rv = PyDict_GetItemStringRef(mod_dict, "faster_hexbytes__mypyc", &shared_lib);
    if (rv < 0) goto fail;
    PyObject *shared_lib_file = PyObject_GetAttrString(shared_lib, "__file__");
    if (shared_lib_file == NULL) goto fail;
    PyObject *ext_suffix = PyUnicode_FromString(".cpython-315-x86_64-linux-gnu.so");
    if (ext_suffix == NULL) CPyError_OutOfMemory();
    Py_ssize_t is_pkg = 1;
    rv = CPyImport_SetDunderAttrs(CPyModule_faster_hexbytes__internal, modname, shared_lib_file, ext_suffix, is_pkg);
    Py_DECREF(ext_suffix);
    Py_DECREF(shared_lib_file);
    if (rv < 0) goto fail;
    initializing_spec = CPyImport_BeginInitializing(CPyModule_faster_hexbytes__internal);
    if (initializing_spec == NULL)
        goto fail;
    if (PyObject_SetItem(PyImport_GetModuleDict(), modname, CPyModule_faster_hexbytes__internal) < 0)
        goto fail;
    Py_CLEAR(modname);
    if (CPyExec_faster_hexbytes(CPyModule_faster_hexbytes__internal) != 0)
        goto fail;
    rv = CPyImport_EndInitializing(initializing_spec);
    initializing_spec = NULL;
    if (rv < 0)
        goto fail;
    return CPyModule_faster_hexbytes__internal;
    fail:
    {
            PyObject *exc_type, *exc_val, *exc_tb;
            PyErr_Fetch(&exc_type, &exc_val, &exc_tb);
            if (modname == NULL) {
                    modname = PyUnicode_FromString("faster_hexbytes");
                    if (modname == NULL) CPyError_OutOfMemory();
                }
                PyObject_DelItem(PyImport_GetModuleDict(), modname);
                PyErr_Clear();
                Py_DECREF(modname);
                if (initializing_spec != NULL) {
                        CPyImport_EndInitializing(initializing_spec);
                        PyErr_Clear();
                    }
                    Py_CLEAR(CPyModule_faster_hexbytes__internal);
                    PyErr_Restore(exc_type, exc_val, exc_tb);
            }
            return NULL;
        }
        
char CPyDef_faster_hexbytes_____top_level__(void) {
    void *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    char cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    void *cpy_r_r11;
    void *cpy_r_r12;
    void *cpy_r_r13;
    void *cpy_r_r14;
    char cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    void *cpy_r_r20;
    void *cpy_r_r21;
    PyObject **cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    CPyPtr cpy_r_r36;
    CPyPtr cpy_r_r37;
    PyObject *cpy_r_r38;
    PyObject *cpy_r_r39;
    int32_t cpy_r_r40;
    char cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject **cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    int32_t cpy_r_r52;
    char cpy_r_r53;
    char cpy_r_r54;
    cpy_r_r0 = (void *)&CPyModule_builtins;
    cpy_r_r1 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'builtins' */
    cpy_r_r2 = CPyImport_GetModuleCacheForImport(cpy_r_r0, cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r3 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r4 = cpy_r_r2 != cpy_r_r3;
    if (cpy_r_r4) goto CPyL4;
    cpy_r_r5 = PyImport_Import(cpy_r_r1);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r0, cpy_r_r5);
    CPy_DECREF(cpy_r_r5);
CPyL4: ;
    cpy_r_r6 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('version',) */
    cpy_r_r7 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('__version',) */
    cpy_r_r8 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'importlib.metadata' */
    cpy_r_r9 = CPyStatic_faster_hexbytes___globals;
    cpy_r_r10 = CPyImport_ImportFromMany(cpy_r_r8, cpy_r_r6, cpy_r_r7, cpy_r_r9);
    if (unlikely(cpy_r_r10 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r11 = (void *)&CPyModule_importlib___metadata;
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r11, cpy_r_r10);
    CPy_DECREF(cpy_r_r10);
    cpy_r_r12 = (void *)&CPyModule_faster_hexbytes___main;
    cpy_r_r13 = (void *)&CPyImportState_faster_hexbytes___main;
    cpy_r_r14 = CPyModuleLockAPI_faster_hexbytes;
    cpy_r_r15 = CPyImport_IsInitialized(cpy_r_r13);
    if (!cpy_r_r15) goto CPyL8;
    cpy_r_r16 = PyImport_GetModuleDict();
    cpy_r_r17 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes.main' */
    cpy_r_r18 = CPyDict_GetItem(cpy_r_r16, cpy_r_r17);
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r19 = cpy_r_r18;
    goto CPyL12;
CPyL8: ;
    cpy_r_r20 = CPyInitOnly_faster_hexbytes___main;
    cpy_r_r21 = CPyExec_faster_hexbytes___main;
    cpy_r_r22 = (PyObject **)&CPyModule_faster_hexbytes___main__internal;
    cpy_r_r23 = PyImport_GetModuleDict();
    cpy_r_r24 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes__mypyc' */
    cpy_r_r25 = CPyDict_GetItem(cpy_r_r23, cpy_r_r24);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r26 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '__file__' */
    cpy_r_r27 = CPyObject_GetAttr(cpy_r_r25, cpy_r_r26);
    CPy_DECREF(cpy_r_r25);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r28 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '.cpython-315-x86_64-linux-gnu.so' */
    cpy_r_r29 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes.main' */
    cpy_r_r30 = CPyImport_ImportNative(cpy_r_r29, cpy_r_r20, cpy_r_r21, cpy_r_r22, cpy_r_r12, cpy_r_r13, cpy_r_r14, cpy_r_r27, cpy_r_r28, 0);
    CPy_DECREF(cpy_r_r27);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r19 = cpy_r_r30;
CPyL12: ;
    cpy_r_r31 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('HexBytes',) */
    cpy_r_r32 = CPyStatic_faster_hexbytes___globals;
    cpy_r_r33 = CPyImport_GetNativeAttrs(cpy_r_r19, cpy_r_r31, cpy_r_r31, cpy_r_r32);
    CPy_DECREF(cpy_r_r19);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    } else
        goto CPyL21;
CPyL13: ;
    cpy_r_r34 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'HexBytes' */
    cpy_r_r35 = PyList_New(1);
    if (unlikely(cpy_r_r35 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r36 = (CPyPtr)((CPyPtr)cpy_r_r35 + offsetof(PyListObject, ob_item));
    cpy_r_r37 = *(CPyPtr *)cpy_r_r36;
    CPy_INCREF(cpy_r_r34);
    *(PyObject * *)cpy_r_r37 = cpy_r_r34;
    cpy_r_r38 = CPyStatic_faster_hexbytes___globals;
    cpy_r_r39 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '__all__' */
    cpy_r_r40 = CPyDict_SetItem(cpy_r_r38, cpy_r_r39, cpy_r_r35);
    CPy_DECREF_NO_IMM(cpy_r_r35);
    cpy_r_r41 = cpy_r_r40 >= 0;
    if (unlikely(!cpy_r_r41)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    cpy_r_r42 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'hexbytes' */
    cpy_r_r43 = CPyStatic_faster_hexbytes___globals;
    cpy_r_r44 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '__version' */
    cpy_r_r45 = CPyDict_GetItem(cpy_r_r43, cpy_r_r44);
    if (unlikely(cpy_r_r45 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    PyObject *cpy_r_r46[1] = {cpy_r_r42};
    cpy_r_r47 = (PyObject **)&cpy_r_r46;
    cpy_r_r48 = PyObject_Vectorcall(cpy_r_r45, cpy_r_r47, 1, 0);
    CPy_DECREF(cpy_r_r45);
    if (unlikely(cpy_r_r48 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    if (likely(PyUnicode_Check(cpy_r_r48)))
        cpy_r_r49 = cpy_r_r48;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/__init__.py", "<module>", 11, CPyStatic_faster_hexbytes___globals, "str", cpy_r_r48);
        goto CPyL20;
    }
    cpy_r_r50 = CPyStatic_faster_hexbytes___globals;
    cpy_r_r51 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '__version__' */
    cpy_r_r52 = CPyDict_SetItem(cpy_r_r50, cpy_r_r51, cpy_r_r49);
    CPy_DECREF(cpy_r_r49);
    cpy_r_r53 = cpy_r_r52 >= 0;
    if (unlikely(!cpy_r_r53)) {
        CPy_AddTraceback("faster_hexbytes/__init__.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_faster_hexbytes___globals);
        goto CPyL20;
    }
    return 1;
CPyL20: ;
    cpy_r_r54 = 2;
    return cpy_r_r54;
CPyL21: ;
    CPy_DECREF(cpy_r_r33);
    goto CPyL13;
}
        static PyMethodDef _utilsmodule_methods[] = {
            {"to_bytes", (PyCFunction)CPyPy__utils___to_bytes, METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("to_bytes(val)\n--\n\n") /* docstring */},
            {"hexstr_to_bytes", (PyCFunction)CPyPy__utils___hexstr_to_bytes, METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("hexstr_to_bytes(hexstr)\n--\n\n") /* docstring */},
            {NULL, NULL, 0, NULL}
        };
        
        static int CPyExec_faster_hexbytes____utils__impl(PyObject *module)
        {
            PyObject* modname = NULL;
            modname = PyObject_GetAttrString((PyObject *)CPyModule_faster_hexbytes____utils__internal, "__name__");
            CPyStatic__utils___globals = PyModule_GetDict(CPyModule_faster_hexbytes____utils__internal);
            if (unlikely(CPyStatic__utils___globals == NULL))
                goto fail;
            char result = CPyDef__utils_____top_level__();
            if (result == 2)
                goto fail;
            Py_DECREF(modname);
            return 0;
            fail:
            Py_CLEAR(CPyModule_faster_hexbytes____utils__internal);
            Py_CLEAR(modname);
            CPy_XDECREF(CPyStatic__utils___unhexlify);
            CPyStatic__utils___unhexlify = NULL;
            return -1;
        }
        int CPyExec_faster_hexbytes____utils(PyObject *module)
        {
            return CPyImport_Exec(module, CPyExec_faster_hexbytes____utils__impl, &CPyImportState_faster_hexbytes____utils, &CPyModule_faster_hexbytes____utils);
        }
        static struct PyModuleDef _utilsmodule = {
            PyModuleDef_HEAD_INIT,
            "faster_hexbytes._utils",
            NULL, /* docstring */
            0,       /* size of per-interpreter state of the module */
            _utilsmodule_methods,
            NULL,
        };
        
        PyObject *CPyInitOnly_faster_hexbytes____utils(void)
        {
            if (CPyModule_faster_hexbytes____utils__internal) {
                Py_INCREF(CPyModule_faster_hexbytes____utils__internal);
                return CPyModule_faster_hexbytes____utils__internal;
            }
            CPyModule_faster_hexbytes____utils__internal = PyModule_Create(&_utilsmodule);
            return CPyModule_faster_hexbytes____utils__internal;
        }
        
        PyObject *CPyInit_faster_hexbytes____utils(void)
        {
            PyObject* modname = NULL;
            PyObject *initializing_spec = NULL;
            if (CPyModule_faster_hexbytes____utils__internal) {
                Py_INCREF(CPyModule_faster_hexbytes____utils__internal);
                return CPyModule_faster_hexbytes____utils__internal;
            }
            CPyModule_faster_hexbytes____utils__internal = PyModule_Create(&_utilsmodule);
            if (unlikely(CPyModule_faster_hexbytes____utils__internal == NULL))
                goto fail;
            modname = PyUnicode_FromString("faster_hexbytes._utils");
            if (modname == NULL) CPyError_OutOfMemory();
            int rv = 0;
            PyObject *mod_dict = PyImport_GetModuleDict();
            PyObject *shared_lib = NULL;
            rv = PyDict_GetItemStringRef(mod_dict, "faster_hexbytes__mypyc", &shared_lib);
            if (rv < 0) goto fail;
            PyObject *shared_lib_file = PyObject_GetAttrString(shared_lib, "__file__");
            if (shared_lib_file == NULL) goto fail;
            PyObject *ext_suffix = PyUnicode_FromString(".cpython-315-x86_64-linux-gnu.so");
            if (ext_suffix == NULL) CPyError_OutOfMemory();
            Py_ssize_t is_pkg = 0;
            rv = CPyImport_SetDunderAttrs(CPyModule_faster_hexbytes____utils__internal, modname, shared_lib_file, ext_suffix, is_pkg);
            Py_DECREF(ext_suffix);
            Py_DECREF(shared_lib_file);
            if (rv < 0) goto fail;
            initializing_spec = CPyImport_BeginInitializing(CPyModule_faster_hexbytes____utils__internal);
            if (initializing_spec == NULL)
                goto fail;
            if (PyObject_SetItem(PyImport_GetModuleDict(), modname, CPyModule_faster_hexbytes____utils__internal) < 0)
                goto fail;
            Py_CLEAR(modname);
            if (CPyExec_faster_hexbytes____utils(CPyModule_faster_hexbytes____utils__internal) != 0)
                goto fail;
            rv = CPyImport_EndInitializing(initializing_spec);
            initializing_spec = NULL;
            if (rv < 0)
                goto fail;
            return CPyModule_faster_hexbytes____utils__internal;
            fail:
            {
                    PyObject *exc_type, *exc_val, *exc_tb;
                    PyErr_Fetch(&exc_type, &exc_val, &exc_tb);
                    if (modname == NULL) {
                            modname = PyUnicode_FromString("faster_hexbytes._utils");
                            if (modname == NULL) CPyError_OutOfMemory();
                        }
                        PyObject_DelItem(PyImport_GetModuleDict(), modname);
                        PyErr_Clear();
                        Py_DECREF(modname);
                        if (initializing_spec != NULL) {
                                CPyImport_EndInitializing(initializing_spec);
                                PyErr_Clear();
                            }
                            Py_CLEAR(CPyModule_faster_hexbytes____utils__internal);
                            PyErr_Restore(exc_type, exc_val, exc_tb);
                    }
                    return NULL;
                }
                
PyObject *CPyDef__utils___to_bytes(PyObject *cpy_r_val) {
    char cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    char cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject **cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    char cpy_r_r12;
    char cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    char cpy_r_r17;
    CPyTagged cpy_r_r18;
    int64_t cpy_r_r19;
    char cpy_r_r20;
    int64_t cpy_r_r21;
    char cpy_r_r22;
    char cpy_r_r23;
    char cpy_r_r24;
    char cpy_r_r25;
    PyObject *cpy_r_r26;
    CPyTagged cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject **cpy_r_r35;
    PyObject *cpy_r_r36;
    CPyTagged cpy_r_r37;
    CPyTagged cpy_r_r38;
    CPyTagged cpy_r_r39;
    CPyTagged cpy_r_r40;
    CPyTagged cpy_r_r41;
    int64_t cpy_r_r42;
    char cpy_r_r43;
    int64_t cpy_r_r44;
    char cpy_r_r45;
    char cpy_r_r46;
    char cpy_r_r47;
    CPyTagged cpy_r_r48;
    int64_t cpy_r_r49;
    char cpy_r_r50;
    int64_t cpy_r_r51;
    int64_t cpy_r_r52;
    CPyPtr cpy_r_r53;
    void *cpy_r_r54;
    int64_t cpy_r_r55;
    char cpy_r_r56;
    PyObject *cpy_r_r57;
    PyObject *cpy_r_r58;
    PyObject *cpy_r_r59;
    PyObject *cpy_r_r60;
    PyObject *cpy_r_r61;
    int32_t cpy_r_r62;
    char cpy_r_r63;
    char cpy_r_r64;
    PyObject *cpy_r_r65;
    PyObject **cpy_r_r67;
    PyObject *cpy_r_r68;
    PyObject *cpy_r_r69;
    PyObject *cpy_r_r70;
    PyObject *cpy_r_r71;
    PyObject *cpy_r_r72;
    PyObject *cpy_r_r73;
    PyObject *cpy_r_r74;
    PyObject **cpy_r_r76;
    PyObject *cpy_r_r77;
    PyObject *cpy_r_r78;
    PyObject *cpy_r_r79;
    PyObject *cpy_r_r80;
    PyObject *cpy_r_r81;
    PyObject *cpy_r_r82;
    PyObject **cpy_r_r84;
    PyObject *cpy_r_r85;
    PyObject *cpy_r_r86;
    PyObject *cpy_r_r87;
    CPyPtr cpy_r_r88;
    CPyPtr cpy_r_r89;
    CPyPtr cpy_r_r90;
    CPyPtr cpy_r_r91;
    CPyPtr cpy_r_r92;
    CPyPtr cpy_r_r93;
    PyObject *cpy_r_r94;
    PyObject *cpy_r_r95;
    PyObject *cpy_r_r96;
    PyObject *cpy_r_r97;
    PyObject **cpy_r_r99;
    PyObject *cpy_r_r100;
    PyObject *cpy_r_r101;
    cpy_r_r0 = PyBytes_Check(cpy_r_val);
    if (!cpy_r_r0) goto CPyL3;
    CPy_INCREF(cpy_r_val);
    if (likely(PyBytes_Check(cpy_r_val)))
        cpy_r_r1 = cpy_r_val;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/_utils.py", "to_bytes", 19, CPyStatic__utils___globals, "bytes", cpy_r_val);
        goto CPyL63;
    }
    return cpy_r_r1;
CPyL3: ;
    cpy_r_r2 = PyUnicode_Check(cpy_r_val);
    if (!cpy_r_r2) goto CPyL7;
    CPy_INCREF(cpy_r_val);
    if (likely(PyUnicode_Check(cpy_r_val)))
        cpy_r_r3 = cpy_r_val;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/_utils.py", "to_bytes", 21, CPyStatic__utils___globals, "str", cpy_r_val);
        goto CPyL63;
    }
    cpy_r_r4 = CPyDef__utils___hexstr_to_bytes(cpy_r_r3);
    CPy_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    return cpy_r_r4;
CPyL7: ;
    cpy_r_r5 = PyByteArray_Check(cpy_r_val);
    if (!cpy_r_r5) goto CPyL12;
    CPy_INCREF(cpy_r_val);
    if (likely(PyByteArray_Check(cpy_r_val)))
        cpy_r_r6 = cpy_r_val;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/_utils.py", "to_bytes", 23, CPyStatic__utils___globals, "bytearray", cpy_r_val);
        goto CPyL63;
    }
    cpy_r_r7 = (PyObject *)&PyBytes_Type;
    PyObject *cpy_r_r8[1] = {cpy_r_r6};
    cpy_r_r9 = (PyObject **)&cpy_r_r8;
    cpy_r_r10 = PyObject_Vectorcall(cpy_r_r7, cpy_r_r9, 1, 0);
    if (unlikely(cpy_r_r10 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL64;
    }
    CPy_DECREF(cpy_r_r6);
    if (likely(PyBytes_Check(cpy_r_r10)))
        cpy_r_r11 = cpy_r_r10;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/_utils.py", "to_bytes", 23, CPyStatic__utils___globals, "bytes", cpy_r_r10);
        goto CPyL63;
    }
    return cpy_r_r11;
CPyL12: ;
    cpy_r_r12 = PyBool_Check(cpy_r_val);
    if (!cpy_r_r12) goto CPyL18;
    if (unlikely(!PyBool_Check(cpy_r_val))) {
        CPy_TypeError("bool", cpy_r_val); cpy_r_r13 = 2;
    } else
        cpy_r_r13 = cpy_r_val == Py_True;
    if (unlikely(cpy_r_r13 == 2)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    if (!cpy_r_r13) goto CPyL16;
    cpy_r_r14 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* b'\x01' */
    CPy_INCREF(cpy_r_r14);
    cpy_r_r15 = cpy_r_r14;
    goto CPyL17;
CPyL16: ;
    cpy_r_r16 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* b'\x00' */
    CPy_INCREF(cpy_r_r16);
    cpy_r_r15 = cpy_r_r16;
CPyL17: ;
    return cpy_r_r15;
CPyL18: ;
    cpy_r_r17 = PyLong_Check(cpy_r_val);
    if (!cpy_r_r17) goto CPyL49;
    if (likely(PyLong_Check(cpy_r_val)))
        cpy_r_r18 = CPyTagged_FromObject(cpy_r_val);
    else {
        CPy_TypeError("int", cpy_r_val); cpy_r_r18 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r18 == CPY_INT_TAG)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r19 = cpy_r_r18 & 1;
    cpy_r_r20 = cpy_r_r19 != 0;
    if (cpy_r_r20) goto CPyL22;
    cpy_r_r21 = 0 & 1;
    cpy_r_r22 = cpy_r_r21 != 0;
    if (!cpy_r_r22) goto CPyL23;
CPyL22: ;
    cpy_r_r23 = CPyTagged_IsLt_(cpy_r_r18, 0);
    cpy_r_r24 = cpy_r_r23;
    goto CPyL24;
CPyL23: ;
    cpy_r_r25 = (Py_ssize_t)cpy_r_r18 < (Py_ssize_t)0;
    cpy_r_r24 = cpy_r_r25;
CPyL24: ;
    CPyTagged_DECREF(cpy_r_r18);
    if (!cpy_r_r24) goto CPyL32;
    cpy_r_r26 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'Cannot convert negative integer ' */
    if (likely(PyLong_Check(cpy_r_val)))
        cpy_r_r27 = CPyTagged_FromObject(cpy_r_val);
    else {
        CPy_TypeError("int", cpy_r_val); cpy_r_r27 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r27 == CPY_INT_TAG)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r28 = CPyTagged_Str(cpy_r_r27);
    CPyTagged_DECREF(cpy_r_r27);
    if (unlikely(cpy_r_r28 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r29 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ' to bytes' */
    cpy_r_r30 = CPyStr_Build(3, cpy_r_r26, cpy_r_r28, cpy_r_r29);
    CPy_DECREF(cpy_r_r28);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r31 = CPyImport_GetModuleCache(&CPyModule_builtins);
    cpy_r_r32 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'ValueError' */
    cpy_r_r33 = CPyObject_GetAttr(cpy_r_r31, cpy_r_r32);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL65;
    }
    PyObject *cpy_r_r34[1] = {cpy_r_r30};
    cpy_r_r35 = (PyObject **)&cpy_r_r34;
    cpy_r_r36 = PyObject_Vectorcall(cpy_r_r33, cpy_r_r35, 1, 0);
    CPy_DECREF(cpy_r_r33);
    if (unlikely(cpy_r_r36 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL65;
    }
    CPy_DECREF(cpy_r_r30);
    CPy_Raise(cpy_r_r36);
    CPy_DECREF(cpy_r_r36);
    if (unlikely(!0)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    CPy_Unreachable();
CPyL32: ;
    if (likely(PyLong_Check(cpy_r_val)))
        cpy_r_r37 = CPyTagged_FromObject(cpy_r_val);
    else {
        CPy_TypeError("int", cpy_r_val); cpy_r_r37 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r37 == CPY_INT_TAG)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    if (likely(PyLong_Check(cpy_r_val)))
        cpy_r_r38 = CPyTagged_FromObject(cpy_r_val);
    else {
        CPy_TypeError("int", cpy_r_val); cpy_r_r38 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r38 == CPY_INT_TAG)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL66;
    }
    cpy_r_r39 = CPyTagged_BitLength(cpy_r_r38);
    CPyTagged_DECREF(cpy_r_r38);
    if (unlikely(cpy_r_r39 == CPY_INT_TAG)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL66;
    }
    cpy_r_r40 = CPyTagged_Add(cpy_r_r39, 14);
    CPyTagged_DECREF(cpy_r_r39);
    cpy_r_r41 = CPyTagged_Rshift(cpy_r_r40, 6);
    CPyTagged_DECREF(cpy_r_r40);
    if (unlikely(cpy_r_r41 == CPY_INT_TAG)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL66;
    }
    cpy_r_r42 = cpy_r_r41 & 1;
    cpy_r_r43 = cpy_r_r42 != 0;
    if (cpy_r_r43) goto CPyL38;
    cpy_r_r44 = 2 & 1;
    cpy_r_r45 = cpy_r_r44 != 0;
    if (!cpy_r_r45) goto CPyL39;
CPyL38: ;
    cpy_r_r46 = CPyTagged_IsLt_(2, cpy_r_r41);
    if (cpy_r_r46) {
        goto CPyL40;
    } else
        goto CPyL67;
CPyL39: ;
    cpy_r_r47 = (Py_ssize_t)cpy_r_r41 > (Py_ssize_t)2;
    if (!cpy_r_r47) goto CPyL67;
CPyL40: ;
    cpy_r_r48 = cpy_r_r41;
    goto CPyL42;
CPyL41: ;
    cpy_r_r48 = 2;
CPyL42: ;
    cpy_r_r49 = cpy_r_r48 & 1;
    cpy_r_r50 = cpy_r_r49 == 0;
    if (!cpy_r_r50) goto CPyL44;
    cpy_r_r51 = (Py_ssize_t)cpy_r_r48 >> 1;
    CPyTagged_DECREF(cpy_r_r48);
    cpy_r_r52 = cpy_r_r51;
    goto CPyL47;
CPyL44: ;
    cpy_r_r53 = cpy_r_r48 ^ 1;
    cpy_r_r54 = (void *)cpy_r_r53;
    cpy_r_r55 = CPyLong_AsInt64(cpy_r_r54);
    cpy_r_r56 = cpy_r_r55 == -113;
    if (unlikely(cpy_r_r56)) goto CPyL46;
CPyL45: ;
    cpy_r_r52 = cpy_r_r55;
    CPyTagged_DECREF(cpy_r_r48);
    goto CPyL47;
CPyL46: ;
    cpy_r_r57 = PyErr_Occurred();
    if (unlikely(cpy_r_r57 != NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL68;
    } else
        goto CPyL45;
CPyL47: ;
    cpy_r_r58 = CPyTagged_ToBigEndianBytes(cpy_r_r37, cpy_r_r52, 0);
    CPyTagged_DECREF(cpy_r_r37);
    if (unlikely(cpy_r_r58 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    return cpy_r_r58;
CPyL49: ;
    cpy_r_r59 = CPyImport_GetModuleCache(&CPyModule_builtins);
    cpy_r_r60 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'memoryview' */
    cpy_r_r61 = CPyObject_GetAttr(cpy_r_r59, cpy_r_r60);
    if (unlikely(cpy_r_r61 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r62 = PyObject_IsInstance(cpy_r_val, cpy_r_r61);
    CPy_DECREF(cpy_r_r61);
    cpy_r_r63 = cpy_r_r62 >= 0;
    if (unlikely(!cpy_r_r63)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r64 = cpy_r_r62;
    if (!cpy_r_r64) goto CPyL55;
    cpy_r_r65 = (PyObject *)&PyBytes_Type;
    PyObject *cpy_r_r66[1] = {cpy_r_val};
    cpy_r_r67 = (PyObject **)&cpy_r_r66;
    cpy_r_r68 = PyObject_Vectorcall(cpy_r_r65, cpy_r_r67, 1, 0);
    if (unlikely(cpy_r_r68 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    if (likely(PyBytes_Check(cpy_r_r68)))
        cpy_r_r69 = cpy_r_r68;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/_utils.py", "to_bytes", 34, CPyStatic__utils___globals, "bytes", cpy_r_r68);
        goto CPyL63;
    }
    return cpy_r_r69;
CPyL55: ;
    cpy_r_r70 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '' */
    cpy_r_r71 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'Cannot convert ' */
    cpy_r_r72 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '{!r:{}}' */
    cpy_r_r73 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '' */
    cpy_r_r74 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'format' */
    PyObject *cpy_r_r75[3] = {cpy_r_r72, cpy_r_val, cpy_r_r73};
    cpy_r_r76 = (PyObject **)&cpy_r_r75;
    cpy_r_r77 = PyObject_VectorcallMethod(cpy_r_r74, cpy_r_r76, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r77 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r78 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ' of type ' */
    cpy_r_r79 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '{:{}}' */
    cpy_r_r80 = CPy_TYPE(cpy_r_val);
    cpy_r_r81 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '' */
    cpy_r_r82 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'format' */
    PyObject *cpy_r_r83[3] = {cpy_r_r79, cpy_r_r80, cpy_r_r81};
    cpy_r_r84 = (PyObject **)&cpy_r_r83;
    cpy_r_r85 = PyObject_VectorcallMethod(cpy_r_r82, cpy_r_r84, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r85 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL69;
    }
    CPy_DECREF(cpy_r_r80);
    cpy_r_r86 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ' to bytes' */
    cpy_r_r87 = PyList_New(5);
    if (unlikely(cpy_r_r87 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL70;
    }
    cpy_r_r88 = (CPyPtr)((CPyPtr)cpy_r_r87 + offsetof(PyListObject, ob_item));
    cpy_r_r89 = *(CPyPtr *)cpy_r_r88;
    CPy_INCREF(cpy_r_r71);
    *(PyObject * *)cpy_r_r89 = cpy_r_r71;
    cpy_r_r90 = cpy_r_r89 + 8;
    *(PyObject * *)cpy_r_r90 = cpy_r_r77;
    CPy_INCREF(cpy_r_r78);
    cpy_r_r91 = cpy_r_r89 + 16;
    *(PyObject * *)cpy_r_r91 = cpy_r_r78;
    cpy_r_r92 = cpy_r_r89 + 24;
    *(PyObject * *)cpy_r_r92 = cpy_r_r85;
    CPy_INCREF(cpy_r_r86);
    cpy_r_r93 = cpy_r_r89 + 32;
    *(PyObject * *)cpy_r_r93 = cpy_r_r86;
    cpy_r_r94 = PyUnicode_Join(cpy_r_r70, cpy_r_r87);
    CPy_DECREF_NO_IMM(cpy_r_r87);
    if (unlikely(cpy_r_r94 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    cpy_r_r95 = CPyImport_GetModuleCache(&CPyModule_builtins);
    cpy_r_r96 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'TypeError' */
    cpy_r_r97 = CPyObject_GetAttr(cpy_r_r95, cpy_r_r96);
    if (unlikely(cpy_r_r97 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL71;
    }
    PyObject *cpy_r_r98[1] = {cpy_r_r94};
    cpy_r_r99 = (PyObject **)&cpy_r_r98;
    cpy_r_r100 = PyObject_Vectorcall(cpy_r_r97, cpy_r_r99, 1, 0);
    CPy_DECREF(cpy_r_r97);
    if (unlikely(cpy_r_r100 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL71;
    }
    CPy_DECREF(cpy_r_r94);
    CPy_Raise(cpy_r_r100);
    CPy_DECREF(cpy_r_r100);
    if (unlikely(!0)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL63;
    }
    CPy_Unreachable();
CPyL63: ;
    cpy_r_r101 = NULL;
    return cpy_r_r101;
CPyL64: ;
    CPy_DecRef(cpy_r_r6);
    goto CPyL63;
CPyL65: ;
    CPy_DecRef(cpy_r_r30);
    goto CPyL63;
CPyL66: ;
    CPyTagged_DecRef(cpy_r_r37);
    goto CPyL63;
CPyL67: ;
    CPyTagged_DECREF(cpy_r_r41);
    goto CPyL41;
CPyL68: ;
    CPyTagged_DecRef(cpy_r_r37);
    CPyTagged_DecRef(cpy_r_r48);
    goto CPyL63;
CPyL69: ;
    CPy_DecRef(cpy_r_r77);
    CPy_DecRef(cpy_r_r80);
    goto CPyL63;
CPyL70: ;
    CPy_DecRef(cpy_r_r77);
    CPy_DecRef(cpy_r_r85);
    goto CPyL63;
CPyL71: ;
    CPy_DecRef(cpy_r_r94);
    goto CPyL63;
}
                
                PyObject *CPyPy__utils___to_bytes(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {"val", 0};
                    static CPyArg_Parser parser = {"O:to_bytes", kwlist, 0};
                    PyObject *obj_val;
                    if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_val)) {
                        return NULL;
                    }
                    PyObject *arg_val;
                    if (PyBytes_Check(obj_val))
                        arg_val = obj_val;
                    else {
                        arg_val = NULL;
                    }
                    if (arg_val != NULL) goto __LL1;
                    if (PyUnicode_Check(obj_val))
                        arg_val = obj_val;
                    else {
                        arg_val = NULL;
                    }
                    if (arg_val != NULL) goto __LL1;
                    if (PyByteArray_Check(obj_val))
                        arg_val = obj_val;
                    else {
                        arg_val = NULL;
                    }
                    if (arg_val != NULL) goto __LL1;
                    if (PyBool_Check(obj_val))
                        arg_val = obj_val;
                    else {
                        arg_val = NULL;
                    }
                    if (arg_val != NULL) goto __LL1;
                    if (PyLong_Check(obj_val))
                        arg_val = obj_val;
                    else {
                        arg_val = NULL;
                    }
                    if (arg_val != NULL) goto __LL1;
                    arg_val = obj_val;
                    if (arg_val != NULL) goto __LL1;
                    CPy_TypeError("union[bytes, str, bytearray, bool, int, object]", obj_val); 
                    goto fail;
__LL1: ;
                    PyObject *retval = CPyDef__utils___to_bytes(arg_val);
                    return retval;
fail: ;
                    CPy_AddTraceback("faster_hexbytes/_utils.py", "to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
                    return NULL;
                }
                
PyObject *CPyDef__utils___hexstr_to_bytes(PyObject *cpy_r_hexstr) {
    PyObject *cpy_r_r0;
    int32_t cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    int32_t cpy_r_r4;
    char cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_non_prefixed_hex;
    char cpy_r_r8;
    PyObject *cpy_r_r9;
    int64_t cpy_r_r10;
    char cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_padded_hex;
    PyObject *cpy_r_r17;
    tuple_T3OOO cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    char cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject **cpy_r_r30;
    PyObject *cpy_r_r31;
    char cpy_r_r32;
    PyObject *cpy_r_r33;
    char cpy_r_r34;
    PyObject **cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    PyObject *cpy_r_r39;
    cpy_r_r0 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '0x' */
    cpy_r_r1 = CPyStr_Startswith(cpy_r_hexstr, cpy_r_r0);
    cpy_r_r2 = cpy_r_r1;
    if (cpy_r_r2) goto CPyL2;
    cpy_r_r3 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '0X' */
    cpy_r_r4 = CPyStr_Startswith(cpy_r_hexstr, cpy_r_r3);
    cpy_r_r5 = cpy_r_r4;
    if (!cpy_r_r5) goto CPyL5;
CPyL2: ;
    cpy_r_r6 = CPyStr_GetSlice(cpy_r_hexstr, 4, 9223372036854775806LL);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL32;
    }
    if (likely(PyUnicode_Check(cpy_r_r6)))
        cpy_r_r7 = cpy_r_r6;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", 41, CPyStatic__utils___globals, "str", cpy_r_r6);
        goto CPyL32;
    }
    cpy_r_non_prefixed_hex = cpy_r_r7;
    goto CPyL6;
CPyL5: ;
    CPy_INCREF(cpy_r_hexstr);
    cpy_r_non_prefixed_hex = cpy_r_hexstr;
CPyL6: ;
    cpy_r_r8 = CPyStr_IsTrue(cpy_r_non_prefixed_hex);
    if (cpy_r_r8) {
        goto CPyL8;
    } else
        goto CPyL33;
CPyL7: ;
    cpy_r_r9 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* b'' */
    CPy_INCREF(cpy_r_r9);
    return cpy_r_r9;
CPyL8: ;
    cpy_r_r10 = CPyStr_Size_size_t(cpy_r_non_prefixed_hex);
    cpy_r_r11 = cpy_r_r10 >= 0;
    if (unlikely(!cpy_r_r11)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL34;
    }
    cpy_r_r12 = cpy_r_r10 << 1;
    cpy_r_r13 = CPyTagged_And(cpy_r_r12, 2);
    cpy_r_r14 = cpy_r_r13 != 0;
    CPyTagged_DECREF(cpy_r_r13);
    if (!cpy_r_r14) goto CPyL12;
    cpy_r_r15 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '0' */
    cpy_r_r16 = PyUnicode_Concat(cpy_r_r15, cpy_r_non_prefixed_hex);
    CPy_DECREF(cpy_r_non_prefixed_hex);
    if (unlikely(cpy_r_r16 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL32;
    }
    cpy_r_padded_hex = cpy_r_r16;
    goto CPyL13;
CPyL12: ;
    cpy_r_padded_hex = cpy_r_non_prefixed_hex;
CPyL13: ;
    cpy_r_r17 = PyUnicode_AsASCIIString(cpy_r_padded_hex);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL15;
    } else
        goto CPyL35;
CPyL14: ;
    goto CPyL26;
CPyL15: ;
    cpy_r_r18 = CPy_CatchError();
    cpy_r_r19 = CPyImport_GetModuleCache(&CPyModule_builtins);
    cpy_r_r20 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'UnicodeDecodeError' */
    cpy_r_r21 = CPyObject_GetAttr(cpy_r_r19, cpy_r_r20);
    if (unlikely(cpy_r_r21 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL36;
    }
    cpy_r_r22 = CPy_ExceptionMatches(cpy_r_r21);
    CPy_DecRef(cpy_r_r21);
    if (!cpy_r_r22) goto CPyL37;
    cpy_r_r23 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'hex string ' */
    cpy_r_r24 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ' may only contain [0-9a-fA-F] characters' */
    cpy_r_r25 = CPyStr_Build(3, cpy_r_r23, cpy_r_padded_hex, cpy_r_r24);
    CPy_DecRef(cpy_r_padded_hex);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL24;
    }
    cpy_r_r26 = CPyImport_GetModuleCache(&CPyModule_builtins);
    cpy_r_r27 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'ValueError' */
    cpy_r_r28 = CPyObject_GetAttr(cpy_r_r26, cpy_r_r27);
    if (unlikely(cpy_r_r28 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL38;
    }
    PyObject *cpy_r_r29[1] = {cpy_r_r25};
    cpy_r_r30 = (PyObject **)&cpy_r_r29;
    cpy_r_r31 = PyObject_Vectorcall(cpy_r_r28, cpy_r_r30, 1, 0);
    CPy_DecRef(cpy_r_r28);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL38;
    }
    CPy_DecRef(cpy_r_r25);
    CPy_Raise(cpy_r_r31);
    CPy_DecRef(cpy_r_r31);
    if (unlikely(!0)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL24;
    } else
        goto CPyL39;
CPyL21: ;
    CPy_Unreachable();
CPyL22: ;
    CPy_Reraise();
    if (!0) {
        goto CPyL24;
    } else
        goto CPyL40;
CPyL23: ;
    CPy_Unreachable();
CPyL24: ;
    CPy_RestoreExcInfo(cpy_r_r18);
    CPy_DecRef(cpy_r_r18.f0);
    CPy_DecRef(cpy_r_r18.f1);
    CPy_DecRef(cpy_r_r18.f2);
    cpy_r_r32 = CPy_KeepPropagating();
    if (!cpy_r_r32) goto CPyL32;
    CPy_Unreachable();
CPyL26: ;
    cpy_r_r33 = CPyStatic__utils___unhexlify;
    if (unlikely(cpy_r_r33 == NULL)) {
        goto CPyL41;
    } else
        goto CPyL29;
CPyL27: ;
    PyErr_SetString(PyExc_NameError, "value for final name \"unhexlify\" was not set");
    cpy_r_r34 = 0;
    if (unlikely(!cpy_r_r34)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL32;
    }
    CPy_Unreachable();
CPyL29: ;
    PyObject *cpy_r_r35[1] = {cpy_r_r17};
    cpy_r_r36 = (PyObject **)&cpy_r_r35;
    cpy_r_r37 = PyObject_Vectorcall(cpy_r_r33, cpy_r_r36, 1, 0);
    if (unlikely(cpy_r_r37 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL42;
    }
    CPy_DECREF(cpy_r_r17);
    if (likely(PyBytes_Check(cpy_r_r37)))
        cpy_r_r38 = cpy_r_r37;
    else {
        CPy_TypeErrorTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", 61, CPyStatic__utils___globals, "bytes", cpy_r_r37);
        goto CPyL32;
    }
    return cpy_r_r38;
CPyL32: ;
    cpy_r_r39 = NULL;
    return cpy_r_r39;
CPyL33: ;
    CPy_DECREF(cpy_r_non_prefixed_hex);
    goto CPyL7;
CPyL34: ;
    CPy_DecRef(cpy_r_non_prefixed_hex);
    goto CPyL32;
CPyL35: ;
    CPy_DECREF(cpy_r_padded_hex);
    goto CPyL14;
CPyL36: ;
    CPy_DecRef(cpy_r_padded_hex);
    goto CPyL24;
CPyL37: ;
    CPy_DecRef(cpy_r_padded_hex);
    goto CPyL22;
CPyL38: ;
    CPy_DecRef(cpy_r_r25);
    goto CPyL24;
CPyL39: ;
    CPy_DecRef(cpy_r_r18.f0);
    CPy_DecRef(cpy_r_r18.f1);
    CPy_DecRef(cpy_r_r18.f2);
    goto CPyL21;
CPyL40: ;
    CPy_DecRef(cpy_r_r18.f0);
    CPy_DecRef(cpy_r_r18.f1);
    CPy_DecRef(cpy_r_r18.f2);
    goto CPyL23;
CPyL41: ;
    CPy_DecRef(cpy_r_r17);
    goto CPyL27;
CPyL42: ;
    CPy_DecRef(cpy_r_r17);
    goto CPyL32;
}
                
                PyObject *CPyPy__utils___hexstr_to_bytes(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {"hexstr", 0};
                    static CPyArg_Parser parser = {"O:hexstr_to_bytes", kwlist, 0};
                    PyObject *obj_hexstr;
                    if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_hexstr)) {
                        return NULL;
                    }
                    PyObject *arg_hexstr;
                    if (likely(PyUnicode_Check(obj_hexstr)))
                        arg_hexstr = obj_hexstr;
                    else {
                        CPy_TypeError("str", obj_hexstr); 
                        goto fail;
                    }
                    PyObject *retval = CPyDef__utils___hexstr_to_bytes(arg_hexstr);
                    return retval;
fail: ;
                    CPy_AddTraceback("faster_hexbytes/_utils.py", "hexstr_to_bytes", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
                    return NULL;
                }
                
char CPyDef__utils_____top_level__(void) {
    void *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    char cpy_r_r4;
    PyObject *cpy_r_r5;
    void *cpy_r_r6;
    void *cpy_r_r8;
    void *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    char cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    void *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    int32_t cpy_r_r26;
    char cpy_r_r27;
    char cpy_r_r28;
    cpy_r_r0 = (void *)&CPyModule_builtins;
    cpy_r_r1 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'builtins' */
    cpy_r_r2 = CPyImport_GetModuleCacheForImport(cpy_r_r0, cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL9;
    }
    cpy_r_r3 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r4 = cpy_r_r2 != cpy_r_r3;
    if (cpy_r_r4) goto CPyL4;
    cpy_r_r5 = PyImport_Import(cpy_r_r1);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL9;
    }
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r0, cpy_r_r5);
    CPy_DECREF(cpy_r_r5);
CPyL4: ;
    cpy_r_r6 = (void *)&CPyModule_binascii;
    void *cpy_r_r7[1] = {cpy_r_r6};
    cpy_r_r8 = (void *)&cpy_r_r7;
    int64_t cpy_r_r9[1] = {1};
    cpy_r_r10 = (void *)&cpy_r_r9;
    cpy_r_r11 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* (('binascii', 'binascii', 'binascii'),) */
    cpy_r_r12 = CPyStatic__utils___globals;
    cpy_r_r13 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes/_utils.py' */
    cpy_r_r14 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '<module>' */
    cpy_r_r15 = CPyImport_ImportMany(cpy_r_r11, cpy_r_r8, cpy_r_r12, cpy_r_r13, cpy_r_r14, cpy_r_r10);
    if (!cpy_r_r15) goto CPyL9;
    cpy_r_r16 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('Final', 'Union') */
    cpy_r_r17 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'typing' */
    cpy_r_r18 = CPyStatic__utils___globals;
    cpy_r_r19 = CPyImport_ImportFromMany(cpy_r_r17, cpy_r_r16, cpy_r_r16, cpy_r_r18);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL9;
    }
    cpy_r_r20 = (void *)&CPyModule_typing;
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r20, cpy_r_r19);
    CPy_DECREF(cpy_r_r19);
    cpy_r_r21 = CPyImport_GetModuleCache(&CPyModule_binascii);
    cpy_r_r22 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'unhexlify' */
    cpy_r_r23 = CPyObject_GetAttr(cpy_r_r21, cpy_r_r22);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL9;
    }
    CPyStatic__utils___unhexlify = cpy_r_r23;
    CPy_INCREF(CPyStatic__utils___unhexlify);
    cpy_r_r24 = CPyStatic__utils___globals;
    cpy_r_r25 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'unhexlify' */
    cpy_r_r26 = CPyDict_SetItem(cpy_r_r24, cpy_r_r25, cpy_r_r23);
    CPy_DECREF(cpy_r_r23);
    cpy_r_r27 = cpy_r_r26 >= 0;
    if (unlikely(!cpy_r_r27)) {
        CPy_AddTraceback("faster_hexbytes/_utils.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic__utils___globals);
        goto CPyL9;
    }
    return 1;
CPyL9: ;
    cpy_r_r28 = 2;
    return cpy_r_r28;
}
                static PyMethodDef mainmodule_methods[] = {
                    {NULL, NULL, 0, NULL}
                };
                
                static int CPyExec_faster_hexbytes___main__impl(PyObject *module)
                {
                    PyObject* modname = NULL;
                    modname = PyObject_GetAttrString((PyObject *)CPyModule_faster_hexbytes___main__internal, "__name__");
                    CPyStatic_main___globals = PyModule_GetDict(CPyModule_faster_hexbytes___main__internal);
                    if (unlikely(CPyStatic_main___globals == NULL))
                        goto fail;
                    char result = CPyDef_main_____top_level__();
                    if (result == 2)
                        goto fail;
                    Py_DECREF(modname);
                    return 0;
                    fail:
                    Py_CLEAR(CPyModule_faster_hexbytes___main__internal);
                    Py_CLEAR(modname);
                    return -1;
                }
                int CPyExec_faster_hexbytes___main(PyObject *module)
                {
                    return CPyImport_Exec(module, CPyExec_faster_hexbytes___main__impl, &CPyImportState_faster_hexbytes___main, &CPyModule_faster_hexbytes___main);
                }
                static struct PyModuleDef mainmodule = {
                    PyModuleDef_HEAD_INIT,
                    "faster_hexbytes.main",
                    NULL, /* docstring */
                    0,       /* size of per-interpreter state of the module */
                    mainmodule_methods,
                    NULL,
                };
                
                PyObject *CPyInitOnly_faster_hexbytes___main(void)
                {
                    if (CPyModule_faster_hexbytes___main__internal) {
                        Py_INCREF(CPyModule_faster_hexbytes___main__internal);
                        return CPyModule_faster_hexbytes___main__internal;
                    }
                    CPyModule_faster_hexbytes___main__internal = PyModule_Create(&mainmodule);
                    return CPyModule_faster_hexbytes___main__internal;
                }
                
                PyObject *CPyInit_faster_hexbytes___main(void)
                {
                    PyObject* modname = NULL;
                    PyObject *initializing_spec = NULL;
                    if (CPyModule_faster_hexbytes___main__internal) {
                        Py_INCREF(CPyModule_faster_hexbytes___main__internal);
                        return CPyModule_faster_hexbytes___main__internal;
                    }
                    CPyModule_faster_hexbytes___main__internal = PyModule_Create(&mainmodule);
                    if (unlikely(CPyModule_faster_hexbytes___main__internal == NULL))
                        goto fail;
                    modname = PyUnicode_FromString("faster_hexbytes.main");
                    if (modname == NULL) CPyError_OutOfMemory();
                    int rv = 0;
                    PyObject *mod_dict = PyImport_GetModuleDict();
                    PyObject *shared_lib = NULL;
                    rv = PyDict_GetItemStringRef(mod_dict, "faster_hexbytes__mypyc", &shared_lib);
                    if (rv < 0) goto fail;
                    PyObject *shared_lib_file = PyObject_GetAttrString(shared_lib, "__file__");
                    if (shared_lib_file == NULL) goto fail;
                    PyObject *ext_suffix = PyUnicode_FromString(".cpython-315-x86_64-linux-gnu.so");
                    if (ext_suffix == NULL) CPyError_OutOfMemory();
                    Py_ssize_t is_pkg = 0;
                    rv = CPyImport_SetDunderAttrs(CPyModule_faster_hexbytes___main__internal, modname, shared_lib_file, ext_suffix, is_pkg);
                    Py_DECREF(ext_suffix);
                    Py_DECREF(shared_lib_file);
                    if (rv < 0) goto fail;
                    initializing_spec = CPyImport_BeginInitializing(CPyModule_faster_hexbytes___main__internal);
                    if (initializing_spec == NULL)
                        goto fail;
                    if (PyObject_SetItem(PyImport_GetModuleDict(), modname, CPyModule_faster_hexbytes___main__internal) < 0)
                        goto fail;
                    Py_CLEAR(modname);
                    if (CPyExec_faster_hexbytes___main(CPyModule_faster_hexbytes___main__internal) != 0)
                        goto fail;
                    rv = CPyImport_EndInitializing(initializing_spec);
                    initializing_spec = NULL;
                    if (rv < 0)
                        goto fail;
                    return CPyModule_faster_hexbytes___main__internal;
                    fail:
                    {
                            PyObject *exc_type, *exc_val, *exc_tb;
                            PyErr_Fetch(&exc_type, &exc_val, &exc_tb);
                            if (modname == NULL) {
                                    modname = PyUnicode_FromString("faster_hexbytes.main");
                                    if (modname == NULL) CPyError_OutOfMemory();
                                }
                                PyObject_DelItem(PyImport_GetModuleDict(), modname);
                                PyErr_Clear();
                                Py_DECREF(modname);
                                if (initializing_spec != NULL) {
                                        CPyImport_EndInitializing(initializing_spec);
                                        PyErr_Clear();
                                    }
                                    Py_CLEAR(CPyModule_faster_hexbytes___main__internal);
                                    PyErr_Restore(exc_type, exc_val, exc_tb);
                            }
                            return NULL;
                        }
                        
char CPyDef_main_____top_level__(void) {
    void *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    char cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    void *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    void *cpy_r_r15;
    void *cpy_r_r16;
    void *cpy_r_r17;
    void *cpy_r_r18;
    char cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    void *cpy_r_r24;
    void *cpy_r_r25;
    PyObject **cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    tuple_T6OOOOOO cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_r53;
    int32_t cpy_r_r54;
    char cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    PyObject *cpy_r_r58;
    PyObject *cpy_r_r59;
    CPyPtr cpy_r_r60;
    CPyPtr cpy_r_r61;
    CPyPtr cpy_r_r62;
    CPyPtr cpy_r_r63;
    PyObject *cpy_r_r64;
    PyObject *cpy_r_r65;
    int32_t cpy_r_r66;
    char cpy_r_r67;
    char cpy_r_r68;
    cpy_r_r0 = (void *)&CPyModule_builtins;
    cpy_r_r1 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'builtins' */
    cpy_r_r2 = CPyImport_GetModuleCacheForImport(cpy_r_r0, cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r3 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r4 = cpy_r_r2 != cpy_r_r3;
    if (cpy_r_r4) goto CPyL4;
    cpy_r_r5 = PyImport_Import(cpy_r_r1);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r0, cpy_r_r5);
    CPy_DECREF(cpy_r_r5);
CPyL4: ;
    cpy_r_r6 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('Union',) */
    cpy_r_r7 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'typing' */
    cpy_r_r8 = CPyStatic_main___globals;
    cpy_r_r9 = CPyImport_ImportFromMany(cpy_r_r7, cpy_r_r6, cpy_r_r6, cpy_r_r8);
    if (unlikely(cpy_r_r9 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r10 = (void *)&CPyModule_typing;
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r10, cpy_r_r9);
    CPy_DECREF(cpy_r_r9);
    cpy_r_r11 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('HexBytes',) */
    cpy_r_r12 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes._hexbytes' */
    cpy_r_r13 = CPyStatic_main___globals;
    cpy_r_r14 = CPyImport_ImportFromMany(cpy_r_r12, cpy_r_r11, cpy_r_r11, cpy_r_r13);
    if (unlikely(cpy_r_r14 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r15 = (void *)&CPyModule_faster_hexbytes____hexbytes;
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r15, cpy_r_r14);
    CPy_DECREF(cpy_r_r14);
    cpy_r_r16 = (void *)&CPyModule_faster_hexbytes____utils;
    cpy_r_r17 = (void *)&CPyImportState_faster_hexbytes____utils;
    cpy_r_r18 = CPyModuleLockAPI_faster_hexbytes;
    cpy_r_r19 = CPyImport_IsInitialized(cpy_r_r17);
    if (!cpy_r_r19) goto CPyL9;
    cpy_r_r20 = PyImport_GetModuleDict();
    cpy_r_r21 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes._utils' */
    cpy_r_r22 = CPyDict_GetItem(cpy_r_r20, cpy_r_r21);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r23 = cpy_r_r22;
    goto CPyL13;
CPyL9: ;
    cpy_r_r24 = CPyInitOnly_faster_hexbytes____utils;
    cpy_r_r25 = CPyExec_faster_hexbytes____utils;
    cpy_r_r26 = (PyObject **)&CPyModule_faster_hexbytes____utils__internal;
    cpy_r_r27 = PyImport_GetModuleDict();
    cpy_r_r28 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes__mypyc' */
    cpy_r_r29 = CPyDict_GetItem(cpy_r_r27, cpy_r_r28);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r30 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '__file__' */
    cpy_r_r31 = CPyObject_GetAttr(cpy_r_r29, cpy_r_r30);
    CPy_DECREF(cpy_r_r29);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r32 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '.cpython-315-x86_64-linux-gnu.so' */
    cpy_r_r33 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes._utils' */
    cpy_r_r34 = CPyImport_ImportNative(cpy_r_r33, cpy_r_r24, cpy_r_r25, cpy_r_r26, cpy_r_r16, cpy_r_r17, cpy_r_r18, cpy_r_r31, cpy_r_r32, 0);
    CPy_DECREF(cpy_r_r31);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r23 = cpy_r_r34;
CPyL13: ;
    cpy_r_r35 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('to_bytes',) */
    cpy_r_r36 = CPyStatic_main___globals;
    cpy_r_r37 = CPyImport_GetNativeAttrs(cpy_r_r23, cpy_r_r35, cpy_r_r35, cpy_r_r36);
    CPy_DECREF(cpy_r_r23);
    if (unlikely(cpy_r_r37 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    } else
        goto CPyL22;
CPyL14: ;
    cpy_r_r38 = CPyStatic_main___globals;
    cpy_r_r39 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'Union' */
    cpy_r_r40 = CPyDict_GetItem(cpy_r_r38, cpy_r_r39);
    if (unlikely(cpy_r_r40 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r41 = (PyObject *)&PyBytes_Type;
    cpy_r_r42 = (PyObject *)&PyUnicode_Type;
    cpy_r_r43 = (PyObject *)&PyBool_Type;
    cpy_r_r44 = (PyObject *)&PyByteArray_Type;
    cpy_r_r45 = (PyObject *)&PyLong_Type;
    cpy_r_r46 = CPyImport_GetModuleCache(&CPyModule_builtins);
    cpy_r_r47 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'memoryview' */
    cpy_r_r48 = CPyObject_GetAttr(cpy_r_r46, cpy_r_r47);
    if (unlikely(cpy_r_r48 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL23;
    }
    CPy_INCREF(cpy_r_r41);
    CPy_INCREF(cpy_r_r42);
    CPy_INCREF(cpy_r_r43);
    CPy_INCREF(cpy_r_r44);
    CPy_INCREF(cpy_r_r45);
    cpy_r_r49.f0 = cpy_r_r41;
    cpy_r_r49.f1 = cpy_r_r42;
    cpy_r_r49.f2 = cpy_r_r43;
    cpy_r_r49.f3 = cpy_r_r44;
    cpy_r_r49.f4 = cpy_r_r45;
    cpy_r_r49.f5 = cpy_r_r48;
    cpy_r_r50 = PyTuple_New(6);
    if (unlikely(cpy_r_r50 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp2 = cpy_r_r49.f0;
    PyTuple_SET_ITEM(cpy_r_r50, 0, __tmp2);
    PyObject *__tmp3 = cpy_r_r49.f1;
    PyTuple_SET_ITEM(cpy_r_r50, 1, __tmp3);
    PyObject *__tmp4 = cpy_r_r49.f2;
    PyTuple_SET_ITEM(cpy_r_r50, 2, __tmp4);
    PyObject *__tmp5 = cpy_r_r49.f3;
    PyTuple_SET_ITEM(cpy_r_r50, 3, __tmp5);
    PyObject *__tmp6 = cpy_r_r49.f4;
    PyTuple_SET_ITEM(cpy_r_r50, 4, __tmp6);
    PyObject *__tmp7 = cpy_r_r49.f5;
    PyTuple_SET_ITEM(cpy_r_r50, 5, __tmp7);
    cpy_r_r51 = PyObject_GetItem(cpy_r_r40, cpy_r_r50);
    CPy_DECREF(cpy_r_r40);
    CPy_DECREF(cpy_r_r50);
    if (unlikely(cpy_r_r51 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r52 = CPyStatic_main___globals;
    cpy_r_r53 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'BytesLike' */
    cpy_r_r54 = CPyDict_SetItem(cpy_r_r52, cpy_r_r53, cpy_r_r51);
    CPy_DECREF(cpy_r_r51);
    cpy_r_r55 = cpy_r_r54 >= 0;
    if (unlikely(!cpy_r_r55)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r56 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'BytesLike' */
    cpy_r_r57 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'HexBytes' */
    cpy_r_r58 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'to_bytes' */
    cpy_r_r59 = PyList_New(3);
    if (unlikely(cpy_r_r59 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    cpy_r_r60 = (CPyPtr)((CPyPtr)cpy_r_r59 + offsetof(PyListObject, ob_item));
    cpy_r_r61 = *(CPyPtr *)cpy_r_r60;
    CPy_INCREF(cpy_r_r56);
    *(PyObject * *)cpy_r_r61 = cpy_r_r56;
    CPy_INCREF(cpy_r_r57);
    cpy_r_r62 = cpy_r_r61 + 8;
    *(PyObject * *)cpy_r_r62 = cpy_r_r57;
    CPy_INCREF(cpy_r_r58);
    cpy_r_r63 = cpy_r_r61 + 16;
    *(PyObject * *)cpy_r_r63 = cpy_r_r58;
    cpy_r_r64 = CPyStatic_main___globals;
    cpy_r_r65 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '__all__' */
    cpy_r_r66 = CPyDict_SetItem(cpy_r_r64, cpy_r_r65, cpy_r_r59);
    CPy_DECREF_NO_IMM(cpy_r_r59);
    cpy_r_r67 = cpy_r_r66 >= 0;
    if (unlikely(!cpy_r_r67)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL21;
    }
    return 1;
CPyL21: ;
    cpy_r_r68 = 2;
    return cpy_r_r68;
CPyL22: ;
    CPy_DECREF(cpy_r_r37);
    goto CPyL14;
CPyL23: ;
    CPy_DecRef(cpy_r_r40);
    goto CPyL21;
}
                        
                        int CPyGlobalsInit(void)
                        {
                            static int is_initialized = 0;
                            if (is_initialized) return 0;
                            
                            CPy_Init();
                            CPyModule_faster_hexbytes = (CPyModuleCache)Py_None;
                            CPyModule_builtins = (CPyModuleCache)Py_None;
                            CPyModule_importlib___metadata = (CPyModuleCache)Py_None;
                            CPyModule_faster_hexbytes___main = (CPyModuleCache)Py_None;
                            CPyModule_faster_hexbytes____utils = (CPyModuleCache)Py_None;
                            CPyModule_builtins = (CPyModuleCache)Py_None;
                            CPyModule_binascii = (CPyModuleCache)Py_None;
                            CPyModule_typing = (CPyModuleCache)Py_None;
                            CPyModule_faster_hexbytes___main = (CPyModuleCache)Py_None;
                            CPyModule_builtins = (CPyModuleCache)Py_None;
                            CPyModule_typing = (CPyModuleCache)Py_None;
                            CPyModule_faster_hexbytes____hexbytes = (CPyModuleCache)Py_None;
                            CPyModule_faster_hexbytes____utils = (CPyModuleCache)Py_None;
                            if (CPyStatics_Initialize(CPyStatics, CPyLit_Str, CPyLit_Bytes, CPyLit_Int, CPyLit_Float, CPyLit_Complex, CPyLit_Tuple, CPyLit_FrozenSet) < 0) {
                                return -1;
                            }
                            is_initialized = 1;
                            return 0;
                        }
                        
                        CPyModuleLockAPI *CPyModuleLockAPI_faster_hexbytes = NULL;
                        PyObject *CPyStatics[DIFFCHECK_PLACEHOLDER];
                        const char * const CPyLit_Str[] = {
    "\005\bbuiltins\aversion\t__version\022importlib.metadata\024faster_hexbytes.main",
    "\003\026faster_hexbytes__mypyc\b__file__ .cpython-315-x86_64-linux-gnu.so",
    "\004\bHexBytes\a__all__\bhexbytes\v__version__",
    "\005 Cannot convert negative integer \t to bytes\nValueError\nmemoryview\000",
    "\t\017Cannot convert \a{!r:{}}\006format\t of type \005{:{}}\tTypeError\0020x\0020X\0010",
    "\002\022UnicodeDecodeError\vhex string ",
    "\002( may only contain [0-9a-fA-F] characters\bbinascii",
    "\006\031faster_hexbytes/_utils.py\b<module>\005Final\005Union\006typing\tunhexlify",
    "\004\031faster_hexbytes._hexbytes\026faster_hexbytes._utils\bto_bytes\tBytesLike",
    "",
};
                        const char * const CPyLit_Bytes[] = {
    "\003\001\001\001\000\000",
    "",
};
                        const char * const CPyLit_Int[] = {
    "",
};
                        const double CPyLit_Float[] = {0};
                        const double CPyLit_Complex[] = {0};
                        const int CPyLit_Tuple[] = {8, 1, 4, 1, 5, 1, 11, 3, 32, 32, 32, 1, 49, 2, 35, 36, 1, 36, 1, 41};
                        const int CPyLit_FrozenSet[] = {0};
                        CPyModule *CPyModule_faster_hexbytes__internal = NULL;
                        CPyImportState CPyImportState_faster_hexbytes = {0};
                        CPyModuleCache CPyModule_faster_hexbytes;
                        PyObject *CPyStatic_faster_hexbytes___globals;
                        CPyModuleCache CPyModule_builtins;
                        CPyModuleCache CPyModule_importlib___metadata;
                        CPyModule *CPyModule_faster_hexbytes___main__internal = NULL;
                        CPyImportState CPyImportState_faster_hexbytes___main = {0};
                        CPyModuleCache CPyModule_faster_hexbytes___main;
                        int CPyExec_faster_hexbytes(PyObject *module);
                        PyObject *CPyInit_faster_hexbytes(void);
                        PyObject *CPyInitOnly_faster_hexbytes(void);
                        CPyModule *CPyModule_faster_hexbytes____utils__internal = NULL;
                        CPyImportState CPyImportState_faster_hexbytes____utils = {0};
                        CPyModuleCache CPyModule_faster_hexbytes____utils;
                        PyObject *CPyStatic__utils___globals;
                        CPyModuleCache CPyModule_binascii;
                        CPyModuleCache CPyModule_typing;
                        int CPyExec_faster_hexbytes____utils(PyObject *module);
                        PyObject *CPyInit_faster_hexbytes____utils(void);
                        PyObject *CPyInitOnly_faster_hexbytes____utils(void);
                        PyObject *CPyStatic_main___globals;
                        CPyModuleCache CPyModule_faster_hexbytes____hexbytes;
                        int CPyExec_faster_hexbytes___main(PyObject *module);
                        PyObject *CPyInit_faster_hexbytes___main(void);
                        PyObject *CPyInitOnly_faster_hexbytes___main(void);
                        char CPyDef_faster_hexbytes_____top_level__(void);
                        PyObject *CPyStatic__utils___unhexlify = NULL;
                        PyObject *CPyDef__utils___to_bytes(PyObject *cpy_r_val);
                        PyObject *CPyPy__utils___to_bytes(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                        PyObject *CPyDef__utils___hexstr_to_bytes(PyObject *cpy_r_hexstr);
                        PyObject *CPyPy__utils___hexstr_to_bytes(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                        char CPyDef__utils_____top_level__(void);
                        char CPyDef_main_____top_level__(void);
                        
                        static int exec_faster_hexbytes__mypyc(PyObject *module)
                        {
                            int res;
                            PyObject *capsule;
                            PyObject *tmp;
                            
                            if (CPyModuleLockAPI_faster_hexbytes == NULL) {
                                CPyModuleLockAPI_faster_hexbytes = CPyModuleLockAPI_Alloc();
                                if (CPyModuleLockAPI_faster_hexbytes == NULL) goto fail;
                            }
                            if (intern_strings() < 0) goto fail;
                            if (CPyGlobalsInit() < 0) goto fail;
                            
                            extern PyObject *CPyInit_faster_hexbytes(void);
                            capsule = PyCapsule_New((void *)CPyInit_faster_hexbytes, "faster_hexbytes__mypyc.init_faster_hexbytes", NULL);
                            if (!capsule) {
                                goto fail;
                            }
                            res = PyObject_SetAttrString(module, "init_faster_hexbytes", capsule);
                            Py_DECREF(capsule);
                            if (res < 0) {
                                goto fail;
                            }
                            
                            extern PyObject *CPyInit_faster_hexbytes____utils(void);
                            capsule = PyCapsule_New((void *)CPyInit_faster_hexbytes____utils, "faster_hexbytes__mypyc.init_faster_hexbytes____utils", NULL);
                            if (!capsule) {
                                goto fail;
                            }
                            res = PyObject_SetAttrString(module, "init_faster_hexbytes____utils", capsule);
                            Py_DECREF(capsule);
                            if (res < 0) {
                                goto fail;
                            }
                            
                            extern PyObject *CPyInit_faster_hexbytes___main(void);
                            capsule = PyCapsule_New((void *)CPyInit_faster_hexbytes___main, "faster_hexbytes__mypyc.init_faster_hexbytes___main", NULL);
                            if (!capsule) {
                                goto fail;
                            }
                            res = PyObject_SetAttrString(module, "init_faster_hexbytes___main", capsule);
                            Py_DECREF(capsule);
                            if (res < 0) {
                                goto fail;
                            }
                            
                            return 0;
                            fail:
                            return -1;
                        }
                        static PyModuleDef module_def_faster_hexbytes__mypyc = {
                            PyModuleDef_HEAD_INIT,
                            .m_name = "faster_hexbytes__mypyc",
                            .m_doc = NULL,
                            .m_size = -1,
                            .m_methods = NULL,
                        };
                        PyMODINIT_FUNC PyInit_faster_hexbytes__mypyc(void) {
                            static PyObject *module = NULL;
                            if (module) {
                                Py_INCREF(module);
                                return module;
                            }
                            module = PyModule_Create(&module_def_faster_hexbytes__mypyc);
                            if (!module) {
                                return NULL;
                            }
                            if (exec_faster_hexbytes__mypyc(module) < 0) {
                                Py_DECREF(module);
                                module = NULL;
                                return NULL;
                            }
                            return module;
                        }
