#include "ast/ast.h"
#include "tokenizer/tokenizer.h"
#include "types.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>

typedef struct Variable {
    char *name;
    u64 value;
} Variable;

typedef struct Program {
    AstNode *expressions[128];
    usize expr_count;

    Variable variables[128];
    usize variable_count;
} Program;

void parse_file(Tokenizer *tokenizer) {
    Program p = {};
    sizeof(Program);
    usize line_number = 1;
    while (1) {
        AstNode *current = parse_line(tokenizer);
        p.expressions[p.expr_count++] = current;
        if (!current)
            break;

        Interpreter i;
        u64 value = ast_interpret(&i, current);
        printf("line:%lu value: %lu\n", line_number++, value);
    }
}

int main(int argc, char **argv) {
    u8 file_str[8000] = {};

    FILE *file = fopen("example.vyl", "r");
    if (!file) {
        printf("file doesn't exist\n");
        return 1;
    }
    fread(file_str, sizeof(u8), 8000, file);

    u8_array file_str_array = {.data = file_str, .length = strlen(file_str)};
    Tokenizer tokenizer = tokenizer_init(&file_str_array);
    tokenizer.file_name = "example.vyl";
    while (true) {
        Token token = tokenizer_next(&tokenizer);
        printf("token(%lu, %lu) %s ", token.span.begin, token.span.end,
               token_type_str(token.type));
        char word_tmp[64] = {};
        memcpy(&word_tmp, &file_str[token.span.begin],
               token.span.end - token.span.begin);
        printf("<%s>", word_tmp);

        printf("\n");
        if (token.type == token_eof ||
            token.span.end >= file_str_array.length) {
            break;
        }
    }
    tokenizer = tokenizer_init(&file_str_array);
    tokenizer.file_name = "example.vyl";
    parse_file(&tokenizer);
    return 0;
}
