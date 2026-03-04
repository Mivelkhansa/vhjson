#include "tokenizer.h"
#include <python3.14/Python.h>
#include <python3.14/dictobject.h>
#include <python3.14/listobject.h>
#include <python3.14/modsupport.h>
#include <python3.14/object.h>
#include <python3.14/pyerrors.h>
#include <python3.14/pytypedefs.h>
#include <python3.14/refcount.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/types.h>
#include <time.h>
#include "parser.h"

PyObject *parseToken(const TokenArray *tokens, size_t *pos) {
    if (*pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    Token *token = &tokens->tokens[*pos];
    PyObject *value = NULL;
    size_t len = 0;

    switch (token->type) {

        case STRING: {
            char *decodedJsonString = decodeJsonString(token, &len);
            if (!decodedJsonString) return NULL;
            value = PyUnicode_FromStringAndSize(decodedJsonString, len);
            (*pos)++;
            free(decodedJsonString);
            if (!value) {
                return NULL;
            }
            break;
        }
        case NUMBER: {
            char *num = strndup(token->start, token->length);
            if (!num) {
                return NULL;
            }
            PyObject *str = PyUnicode_FromStringAndSize(num, token->length);
            if (!str) {
                return NULL;
            }
            free(num);
            value = PyFloat_FromString(str);
            (*pos)++;
            break;
        }

        case LBRACKET:
            value = parsePythonList(tokens, pos);
            break;
        case LBRACE:
            value = parsePythonDict(tokens, pos);
            break;

        case TRUE:
            Py_INCREF(Py_True);
            value = Py_True;
            (*pos)++;
            break;

        case FALSE:
            Py_INCREF(Py_False);
            value = Py_False;
            (*pos)++;
            break;

        case TNULL:
            Py_INCREF(Py_None);
            value = Py_None;
            (*pos)++;
            break;

        default:
            PyErr_SetString(PyExc_SyntaxError, "Unexpected token");
            return NULL;
    }

    return value;
}

PyObject *parsePythonList(const TokenArray *tokens, size_t *pos) {
    if (*pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    if (*pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    Token *token = &tokens->tokens[*pos];
    if (token->type != LBRACKET) {
        PyErr_SetString(PyExc_SyntaxError, "Expected '['");
        return NULL;
    }
    (*pos)++;
    PyObject *list = PyList_New(0);
    if(!list){
        return NULL;
    }
    if (*pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    if(tokens->tokens[*pos].type == RBRACKET) {
        (*pos)++;
        return list;
    }

    while (true) {
        PyObject *item = parseToken( tokens, pos);
        if (!item) {
            Py_DECREF(list);
            return NULL;
        }
        if (PyList_Append(list, item) < 0) {
            Py_DECREF(item);
            Py_DECREF(list);
            return NULL;
        }
        PyList_Append(list, item);
        Py_DECREF(item);
        if (*pos >= tokens->count) {
            PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
            return NULL;
        }
        token = &tokens->tokens[*pos];
        if (token->type == ERR) {
            PyErr_SetString(PyExc_SyntaxError, "ERR");
            Py_DECREF(list);
            return NULL;
        }
        if (token->type == COMMA) {
            (*pos)++;
        } else if (token->type == RBRACKET) {
            (*pos)++;
            return list;
        } else {
            PyErr_SetString(PyExc_SyntaxError, "Expected ',' or ']'");
            Py_DECREF(list);
            return NULL;
        }
    }
}

PyObject *parsePythonDict(const TokenArray *tokens, size_t *pos) {
    if (*pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    Token firstToken = tokens->tokens[*pos];
    if(firstToken.type != LBRACE) {
        PyErr_SetString(PyExc_SyntaxError, "expected {");
        return NULL;
    }
    (*pos)++;
    if (*pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    if (tokens->tokens[*pos].type == RBRACE) {
        (*pos)++;
        return PyDict_New();
    }
    if (*pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    if (tokens->tokens[*pos].type != STRING) {
        PyErr_SetString(PyExc_SyntaxError, "expected a key");
        return NULL;
    }
    PyObject *dictionary = PyDict_New();
    if (!dictionary) {
        return NULL;
    }
    size_t len = 0;
    while (true) {
        if (*pos >= tokens->count) {
            PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
            return NULL;
        }
        Token keyToken = tokens->tokens[*pos];
        if (keyToken.type != STRING) {
            PyErr_SetString(PyExc_SyntaxError, "expected a key");
            Py_DECREF(dictionary);
            return NULL;
        }
        char *jsonKeyString = decodeJsonString(&keyToken, &len);
        if (!jsonKeyString) {
            Py_DecRef(dictionary);
        }
        if (!jsonKeyString) return NULL;
        PyObject *key = PyUnicode_FromStringAndSize(jsonKeyString, len);
        free(jsonKeyString);
        if (!key) {
            Py_DECREF(dictionary);
            return NULL;
        }
        (*pos)++;
        if (*pos >= tokens->count) {
            PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
            return NULL;
        }
        Token colonToken = tokens->tokens[*pos];
        if (colonToken.type != COLON) {
            PyErr_SetString(PyExc_SyntaxError, "expected a colon");
            Py_DECREF(dictionary);
            Py_DECREF(key);
            return NULL;
        }
        (*pos)++;
        PyObject *value = parseToken(tokens, pos);
        if (!value) {
            PyErr_SetString(PyExc_SyntaxError, "expected a value");
            Py_DECREF(dictionary);
            Py_DECREF(key);
            return NULL;
        }
        if (PyDict_SetItem(dictionary, key, value) < 0) {
            Py_DECREF(key);
            Py_DECREF(value);
            Py_DECREF(dictionary);
            return NULL;
        }
        Py_DECREF(key);
        Py_DECREF(value);
        if (*pos >= tokens->count) {
            PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
            return NULL;
        }
        Token commaToken = tokens->tokens[*pos];
        if (commaToken.type == RBRACE) {
            (*pos)++;
            break;
        }
        if (commaToken.type != COMMA) {
            PyErr_SetString(PyExc_SyntaxError, "expected a comma");
            Py_DECREF(dictionary);
            return NULL;
        }
        (*pos)++;
    }
    return dictionary;
}

PyObject *parseJson(const TokenArray *tokens) {
    size_t pos = 0;
    if (pos >= tokens->count) {
        PyErr_SetString(PyExc_SyntaxError, "Unexpected end of input");
        return NULL;
    }
    Token firstToken = tokens->tokens[0];
    switch (firstToken.type) {
        case LBRACE:
            return parsePythonDict(tokens, &pos);
        case LBRACKET:
            return parsePythonList(tokens, &pos);
        default:
        PyErr_SetString(PyExc_SyntaxError, "invalid json root");
            return NULL;
    }
}
