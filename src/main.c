#include <python3.14/Python.h>
#include <python3.14/pytypedefs.h>

PyMODINIT_FUNC PyInit_myjson(void) {
    static PyModuleDef moduledef = {
        PyModuleDef_HEAD_INIT,
        "myjson",
        NULL,
        -1,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    };

    PyObject* module = PyModule_Create(&moduledef);
    if (!module) {
        return NULL;
    }

    PyModule_AddObject(module, "parse", PyCFunction_New(&parse, NULL));
    PyModule_AddObject(module, "dump", PyCFunction_New(&dump, NULL));

    return module;
}


static PyObject* parse(PyObject* self, PyObject* args) {
    const char* json_str;
    if (!PyArg_ParseTuple(args, "s", &json_str)) {
        return NULL;
    }

    PyObject* result = PyDict_New();
    if (!result) {
        return NULL;
    }

    // Parse JSON string and populate result dictionary
    // ...

    return result;
}

static PyObject* dump(PyObject* self, PyObject* args) {
    PyObject* obj;
    const char* indent = NULL;
    if (!PyArg_ParseTuple(args, "O|s", &obj, &indent)) {
        return NULL;
    }

    // Convert Python object to JSON string
    // ...

    return PyUnicode_FromString(json_str);
}
