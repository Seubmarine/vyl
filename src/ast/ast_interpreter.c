#include "ast.h"
#include <stdio.h>

typedef struct Variable {
    char *name;
    char *type_name;
    u8 value[];
} Variable;

typedef struct Function {
    char *name;
    Variable parameters[16];
} Function;

#define log_not_implemented()

u64 ast_operator_interpret(Interpreter *i, AstOperator *o) {
    u64 left = ast_interpret(i, o->lhs);
    u64 right = ast_interpret(i, o->rhs);
    switch (o->operation_type) {
    case OperationTypeAdd:
        printf("%lu + %lu == %lu\n", left, right, left + right);
        return left + right;
    case OperationTypeMultiply:
        printf("%lu * %lu == %lu\n", left, right, left * right);
        return left * right;
    default:
        break;
    }
}

u64 ast_interpret(Interpreter *i, AstNode *ast) {
    switch (ast->type) {
    case AstTypeOperator:
        return ast_operator_interpret(i, (AstOperator *)ast);
    case AstTypeNumber:
        AstNumber *number = (AstNumber *)ast;
        // printf("In order: %lu\n", number->number);
        return number->number;
    default:
        break;
    }
}