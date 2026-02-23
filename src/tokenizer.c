#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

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
    TokenType type;    // type of token
    const char *start; // start of token
    size_t length;     // length of token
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

    char startChar = peek(t);
    Token token = {ERR, t->src + t->pos, 0};
    token.length = 1;

    if (startChar == '\0') {
        token.type = TEOF;
        return token;
    }

    switch (startChar) {
        case '{': case '}': case '[': case ']':
        case ':': case ',':
            token.type =startChar == '{' ? LBRACE :
                        startChar == '}' ? RBRACE :
                        startChar == '[' ? LBRACKET :
                        startChar == ']' ? RBRACKET :
                        startChar == ':' ? COLON : COMMA;
            token.length = 1;
            advance(t);
            break;
        case '"' :
        case '\'':
            token.type = STRING;
            advance(t);
            while(peek(t) != startChar && peek(t) != '\0') {
                advance(t);
            }
            if (peek(t) == startChar) {
                advance(t);
            }
            token.length = t->src + t->pos - token.start;
            break;
        default: {
            size_t tokenStartPos = t->pos;
            if(isdigit(startChar) || startChar == '-') {
                bool hasDot = false;
                bool hasExp = false;
                if (startChar == '-' ){
                    advance(t);
                }
                while (isdigit(peek(t))) {
                    advance(t);
                }

                if (peek(t) == '.') {
                    hasDot = true;
                    advance(t);
                    if (!isdigit(peek(t))) {
                        token.type = ERR;
                        token.start = t->src + tokenStartPos;
                        token.length = t->pos - tokenStartPos;
                        return token;
                    }
                    while (isdigit(peek(t))) {
                        advance(t);
                    }
                }

                if (peek(t) == 'e' || peek(t) == 'E') {
                    hasExp = true;
                    advance(t);
                    if (peek(t) == '+' || peek(t) == '-') advance(t);
                    if (!isdigit(peek(t))) {
                            token.type = ERR;
                            token.start = t->src + tokenStartPos;
                            token.length = t->pos - tokenStartPos;
                            return token;
                        };
                    }
                    while (isdigit(peek(t))) {
                        if (peek(t) == '.') {
                            token.type = ERR;
                            token.start = t->src + tokenStartPos;
                            token.length = t->pos - tokenStartPos;
                            return token;
                        }
                        advance(t);
                    }
                    token.type = NUMBER;
                    token.length = t->pos - tokenStartPos;
                    token.start = t->src + tokenStartPos;
            } else if (strncmp(t->src + t->pos, "true", 4) == 0) {
                token.type = TRUE;
                token.length = 4;
                t->pos += 4;
                token.start = t->src + tokenStartPos;

            } else if (strncmp(t->src + t->pos, "false", 5) == 0) {
                token.type = FALSE;
                token.length = 5;
                t->pos += 5;
                token.start = t->src + tokenStartPos;

            } else if (strncmp(t->src + t->pos, "null", 4) == 0) {
                token.type = TNULL;
                token.length = 4;
                t->pos += 4;
                token.start = t->src + tokenStartPos;

            } else {
                token.type = ERR;
                token.start = t->src + tokenStartPos;
                token.length = t->pos - tokenStartPos;
            }
        }
    }
    return token;
}
