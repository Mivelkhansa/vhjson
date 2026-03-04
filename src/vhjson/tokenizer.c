
#include <c++/15/bits/chrono.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include "tokenizer.h"



char peek(Tokenizer *tokenizer) {
    if (tokenizer->pos >= tokenizer->length) return '\0';
    return tokenizer->src[tokenizer->pos];
}

char advance(Tokenizer *tokenizer) {
    if (tokenizer->pos >= tokenizer->length) return '\0';
    return tokenizer->src[tokenizer->pos++];
}

char skipWhitespace(Tokenizer *tokenizer) {
    while (isspace((unsigned char)peek(tokenizer))) advance(tokenizer);
    return peek(tokenizer);
}

Token nextToken(Tokenizer *t) {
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
        case '"' : {
            size_t tokenStartPos = t->pos;
            advance(t);
            while (true) {
                char c = peek(t);
                if (c == '\0') {
                    token.type = ERR;
                    token.start = t->src + tokenStartPos;
                    token.length = t->pos - tokenStartPos;
                    return token;
                }
                if (c == '"') {
                    advance(t);
                    break;
                }

                if (c == '\\') {
                    advance(t);
                    char escapeChar = peek(t);
                    switch (escapeChar) {
                        case '"':
                        case '\\':
                        case '/':
                        case 'b':
                        case 'f':
                        case 'n':
                        case 'r':
                        case 't':
                            advance(t);
                            break;
                        case 'u':
                            advance(t);
                            char hex[5];
                            for (int i = 0; i < 4; i++) {
                                char c = peek(t);
                                if (!isxdigit(c)) {
                                    token.type = ERR;
                                    token.start = t->src + tokenStartPos;
                                    token.length = t->pos - tokenStartPos;
                                    return token;
                                }
                                hex[i] = c;
                                advance(t);
                            }
                            hex[4] = '\0';
                            int value = (int)strtol(hex, NULL, 16);
                            if (value >= 0xD800 && value <= 0xDBFF) {
                                if (peek(t) != '\\') {
                                    token.type = ERR;
                                    token.start = t->src + tokenStartPos;
                                    token.length = t->pos - tokenStartPos;
                                    return token;
                                }
                                advance(t);
                                if (peek(t) != 'u') {
                                    token.type = ERR;
                                    token.start = t->src + tokenStartPos;
                                    token.length = t->pos - tokenStartPos;
                                    return token;
                                }
                                advance(t);
                                char lowhex[5];
                                for (int i = 0; i < 4; i++) {
                                    char c = peek(t);
                                    if (!isxdigit(c)) {
                                        token.type = ERR;
                                        token.start = t->src + tokenStartPos;
                                        token.length = t->pos - tokenStartPos;
                                        return token;
                                    }
                                    lowhex[i] = c;
                                    advance(t);
                                }
                                lowhex[4] = '\0';
                                int lowvalue = strtol(lowhex, NULL, 16);
                                if (lowvalue < 0xDC00 || lowvalue > 0xDFFF) {
                                    token.type = ERR;
                                    token.start = t->src + tokenStartPos;
                                    token.length = t->pos - tokenStartPos;
                                    return token;
                                }
                                token.type = STRING;
                                token.start = t->src + tokenStartPos;
                                token.length = t->pos - tokenStartPos;
                            } else if (value >= 0xDC00 && value <= 0xDFFF) {
                                token.type = ERR;
                                token.start = t->src + tokenStartPos;
                                token.length = t->pos - tokenStartPos;
                                return token;
                            } else {
                                token.type = STRING;
                                token.start = t->src + tokenStartPos;
                                token.length = t->pos - tokenStartPos;
                            }
                            break;
                        default:
                            token.type = ERR;
                            token.start = t->src + tokenStartPos;
                            token.length = t->pos - tokenStartPos;
                            return token;
                    }


                } else {
                    if ((unsigned char)c < 0x20){
                        token.type = ERR;
                        token.start = t->src + tokenStartPos;
                        token.length = t->pos - tokenStartPos;
                        return token;
                    };
                    advance(t);
                }
            }
            token.type = STRING;
            token.length = t->src + t->pos - token.start;
            break;
        }

        default: {
            size_t tokenStartPos = t->pos;
            if (t->pos + 4 <= t->length &&
                strncmp(t->src + t->pos, "true", 4) == 0) {
                token.type = TRUE;
                token.start = t->src + t->pos;
                token.length = 4;
                t->pos += 4;
                return token;
            }

            if (t->pos + 5 <= t->length &&
                strncmp(t->src + t->pos, "false", 5) == 0) {
                token.type = FALSE;
                token.start = t->src + t->pos;
                token.length = 5;
                t->pos += 5;
                return token;
            }

            if (t->pos + 4 <= t->length &&
                strncmp(t->src + t->pos, "null", 4) == 0) {
                token.type = TNULL;
                token.start = t->src + t->pos;
                token.length = 4;
                t->pos += 4;
                return token;
            }

            if  (isdigit((unsigned char)startChar) || startChar == '-') {
                bool hasDot = false;
                if (startChar == '-') {
                    advance(t);
                }
                if (!isdigit((unsigned char)peek(t))) {
                    token.type = ERR;
                    token.length = t->pos - tokenStartPos ;
                    token.start = t->src + tokenStartPos;
                    return token;
                }
                if (peek(t) == '0') {
                    advance(t);
                    if (isdigit((unsigned char)peek(t))){
                        token.type = ERR;
                        token.length = t->pos - tokenStartPos ;
                        token.start = t->src + tokenStartPos;
                        return token;
                    }
                } else if (isdigit((unsigned char)peek(t))) {
                    while (true) {
                        if (isdigit(peek(t))) {
                            advance(t);
                        } else {
                            break;
                        }
                    }
                } else {
                    token.type = ERR;
                    token.length = t->pos - tokenStartPos ;
                    token.start = t->src + tokenStartPos;
                    return token;
                }

                if (peek(t) == '.') {
                    hasDot = true;
                    advance(t);
                    if (!isdigit((unsigned char)peek(t))) {
                        token.type = ERR;
                        token.length = t->pos - tokenStartPos ;
                        token.start = t->src + tokenStartPos;
                        return token;
                    }
                    while (isdigit((unsigned char)peek(t))) {
                        advance(t);
                    }
                }

                if (peek(t) == 'e' || peek(t) == 'E') {
                    advance(t);
                    if (peek(t) == '+' || peek(t) == '-') {
                        advance(t);
                    }
                    if (!isdigit((unsigned char)peek(t))) {
                        token.type = ERR;
                        token.start = t->src + tokenStartPos;
                        token.length = t->pos - tokenStartPos;
                        return token;
                    }
                    while (isdigit((unsigned char)peek(t))) {
                        advance(t);
                    }
                }
                token.type = NUMBER;
                token.start = t->src + tokenStartPos;
                token.length = t->pos - tokenStartPos;

            } else {
                token.type = ERR;
                token.start = t->src + tokenStartPos;
                token.length = t->pos - tokenStartPos;
            }
        }
    }
    return token;
}

