#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
    EOF
} TokenType;

typedef struct {
    TokenType type;
    const char *start; // start of token
    size_t length;
} Token;

typedef struct {
    const char *src;   // full JSON string
    size_t pos;        // current position
    size_t length;     // total length
} Tokenizer;

static char peek(Tokenizer *tokenizer) {
    if (tokenizer->pos >= tokenizer->length) return '\0';
    return tokenizer->src[tokenizer->pos];
}

static char advance(Tokenizer *tokenizer) {
    if (tokenizer->pos >= tokenizer->length) return '\0';
    return tokenizer->src[tokenizer->pos++];
}

static char skipWhitespace(Tokenizer *tokenizer) {
    while (isspace(peek(tokenizer))) advance(tokenizer);
    return peek(tokenizer);
}

static Token nextToken(Tokenizer *t) {
    skipWhitespace(t);
    
    
}
