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
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    tuple_T6OOOOOO cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    int32_t cpy_r_r37;
    char cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    CPyPtr cpy_r_r43;
    CPyPtr cpy_r_r44;
    CPyPtr cpy_r_r45;
    CPyPtr cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    int32_t cpy_r_r49;
    char cpy_r_r50;
    char cpy_r_r51;
    cpy_r_r0 = (void *)&CPyModule_builtins;
    cpy_r_r1 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'builtins' */
    cpy_r_r2 = CPyImport_GetModuleCacheForImport(cpy_r_r0, cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
    }
    cpy_r_r3 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r4 = cpy_r_r2 != cpy_r_r3;
    if (cpy_r_r4) goto CPyL4;
    cpy_r_r5 = PyImport_Import(cpy_r_r1);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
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
        goto CPyL14;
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
        goto CPyL14;
    }
    cpy_r_r15 = (void *)&CPyModule_faster_hexbytes____hexbytes;
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r15, cpy_r_r14);
    CPy_DECREF(cpy_r_r14);
    cpy_r_r16 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* ('to_bytes',) */
    cpy_r_r17 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'faster_hexbytes._utils' */
    cpy_r_r18 = CPyStatic_main___globals;
    cpy_r_r19 = CPyImport_ImportFromMany(cpy_r_r17, cpy_r_r16, cpy_r_r16, cpy_r_r18);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
    }
    cpy_r_r20 = (void *)&CPyModule_faster_hexbytes____utils;
    CPyImport_ReplaceModuleCacheForImport(cpy_r_r20, cpy_r_r19);
    CPy_DECREF(cpy_r_r19);
    cpy_r_r21 = CPyStatic_main___globals;
    cpy_r_r22 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'Union' */
    cpy_r_r23 = CPyDict_GetItem(cpy_r_r21, cpy_r_r22);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
    }
    cpy_r_r24 = (PyObject *)&PyBytes_Type;
    cpy_r_r25 = (PyObject *)&PyUnicode_Type;
    cpy_r_r26 = (PyObject *)&PyBool_Type;
    cpy_r_r27 = (PyObject *)&PyByteArray_Type;
    cpy_r_r28 = (PyObject *)&PyLong_Type;
    cpy_r_r29 = CPyImport_GetModuleCache(&CPyModule_builtins);
    cpy_r_r30 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'memoryview' */
    cpy_r_r31 = CPyObject_GetAttr(cpy_r_r29, cpy_r_r30);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL15;
    }
    CPy_INCREF(cpy_r_r24);
    CPy_INCREF(cpy_r_r25);
    CPy_INCREF(cpy_r_r26);
    CPy_INCREF(cpy_r_r27);
    CPy_INCREF(cpy_r_r28);
    cpy_r_r32.f0 = cpy_r_r24;
    cpy_r_r32.f1 = cpy_r_r25;
    cpy_r_r32.f2 = cpy_r_r26;
    cpy_r_r32.f3 = cpy_r_r27;
    cpy_r_r32.f4 = cpy_r_r28;
    cpy_r_r32.f5 = cpy_r_r31;
    cpy_r_r33 = PyTuple_New(6);
    if (unlikely(cpy_r_r33 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp1 = cpy_r_r32.f0;
    PyTuple_SET_ITEM(cpy_r_r33, 0, __tmp1);
    PyObject *__tmp2 = cpy_r_r32.f1;
    PyTuple_SET_ITEM(cpy_r_r33, 1, __tmp2);
    PyObject *__tmp3 = cpy_r_r32.f2;
    PyTuple_SET_ITEM(cpy_r_r33, 2, __tmp3);
    PyObject *__tmp4 = cpy_r_r32.f3;
    PyTuple_SET_ITEM(cpy_r_r33, 3, __tmp4);
    PyObject *__tmp5 = cpy_r_r32.f4;
    PyTuple_SET_ITEM(cpy_r_r33, 4, __tmp5);
    PyObject *__tmp6 = cpy_r_r32.f5;
    PyTuple_SET_ITEM(cpy_r_r33, 5, __tmp6);
    cpy_r_r34 = PyObject_GetItem(cpy_r_r23, cpy_r_r33);
    CPy_DECREF(cpy_r_r23);
    CPy_DECREF(cpy_r_r33);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
    }
    cpy_r_r35 = CPyStatic_main___globals;
    cpy_r_r36 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'BytesLike' */
    cpy_r_r37 = CPyDict_SetItem(cpy_r_r35, cpy_r_r36, cpy_r_r34);
    CPy_DECREF(cpy_r_r34);
    cpy_r_r38 = cpy_r_r37 >= 0;
    if (unlikely(!cpy_r_r38)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
    }
    cpy_r_r39 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'BytesLike' */
    cpy_r_r40 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'HexBytes' */
    cpy_r_r41 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* 'to_bytes' */
    cpy_r_r42 = PyList_New(3);
    if (unlikely(cpy_r_r42 == NULL)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
    }
    cpy_r_r43 = (CPyPtr)((CPyPtr)cpy_r_r42 + offsetof(PyListObject, ob_item));
    cpy_r_r44 = *(CPyPtr *)cpy_r_r43;
    CPy_INCREF(cpy_r_r39);
    *(PyObject * *)cpy_r_r44 = cpy_r_r39;
    CPy_INCREF(cpy_r_r40);
    cpy_r_r45 = cpy_r_r44 + 8;
    *(PyObject * *)cpy_r_r45 = cpy_r_r40;
    CPy_INCREF(cpy_r_r41);
    cpy_r_r46 = cpy_r_r44 + 16;
    *(PyObject * *)cpy_r_r46 = cpy_r_r41;
    cpy_r_r47 = CPyStatic_main___globals;
    cpy_r_r48 = CPyStatics[DIFFCHECK_PLACEHOLDER]; /* '__all__' */
    cpy_r_r49 = CPyDict_SetItem(cpy_r_r47, cpy_r_r48, cpy_r_r42);
    CPy_DECREF_NO_IMM(cpy_r_r42);
    cpy_r_r50 = cpy_r_r49 >= 0;
    if (unlikely(!cpy_r_r50)) {
        CPy_AddTraceback("faster_hexbytes/main.py", "<module>", DIFFCHECK_PLACEHOLDER, CPyStatic_main___globals);
        goto CPyL14;
    }
    return 1;
CPyL14: ;
    cpy_r_r51 = 2;
    return cpy_r_r51;
CPyL15: ;
    CPy_DecRef(cpy_r_r23);
    goto CPyL14;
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
    "\006\bHexBytes\a__all__\bhexbytes\v__version__\005Union\006typing",
    "\004\031faster_hexbytes._hexbytes\bto_bytes\026faster_hexbytes._utils\nmemoryview",
    "\001\tBytesLike",
    "",
};
                const char * const CPyLit_Bytes[] = {
    "",
};
                const char * const CPyLit_Int[] = {
    "",
};
                const double CPyLit_Float[] = {0};
                const double CPyLit_Complex[] = {0};
                const int CPyLit_Tuple[] = {5, 1, 4, 1, 5, 1, 11, 1, 15, 1, 18};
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
                PyObject *CPyStatic_main___globals;
                CPyModuleCache CPyModule_typing;
                CPyModuleCache CPyModule_faster_hexbytes____hexbytes;
                CPyModuleCache CPyModule_faster_hexbytes____utils;
                int CPyExec_faster_hexbytes___main(PyObject *module);
                PyObject *CPyInit_faster_hexbytes___main(void);
                PyObject *CPyInitOnly_faster_hexbytes___main(void);
                char CPyDef_faster_hexbytes_____top_level__(void);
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
