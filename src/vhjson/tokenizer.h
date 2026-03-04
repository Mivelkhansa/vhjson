#ifndef TOKENIZER_H
#define TOKENIZER_H
#include <stddef.h>
#include <stdint.h>

typedef enum {
    LBRACE,
    RBRACE,
    LBRACKET,
    RBRACKET,
    COLON,
    COMMA,
    STRING,
    NUMBER,
    TRUE,
    FALSE,
    TNULL,
    ERR,
    TEOF
} TokenType;

typedef struct {
    TokenType type;
    const char *start;
    size_t length;
} Token;

typedef struct {
    const char *src;
    size_t pos;
    size_t length;
} Tokenizer;

typedef struct {
    Token *tokens;
    size_t count;
    size_t capacity;
} TokenArray;

static Token nextToken(Tokenizer *tokenizer);
static char peek(Tokenizer *tokenizer);
static char advance(Tokenizer *tokenizer);
static char skipWhitespace(Tokenizer *tokenizer);
TokenArray tokenize(const char *json, int *err);
int utf8_encode(uint32_t utf, char *out);
char *decodeJsonString(Token *tok, size_t *out_len);

#endif /* TOKENIZER_H */
