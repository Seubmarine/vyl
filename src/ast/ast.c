#include "ast.h"
#include <assert.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

AstNumber *ast_number_init(Tokenizer *tokenizer, Token *token) {
    AstNumber *node = malloc(sizeof(*node));
    node->header.type = AstTypeNumber;

    char *begin_ptr = &tokenizer->data.data[token->span.begin];
    char *end_ptr = "\0";
    node->number = strtoll(begin_ptr, &end_ptr, 10);
    assert(begin_ptr != end_ptr);
    return node;
}

AstLiteral *ast_literal_init(Tokenizer *tokenizer, Token *token) {
    AstLiteral *node = malloc(sizeof(*node));
    node->header.type = AstTypeLiteral;

    usize strlen = token->span.end - token->span.begin;
    assert(strlen != 0);
    node->word = malloc(sizeof(u8) * (strlen + 1));
    node->word[strlen] = '\0';
    memcpy(node->word, &tokenizer->data.data[token->span.begin], strlen);
    return node;
}

AstOperator *ast_operator_init(Token *token) {
    enum OperationType type;

    switch (token->type) {
    case token_operator_add:
        type = OperationTypeAdd;
        break;
    case token_operator_multiply:
        type = OperationTypeMultiply;
        break;
    case token_operator_assign:
        type = OperationTypeAssign;
        break;
    default:
        return NULL;
    }

    AstOperator *node = malloc(sizeof(*node));
    node->header.type = AstTypeOperator;
    node->token = token;
    node->operation_type = type;
    return node;
}

AstNode *parse_primary(Tokenizer *tokenizer) {
    Token token = tokenizer_next(tokenizer);

    AstNode *current = NULL;

    if (token.type == token_number) {
        current = (AstNode *)ast_number_init(tokenizer, &token);
    } else if (token.type == token_word) {
        current = (AstNode *)ast_literal_init(tokenizer, &token);
    }
    return current;
}

AstNode *parse_unary(Tokenizer *tokenizer) { return parse_primary(tokenizer); }

// Parsing: * /
AstNode *parse_factor(Tokenizer *tokenizer) {
    AstNode *current = parse_unary(tokenizer);
    Token op_token;
    while (tokenizer_match(tokenizer, &op_token, token_operator_multiply,
                           token_operator_division)) {
        AstOperator *op = ast_operator_init(&op_token);
        op->lhs = current;
        op->rhs = parse_unary(tokenizer);
        current = (AstNode *)op;
    }
    return current;
}

// Parsing: + -
AstNode *parse_term(Tokenizer *tokenizer) {
    AstNode *current = parse_factor(tokenizer);
    Token op_token;
    while (tokenizer_match(tokenizer, &op_token, token_operator_add,
                           token_operator_minus)) {
        AstOperator *op = ast_operator_init(&op_token);
        op->lhs = current;
        op->rhs = parse_factor(tokenizer);
        current = (AstNode *)op;
    }
    return current;
}

AstNode *parse_expression(Tokenizer *tokenizer) {

    return parse_term(tokenizer);
}

AstNode *parse_line(Tokenizer *tokenizer) {

    AstNode *expression = parse_expression(tokenizer);
    Token token = tokenizer_next(tokenizer);
    if (token.type == token_semicolon || token.type == token_eof) {
        return expression;
    }
    TokenDebugInfo debug = token_debug_info(tokenizer, &token);
    char *full_info = token_debug_info_str(&debug);
    printf("%s expected ; (semicolon) but found '%s'\n", full_info, debug.str);
    return NULL;
}

AstFunction *parse_function(Tokenizer *tokenizer) {
    assert(tokenizer_next(tokenizer).type == token_keyword_fn);
    AstFunction *fn = malloc(sizeof(*fn));

    Token token_fn_name = tokenizer_next(tokenizer);
    AstLiteral *ast_fn_name = ast_literal_init(tokenizer, &token_fn_name);
    fn->name = ast_fn_name->word;

    // parse parameters list (a : Some, b : Type)
}

char *parse_literal(Tokenizer *tokenizer) {
    Token t = tokenizer_next(tokenizer);
    if (t.type != token_word) {
        return NULL;
    }
}

AstTypeData *parse_type_data(Tokenizer *tokenizer) {
    AstTypeData *type_data = malloc(sizeof(*type_data));
    type_data->header.type = AstTypeTypeData;
    Token name = tokenizer_next(tokenizer);

    type_data->literal = ast_literal_init(tokenizer, &name)->word;
    return type_data;
}

AstTypedVariable *parse_typed_variable(Tokenizer *tokenizer) {
    Token token_variable_name = tokenizer_next(tokenizer);
    AstLiteral *variable_name =
        ast_literal_init(tokenizer, &token_variable_name);
    assert(tokenizer_check(tokenizer, NULL, token_colon));
    AstLiteral *type_name = ast_literal_init(tokenizer);
    ast_literal_init(tokenizer, &token_variable_name);
}

AstFile *parse_file(Tokenizer *tokenizer) {
    AstFile *file = malloc(sizeof(*file));
    memset(file, 0, sizeof(*file));

    if (tokenizer_peek(tokenizer).type == token_keyword_fn) {
        file->functions[file->function_count++] = parse_function();
    }
}