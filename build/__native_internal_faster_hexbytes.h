#ifndef MYPYC_LIBRT_INTERNAL_faster_hexbytes_H
#define MYPYC_LIBRT_INTERNAL_faster_hexbytes_H
#include <Python.h>
#include <CPy.h>
#include "__native_faster_hexbytes.h"

int CPyGlobalsInit(void);

extern CPyModuleLockAPI *CPyModuleLockAPI_faster_hexbytes;
extern PyObject *CPyStatics[26];
extern const char * const CPyLit_Str[];
extern const char * const CPyLit_Bytes[];
extern const char * const CPyLit_Int[];
extern const double CPyLit_Float[];
extern const double CPyLit_Complex[];
extern const int CPyLit_Tuple[];
extern const int CPyLit_FrozenSet[];
extern CPyModule *CPyModule_faster_hexbytes__internal;
extern CPyImportState CPyImportState_faster_hexbytes;
extern CPyModuleCache CPyModule_faster_hexbytes;
extern PyObject *CPyStatic_faster_hexbytes___globals;
extern CPyModuleCache CPyModule_builtins;
extern CPyModuleCache CPyModule_importlib___metadata;
extern CPyModule *CPyModule_faster_hexbytes___main__internal;
extern CPyImportState CPyImportState_faster_hexbytes___main;
extern CPyModuleCache CPyModule_faster_hexbytes___main;
extern int CPyExec_faster_hexbytes(PyObject *module);
extern PyObject *CPyInit_faster_hexbytes(void);
extern PyObject *CPyInitOnly_faster_hexbytes(void);
extern PyObject *CPyStatic_main___globals;
extern CPyModuleCache CPyModule_typing;
extern CPyModuleCache CPyModule_faster_hexbytes____hexbytes;
extern CPyModuleCache CPyModule_faster_hexbytes____utils;
extern int CPyExec_faster_hexbytes___main(PyObject *module);
extern PyObject *CPyInit_faster_hexbytes___main(void);
extern PyObject *CPyInitOnly_faster_hexbytes___main(void);
extern char CPyDef_faster_hexbytes_____top_level__(void);
extern char CPyDef_main_____top_level__(void);
#endif
