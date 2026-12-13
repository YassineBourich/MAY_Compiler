#ifndef MAY_IR_H
#define MAY_IR_H

#include "../semantic_analyzer/semantic.h"

typedef enum IROp {
    IR_COPY,
    IR_COPY_STRUCT,
    IR_COPY_ARRAY,
    IR_COPY_STR,
    IR_ITOF,
    IR_NEG,
    IR_NOT,
    IR_BNOT,
    IR_ADD,
    IR_SUB,
    IR_MUL,
    IR_DIV,
    IR_MOD,
    IR_BAND,
    IR_BOR,
    IR_BXOR,
    IR_BCLEAR,
    IR_SLL,
    IR_SRL,
    IR_SRA,
    IR_AND,
    IR_OR,
    IR_XOR,
    IR_EQ,
    IR_NE,
    IR_LT,
    IR_LE,
    IR_GT,
    IR_GE,
    IR_LABEL,
    IR_JUMP,
    IR_BRANCH_FALSE,
    IR_BRANCH_TRUE,
    IR_FUNC_BEGIN,
    IR_FUNC_END,
    IR_PARAM,
    IR_CALL,
    IR_RETURN,
    IR_PRINT,
    IR_SCAN,
    IR_LEN,
    IR_ALLOC,
    IR_LOAD,
    IR_STORE
} IROp;

typedef enum OperandKind {
    OPERAND_NONE,
    OPERAND_CONST_INT,
    OPERAND_CONST_FLOAT,
    OPERAND_CONST_STR,
    OPERAND_TEMP,
    OPERAND_SYMBOL,
    OPERAND_LABEL,
    OPERAND_FUNC
} OperandKind;

typedef struct Operand {
    OperandKind kind;
    TypeKind type_kind;
    long int_val;
    double float_val;
    unsigned id;                /* temp id, label id, or string literal id */
    const Symbol *sym;          /* For OPERAND_SYMBOL / OPERAND_FUNC */
} Operand;

/* Quadruple: (op, op1, op2, result) */
typedef struct IRInstr {
    IROp op;
    Operand op1;
    Operand op2;
    Operand result;
    SourcePos pos;
    struct IRInstr *next;
} IRInstr;

typedef struct StringLiteral {
    unsigned id;
    char *value;
    struct StringLiteral *next;
} StringLiteral;

typedef struct IRProgram {
    IRInstr *head;
    IRInstr *tail;
    StringLiteral *strings;
    StringLiteral *strings_tail;
    unsigned next_temp;
    unsigned next_label;
    unsigned next_string;
} IRProgram;

int ir_generate(const AstNode *program, IRProgram *ir);
void ir_dump(const IRProgram *ir);
void ir_free(IRProgram *ir);

#endif /* MAY_IR_H */
