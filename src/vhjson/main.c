#include <python3.14/Python.h>
#include <python3.14/listobject.h>
#include <python3.14/methodobject.h>
#include <python3.14/pyerrors.h>
#include <python3.14/pytypedefs.h>
#include <stdbool.h>
#include <stdlib.h>
#include "parser.h"
#include "tokenizer.h"


static PyObject* parse(PyObject* self, PyObject* args);
static PyObject* dump(PyObject* self, PyObject* args);

static PyMethodDef vhjsonMethod[] = {
    {"parse", parse, METH_VARARGS, "parse json string"},
    {"dump", dump, METH_VARARGS, "Dump Python object to JSON"},
    {NULL, NULL, 0, NULL}
};

PyMODINIT_FUNC PyInit_vhjson(void) {
    static struct PyModuleDef moduledef = {
        PyModuleDef_HEAD_INIT,
        "vhjson",
        NULL,
        -1,
        vhjsonMethod,
        NULL,
        NULL,
        NULL,
        NULL
    };

    PyObject* module = PyModule_Create(&moduledef);
    if (!module) {
        return NULL;
    }

    return module;
}


static PyObject* parse(PyObject* self, PyObject* args) {
    const char* json_str;
    if (!PyArg_ParseTuple(args, "s", &json_str)) {
        return NULL;
    }
    int err = false;
    TokenArray tokens = tokenize(json_str, &err);
    if (err == true) {
        free(tokens.tokens);
        PyErr_SetString(PyExc_SyntaxError, "parser return an error");
        return NULL;
    }
    PyObject *result = parseJson(&tokens);
    free(tokens.tokens);
    return result;
}

static PyObject* dump(PyObject* self, PyObject* args) {
    PyObject* obj;
    char *json_str = "{}";
    const char* indent = NULL;
    if (!PyArg_ParseTuple(args, "O|s", &obj, &indent)) {
        return NULL;
    }

    // todo: add dump code in this

    return PyUnicode_FromString(json_str);
}
