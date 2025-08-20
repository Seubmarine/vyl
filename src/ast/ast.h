#include "../tokenizer/tokenizer.h"
#include "../types.h"

enum AstType {
    AstTypeExpression,
    AstTypeFunction,
    AstTypeAssign,
    AstTypeNumber,
    AstTypeTypeData,
    AstTypeLiteral,
    AstTypeOperator,
    AstTypeDeclareVariable,
    AstTypeCondition,
};

typedef struct AstNode {
    enum AstType type;
} AstNode;

typedef struct AstBlock {
    struct AstNode header;
    usize length;
    usize capacity;
    AstNode *data;
} AstBlock;

typedef struct AstTypeData {
    struct AstNode header;
    AstLiteral *literal;
} AstTypeData;

typedef struct AstParameters {
    char *name;
    AstTypeData *type;
} AstParameters;

typedef struct AstFunction {
    struct AstNode header;
    char *name;
    AstTypeData return_type;
    AstParameters parameters[16];
    AstBlock *block;
} AstFunction;

typedef struct AstCondition {
    struct AstNode header;
    AstBlock block;
    Token cond;
} AstCondition;

typedef struct AstNumber {
    struct AstNode header;
    u64 number;
} AstNumber;

typedef struct AstLiteral {
    struct AstNode header;
    char *word;
} AstLiteral;

enum OperationType {
    OperationTypeAdd,
    OperationTypeMultiply,
    OperationTypeAssign,
};

typedef struct AstNodeOperation {
    struct AstNode header;
    Token *token;
    AstNode *lhs;
    AstNode *rhs;
    enum OperationType operation_type;
} AstOperator;

AstNode *parse_line(Tokenizer *token);

typedef struct AstFile {
    struct AstNode header;
    AstFunction functions[64];
    usize function_count;
} AstFile;

typedef struct Interpreter {
    // Function functions[256];
} Interpreter;

u64 ast_interpret(Interpreter *i, AstNode *ast);