#ifndef JSON_PARSER_H
#define JSON_PARSER_H
#include <python3.14/Python.h>
#include <python3.14/modsupport.h>
#include "tokenizer.h"

PyObject *parseToken(const TokenArray *tokens, size_t *pos);
PyObject *parsePythonList(const TokenArray *tokens, size_t *pos);
PyObject *parseJson(const TokenArray *tokens);
PyObject *parsePythonDict(const TokenArray *tokens, size_t *pos);

#endif
