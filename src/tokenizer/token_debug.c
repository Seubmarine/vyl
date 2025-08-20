#include "tokenizer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

usize token_get_line_number(Tokenizer *tokenizer, Token *token) {
    usize char_pos = token->span.begin;

    usize line_number = 0;
    for (usize i = 0; i < char_pos; i++) {
        if (tokenizer->data.data[i] == '\n') {
            line_number++;
        }
    }
    return line_number;
}

char *token_get_str_static(Tokenizer *tokenizer, Token *token) {
    static char str_tmp[128] = {};
    usize span_len = token->span.end - token->span.begin;
    assert(span_len < (sizeof(str_tmp) - 1));
    memcpy(&str_tmp, &tokenizer->data.data[token->span.begin], span_len);
    str_tmp[span_len] = '\0';
    return str_tmp;
}

TokenDebugInfo token_debug_info(Tokenizer *tokenizer, Token *token) {
    TokenDebugInfo debug;
    debug.str = token_get_str_static(tokenizer, token);
    debug.line_number = token_get_line_number(tokenizer, token);
    debug.file_name = tokenizer->file_name;
    if (debug.line_number == 0) {
        debug.character_position = token->span.begin;
    } else {
        usize i = token->span.begin;
        while (tokenizer->data.data[i] != '\n') {
            i--;
        }
        debug.character_position = token->span.begin - i;
    }
    debug.character_position += 1;
    debug.line_number += 1;
    return debug;
}

char *token_debug_info_str(TokenDebugInfo *token_debug) {
    static char buffer[256];

    sprintf(buffer, "%s:%lu:%lu:", token_debug->file_name,
            token_debug->line_number, token_debug->character_position);
    return buffer;
}

char *token_info_str(Tokenizer *tokenizer, Token *token) {
    TokenDebugInfo info = token_debug_info(tokenizer, token);
    return token_debug_info_str(&info);
}