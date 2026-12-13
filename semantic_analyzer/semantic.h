#ifndef MAY_SEMANTIC_H
#define MAY_SEMANTIC_H

#include "../parser/ast.h"
#include "types.h"

typedef enum SymbolKind {
    SYM_VAR,
    SYM_CONST,
    SYM_PARAM,
    SYM_FUNC,
    SYM_STRUCT
} SymbolKind;

typedef struct ParamInfo {
    char *name;
    Type *type;
    struct Symbol *symbol;
    struct ParamInfo *next;
} ParamInfo;

typedef struct Symbol {
    unsigned id;
    SymbolKind kind;
    char *name;
    Type *type;                 /* Variable/const/param/struct type, or function return type */
    ParamInfo *params;          /* For SYM_FUNC: parameter list */
    int param_count;            /* For SYM_FUNC: number of fixed parameters */
    int is_variadic;            /* For SYM_FUNC: 1 if variadic (e.g., print) */
    int is_builtin;             /* 1 for built-in constants/functions */
    int is_global;              /* 1 if declared at top-level program scope */
    SourcePos declared_at;
    int depth;
    struct Symbol *next;
} Symbol;

typedef struct Scope {
    Symbol *symbols;
    struct Scope *parent;
    struct Scope *next_allocated;
    int depth;
} Scope;

typedef struct SemanticContext {
    Scope *current;
    Scope *global;
    Scope *all_scopes;
    Type *all_types;
    unsigned next_symbol_id;
    int error_count;

    /* Contextual tracking for return / break / continue validation */
    Symbol *current_function;
    int function_depth;         /* scope depth where current_function's own scope starts */
    int loop_depth;
    int switch_depth;

    /* Cached primitive singleton types */
    Type *t_void;
    Type *t_int;
    Type *t_float;
    Type *t_bool;
    Type *t_char;
    Type *t_string;
    Type *t_null;
    Type *t_error;
} SemanticContext;

void semantic_context_init(SemanticContext *ctx);
int semantic_check_program(SemanticContext *ctx, AstNode *program);
void semantic_context_destroy(SemanticContext *ctx);

const char *type_to_string(const Type *type);
int type_equals(const Type *a, const Type *b);
int struct_type_size(const Type *type);

#endif /* MAY_SEMANTIC_H */