TokenArray tokenize(const char *json, int *err) {
    Tokenizer tokenizer = {.src = json, .pos = 0, .length=strnlen(json, SIZE_MAX)};
    TokenArray tokens = {NULL, 0, 0};
    if (err == NULL) {
        return tokens;
    }
    if (!json) {
        if (err) {
            *err = true;
        }
        return tokens;
    }


    while(true) {
        Token curToken = nextToken(&tokenizer);
        if (tokens.count == tokens.capacity) {
            tokens.capacity = tokens.capacity == 0 ? 8 : tokens.capacity * 2;
            Token *new_ptr = realloc(tokens.tokens, tokens.capacity * sizeof(Token));
            if (!new_ptr) {
                free(tokens.tokens);
                *err = true;
                return tokens;
            }
            tokens.tokens = new_ptr;
        }
        tokens.tokens[tokens.count++] = curToken;

        if (curToken.type == TEOF) {
            break;
        }

        if (curToken.type == ERR) {
            *err = true;
            return tokens;
        }


    }
    return tokens;
}

int utf8_encode(uint32_t utf, char *out) {
    if (utf >= 0xD800 && utf <= 0xDFFF) {
        // invalid standalone surrogate
        out[0] = 0xEF;
        out[1] = 0xBF;
        out[2] = 0xBD;
        return 3;
    }
    if (utf <= 0x7F) {
        // Plain ASCII
        out[0] = (char) utf;
        out[1] = 0;
        return 1;
    }
    else if (utf <= 0x07FF) {
        // 2-byte unicode
        out[0] = (char) (((utf >> 6) & 0x1F) | 0xC0);
        out[1] = (char) (((utf >> 0) & 0x3F) | 0x80);
        out[2] = 0;
        return 2;
    }
    else if (utf <= 0xFFFF) {
        // 3-byte unicode
        out[0] = (char) (((utf >> 12) & 0x0F) | 0xE0);
        out[1] = (char) (((utf >> 6) & 0x3F) | 0x80);
        out[2] = (char) (((utf >> 0) & 0x3F) | 0x80);
        out[3] = 0;
        return 3;
    }
    else if (utf <= 0x10FFFF) {
        // 4-byte unicode
        out[0] = (char) (((utf >> 18) & 0x07) | 0xF0);
        out[1] = (char) (((utf >> 12) & 0x3F) | 0x80);
        out[2] = (char) (((utf >> 6) & 0x3F) | 0x80);
        out[3] = (char) (((utf >> 0) & 0x3F) | 0x80);
        out[4] = 0;
        return 4;
    }
    else {
        // error - use replacement character
        out[0] = (char) 0xEF;
        out[1] = (char) 0xBF;
        out[2] = (char) 0xBD;
        out[3] = 0;
        return 3;
    }
}

