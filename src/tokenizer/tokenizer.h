#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "../types.h"
#include <stdarg.h>

enum TokenType {
    token_keyword_fn, // fn

    token_cbracket_left,  // {
    token_cbracket_right, // }

    token_sbracket_left,  // [
    token_sbracket_right, // ]

    token_rbracket_left,  // (
    token_rbracket_right, // )

    token_operator_and,       // &
    token_operator_add,       // +
    token_operator_minus,     // -
    token_operator_multiply,  // *
    token_operator_division,  // /
    token_operator_substract, // -
    token_operator_assign,    // =
    token_operator_member,    // .

    token_semicolon, // ;
    token_colon,     // :
    token_number,    // 0123456789...
    token_word,      // any variable name
    token_eof,       // EOF
    token_unknown,   // unknown token
    token_type_max,  // max type for a valid token
};

char *token_type_str(enum TokenType tt);

typedef struct Tokenizer {
    u8_array data;
    usize current;
    char *file_name;
} Tokenizer;

typedef struct Span {
    usize begin;
    usize end;
} Span;

typedef struct Token {
    enum TokenType type;
    Span span;
} Token;

Tokenizer tokenizer_init(u8_array *array);

// Retrieve the next token and advance the tokenizer
Token tokenizer_next(Tokenizer *tokenizer);

// Retrieve the next token without advancing the tokenizer
Token tokenizer_peek(Tokenizer *tokenizer);

// Retrieve true if the type is equal to the next token, advance, and put the
// next token in result if the type is not the next token, return false and the
// tokenizer doesn't move
bool tokenizer_check(Tokenizer *tokenizer, Token *result, enum TokenType type);

// Same as tokenizer_check but ... is a list of enum TokenType
#define tokenizer_match(tokenizer, token_result, ...)                          \
    tokenizer_match_impl(tokenizer, token_result,                              \
                         (int[]){__VA_ARGS__, token_type_max})

bool tokenizer_match_impl(Tokenizer *tokenizer, Token *result,
                          int tokens_array[]);

typedef struct TokenDebugInfo {
    usize line_number;
    usize character_position;
    char *str;
    char *file_name;
} TokenDebugInfo;

TokenDebugInfo token_debug_info(Tokenizer *tokenizer, Token *token);
char *token_debug_info_str(TokenDebugInfo *token_debug);
char *token_info_str(Tokenizer *tokenizer, Token *token);
#endif