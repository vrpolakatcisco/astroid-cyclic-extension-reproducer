#define PY_SSIZE_T_CLEAN
#include <Python.h>

static PyModuleDef tinycycle_module = {
    PyModuleDef_HEAD_INIT,
    "tinycycle",
    "Tiny extension module exposing a cyclic runtime container.",
    -1,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

PyMODINIT_FUNC PyInit_tinycycle(void)
{
    PyObject *module = PyModule_Create(&tinycycle_module);
    if (module == NULL) {
        return NULL;
    }

    PyObject *cycle = PyDict_New();
    if (cycle == NULL) {
        Py_DECREF(module);
        return NULL;
    }

    if (PyDict_SetItemString(cycle, "self", cycle) < 0) {
        Py_DECREF(cycle);
        Py_DECREF(module);
        return NULL;
    }

    if (PyModule_AddObject(module, "cyclic", cycle) < 0) {
        Py_DECREF(cycle);
        Py_DECREF(module);
        return NULL;
    }

    return module;
}