char *decodeJsonString(Token *tok, size_t *out_len) {
    const char *p = tok->start + 1; // skip opening quote
    const char *end = tok->start + tok->length - 1; // skip closing quote
    size_t memcap = tok->length + 8;
    char *buf = malloc(memcap);
    size_t len = 0;
    while (p < end) {
        char curchar = *p++;
        if (curchar != '\\') {
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = curchar;
            continue;
        }
        char esc = *p++;
        switch (esc) {
            case '"':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '"';
            break;
            case '\\':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '\\';
            break;
            case 'b':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '\b';
            break;
            case 'n':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '\n';
            break;
            case 't':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '\t';
            case 'f':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '\f';
            break;
            case 'r':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '\r';
            case '/':
            if (len + 1 >= memcap) {
                while (len + 4 >= memcap) {
                    memcap *= 2;
                }
                char *tmp = realloc(buf, memcap);
                if (tmp == NULL) {
                    free(buf);
                    return NULL;
                }
                buf = tmp;
            }
            buf[len++] = '/';
            case 'u': {
                // parse unicode escape sequence
                if (p + 4 > end) {
                    free(buf);
                    return NULL;
                }
                char hex[5];
                memcpy(hex, p, 4);
                hex[4] = '\0';
                p += 4;
                uint32_t codepoint = strtol(hex, NULL, 16);
                if (codepoint >= 0xD800 && codepoint <= 0xDBFF) {
                    if (p + 6 > end || p[0] != '\\' || p[1] != 'u') {
                        free(buf);
                        return NULL;
                    }
                    p += 2;
                    memcpy(hex, p, 4);
                    hex[4] = '\0';
                    p += 4;
                    uint32_t lowvalue = strtol(hex, NULL, 16);
                    if (lowvalue < 0xDC00 || lowvalue > 0xDFFF) {
                        free(buf);
                        return NULL;
                    }
                    codepoint = 0x10000 + ((codepoint - 0xD800) << 10) + (lowvalue - 0xDC00);
                } else if (codepoint >= 0xDC00 && codepoint <= 0xDFFF) {
                    free(buf);
                    return NULL;
                }
                if (len + 4 >= memcap) {
                    while (len + 4 >= memcap) {
                        memcap *= 2;
                    }
                    char *tmp = realloc(buf, memcap);
                    if (tmp == NULL) {
                        free(buf);
                        return NULL;
                    }
                    buf = tmp;
                }
                len += utf8_encode(codepoint, buf + len);
                break;
            }
            default:
                // invalid escape sequence - use replacement character
                free(buf);
                return NULL;
                break;
        }
    }
    buf[len] = '\0';
    *out_len = len;
    return buf;
}
