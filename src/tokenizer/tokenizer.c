#include "tokenizer.h"
#include "../types.h"
#include <ctype.h>
#include <string.h>

usize span_size(Span *span) { return span->end - span->begin; }

char *token_type_str(enum TokenType tt) {
    switch (tt) {
    case token_keyword_fn:
        return "keyword_fn";
    case token_sbracket_left:
        return "sbracket_left";
    case token_sbracket_right:
        return "sbracket_right";
    case token_rbracket_left:
        return "rbracket_left";
    case token_rbracket_right:
        return "rbracket_right";
    case token_operator_and:
        return "operator_and";
    case token_operator_add:
        return "operator_add";
    case token_operator_multiply:
        return "operator_multiply";
    case token_operator_substract:
        return "operator_substract";
    case token_operator_assign:
        return "operator_assign";
    case token_operator_member:
        return "operator_member";
    case token_number:
        return "token_number";
    case token_word:
        return "token_word";
    case token_semicolon:
        return "token_semicolon";
    case token_eof:
        return "token_eof";
    case token_unknown:
        return "token_unknown";
    default:
        return "token_bad";
    }
}

Tokenizer tokenizer_init(u8_array *array) {
    return (Tokenizer){.current = 0, .data = *array};
}

bool tokenizer_from_str(Tokenizer *tokenizer, Token *result,
                        enum TokenType type, u8 *type_str) {

    usize type_str_len = strlen(type_str);
    usize token_size = span_size(&result->span);

    if (type_str_len != token_size) {
        return false;
    }
    bool is_equivalent = (strncmp(&tokenizer->data.data[result->span.begin],
                                  type_str, token_size) == 0);
    if (is_equivalent) {
        result->type = type;
    }
    return is_equivalent;
}

bool tokenizer_is_number(Tokenizer *tokenizer, Token *result) {
    usize start = tokenizer->current;
    while (tokenizer->current < tokenizer->data.length) {
        u8 current_char = tokenizer->data.data[tokenizer->current];
        if (!(current_char >= '0' && current_char <= '9')) {
            break;
        }
        tokenizer->current++;
    }
    if (start == tokenizer->current) {
        return false;
    }
}

bool tokenizer_is_word(Tokenizer *tokenizer, Token *result) {
    usize start = tokenizer->current;
    u8 current_char = tokenizer->data.data[tokenizer->current];

    while (tokenizer->current < tokenizer->data.length) {
        current_char = tokenizer->data.data[tokenizer->current];
        if (!(current_char == '_' || isalnum(current_char))) {
            break;
            ;
        }
        tokenizer->current++;
    }
    if (start == tokenizer->current) {
        return false;
    }
    result->type = token_word;
    result->span.begin = start;
    result->span.end = tokenizer->current;
    return true;
}

bool tokenizer_is_word_or_number(Tokenizer *t, Token *result) {
    bool is_word = false; // if false it's a number
    usize start = t->current;
    while (1) {
        char c = t->data.data[t->current];
        if (isalnum(c) || c == '_') {
            t->current++;
        } else {
            break;
        }
    }

    if (t->current == start) {
        // We didn't advance it's not a word
        return false;
    }

    result->span.begin = start;
    result->span.end = t->current;
    usize i = start;
    for (; i < t->current; i++) {
        char c = t->data.data[i];
        if (!isdigit(c)) {
            break;
            ;
        }
    }
    if (i == t->current) {
        // if true this only contain numeric characters
        result->type = token_number;
    } else {
        result->type = token_word;
    }
    return true;
}

Token tokenizer_next(Tokenizer *tokenizer) {

    // Skip whiteline characters
    while (tokenizer->current < tokenizer->data.length &&
           isspace(tokenizer->data.data[tokenizer->current])) {
        tokenizer->current++;
    }

    Token result = {
        .type = token_unknown,
        .span = {.begin = tokenizer->current, .end = tokenizer->current}};

    if (tokenizer->data.data[tokenizer->current] == '\0' ||
        tokenizer->current >= tokenizer->data.length) {
        result.type = token_eof;
        return result;
    }

    if (tokenizer_from_str(tokenizer, &result, token_keyword_fn, "fn")) {
        return result;
    }

    if (tokenizer_is_word_or_number(tokenizer, &result)) {
        return result;
    }

    u8 current_char = tokenizer->data.data[tokenizer->current];
    switch (current_char) {
    case '*':
        result.type = token_operator_multiply;
        break;
    case '+':
        result.type = token_operator_add;
        break;
    case '{':
        result.type = token_cbracket_left;
        break;
    case '}':
        result.type = token_cbracket_right;
        break;
    case '-':
        result.type = token_operator_substract;
        break;
    case '=':
        result.type = token_operator_assign;
        break;
    case ';':
        result.type = token_semicolon;
        break;
    default:
        result.type = token_unknown;
        break;
    }
    tokenizer->current++;
    result.span.end = tokenizer->current;
    return result;
}

bool tokenizer_check(Tokenizer *tokenizer, Token *result, enum TokenType type) {
    if (type == tokenizer_peek(tokenizer).type) {
        if (result) {
            *result = tokenizer_next(tokenizer);
        }
        return true;
    }
    return false;
}

Token tokenizer_peek(Tokenizer *tokenizer) {
    // This reset the position of the previous token
    usize current_position = tokenizer->current;
    Token result = tokenizer_next(tokenizer);
    tokenizer->current = current_position;
    return result;
}

bool tokenizer_match_impl(Tokenizer *tokenizer, Token *result,
                          int tokens_array[]) {

    while (*tokens_array != token_type_max) {
        if (tokenizer_peek(tokenizer).type == *tokens_array) {
            *result = tokenizer_next(tokenizer);
            return true;
        }
        tokens_array++;
    }
    return false;
}
