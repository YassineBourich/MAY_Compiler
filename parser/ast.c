#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Private allocation registry so all AST nodes (including discarded fragments
   on syntax errors) are freed cleanly in ast_free_all(). */
typedef struct Allocation {
    AstNode node;
    struct Allocation *next;
} Allocation;

static Allocation *allocations = NULL;

static void memory_error(void) {
    fputs("Fatal error: out of memory during AST allocation.\n", stderr);
    ast_free_all();
    exit(EXIT_FAILURE);
}

AstNode *ast_node(NodeKind kind, AstNode *left, AstNode *right, SourcePos pos) {
    Allocation *item = calloc(1, sizeof *item);
    if (!item) memory_error();
    item->next = allocations;
    allocations = item;
    item->node.kind = kind;
    item->node.left = left;
    item->node.right = right;
    item->node.pos = pos;
    return &item->node;
}

AstNode *ast_int(long value, SourcePos pos) {
    AstNode *node = ast_node(AST_INT, NULL, NULL, pos);
    node->int_value = value;
    return node;
}

AstNode *ast_float(double value, SourcePos pos) {
    AstNode *node = ast_node(AST_FLOAT, NULL, NULL, pos);
    node->float_value = value;
    return node;
}

AstNode *ast_string(const char *value, SourcePos pos) {
    AstNode *node = ast_node(AST_STRING, NULL, NULL, pos);
    node->string_value = malloc(strlen(value) + 1);
    if (!node->string_value) memory_error();
    strcpy(node->string_value, value);
    return node;
}

AstNode *ast_char(char value, SourcePos pos) {
    AstNode *node = ast_node(AST_CHAR, NULL, NULL, pos);
    node->char_value = value;
    return node;
}

AstNode *ast_id(const char *name, SourcePos pos) {
    AstNode *node = ast_node(AST_ID, NULL, NULL, pos);
    node->name = malloc(strlen(name) + 1);
    if (!node->name) memory_error();
    strcpy(node->name, name);
    return node;
}

AstNode *ast_append(AstNode *list, AstNode *statement) {
    if (!list) return statement;
    if (!statement) return list;
    AstNode *last = list;
    while (last->next) last = last->next;
    last->next = statement;
    return list;
}

AstNode *ast_append_last(AstNode *list, AstNode *last) {
    return ast_append(list, last);
}

void ast_print(const AstNode *node, int depth) {
    static const char *const node_names[] = {
        [AST_ADDITION]              = "ADDITION",
        [AST_AND]                   = "AND",
        [AST_AND_ASSIGN]            = "AND_ASSIGN",
        [AST_ARGUMENT]              = "ARGUMENT",
        [AST_ARITHMETIC_NEGATION]   = "ARITHMETIC_NEGATION",
        [AST_ARRAY_ACCESS]          = "ARRAY_ACCESS",
        [AST_ARRAY_INITIALIZATION]  = "ARRAY_INITIALIZATION",
        [AST_ARRAY_TYPE]            = "ARRAY_TYPE",
        [AST_ASSIGN]                = "ASSIGN",
        [AST_ATTRIBUTE_ACCESS]      = "ATTRIBUTE_ACCESS",
        [AST_BIT_CLEAR]             = "BIT_CLEAR",
        [AST_BITWISE_AND]           = "BITWISE_AND",
        [AST_BITWISE_NEGATION]      = "BITWISE_NEGATION",
        [AST_BITWISE_OR]            = "BITWISE_OR",
        [AST_BITWISE_XOR]           = "BITWISE_XOR",
        [AST_BLOCK]                 = "BLOCK",
        [AST_BOOLEAN_NEGATION]      = "BOOLEAN_NEGATION",
        [AST_BREAK]                 = "BREAK",
        [AST_CHAR]                  = "CHAR",
        [AST_CLEAR_ASSIGN]          = "CLEAR_ASSIGN",
        [AST_CONST_INIT_IMPLICIT]   = "CONST_INIT_IMPLICIT",
        [AST_CONST_INIT_TYPED]      = "CONST_INIT_TYPED",
        [AST_CONTINUE]              = "CONTINUE",
        [AST_DECLARATION]           = "DECLARATION",
        [AST_DECREMENT]             = "DECREMENT",
        [AST_DIV]                   = "DIV",
        [AST_DO_WHILE]              = "DO_WHILE",
        [AST_ELSE_BLOCK]            = "ELSE_BLOCK",
        [AST_EQ]                    = "EQ",
        [AST_EXPRESSION]            = "EXPRESSION",
        [AST_FLOAT]                 = "FLOAT",
        [AST_FOR]                   = "FOR",
        [AST_FOR_ARGS]              = "FOR_ARGS",
        [AST_FOR_TRIPLET]           = "FOR_TRIPLET",
        [AST_FUNC_CALL]             = "FUNC_CALL",
        [AST_FUNC_DECL]             = "FUNC_DECL",
        [AST_FUNC_HEADER]           = "FUNC_HEADER",
        [AST_FUNC_NAME_PARAMS]      = "FUNC_NAME_PARAMS",
        [AST_GE]                    = "GE",
        [AST_GT]                    = "GT",
        [AST_ID]                    = "ID",
        [AST_IF_STATEMENT]          = "IF_STATEMENT",
        [AST_INCREMENT]             = "INCREMENT",
        [AST_INT]                   = "INT",
        [AST_LE]                    = "LE",
        [AST_LT]                    = "LT",
        [AST_MINUS_ASSIGN]          = "MINUS_ASSIGN",
        [AST_MOD]                   = "MOD",
        [AST_MOD_ASSIGN]            = "MOD_ASSIGN",
        [AST_MUL]                   = "MUL",
        [AST_NE]                    = "NE",
        [AST_OR]                    = "OR",
        [AST_OR_ASSIGN]             = "OR_ASSIGN",
        [AST_PARAM]                 = "PARAM",
        [AST_PLUS_ASSIGN]           = "PLUS_ASSIGN",
        [AST_PROGRAM]               = "PROGRAM",
        [AST_RAW_IF]                = "RAW_IF",
        [AST_RETURN]                = "RETURN",
        [AST_SHIFT_LIFT_LOGICAL]    = "SHIFT_LEFT_LOGICAL",
        [AST_SHIFT_RIGHT_ARITHMETIC]= "SHIFT_RIGHT_ARITHMETIC",
        [AST_SHIFT_RIGHT_LOGICAL]   = "SHIFT_RIGHT_LOGICAL",
        [AST_SLASH_ASSIGN]          = "SLASH_ASSIGN",
        [AST_SLL_ASSIGN]            = "SLL_ASSIGN",
        [AST_SRA_ASSIGN]            = "SRA_ASSIGN",
        [AST_SRL_ASSIGN]            = "SRL_ASSIGN",
        [AST_STAR_ASSIGN]           = "STAR_ASSIGN",
        [AST_STRING]                = "STRING",
        [AST_STRUCT_DECLARATION]    = "STRUCT_DECLARATION",
        [AST_STRUCT_INITIALIZATION] = "STRUCT_INITIALIZATION",
        [AST_SUBTRACTION]           = "SUBTRACTION",
        [AST_SWITCH]                = "SWITCH",
        [AST_SWITCH_CASE]           = "SWITCH_CASE",
        [AST_SWITCH_DEFAULT]        = "SWITCH_DEFAULT",
        [AST_VAR_INIT_IMPLICIT]     = "VAR_INIT_IMPLICIT",
        [AST_VAR_INIT_TYPED]        = "VAR_INIT_TYPED",
        [AST_VARIADIC_PARAM]        = "VARIADIC_PARAM",
        [AST_WHILE]                 = "WHILE",
        [AST_XOR]                   = "XOR",
        [AST_XOR_ASSIGN]            = "XOR_ASSIGN"
    };

    for (; node; node = node->next) {
        const char *label = node_names[node->kind] ? node_names[node->kind] : "UNKNOWN";
        printf("%*s%s @ %d:%d", depth * 2, "", label, node->pos.line, node->pos.column);
        if (node->kind == AST_INT) printf(" %ld", node->int_value);
        if (node->kind == AST_FLOAT) printf(" %g", node->float_value);
        if (node->kind == AST_STRING) printf(" \"%s\"", node->string_value);
        if (node->kind == AST_CHAR) printf(" '%c'", node->char_value);
        if (node->kind == AST_ID) printf(" %s", node->name);
        putchar('\n');
        ast_print(node->left, depth + 1);
        ast_print(node->right, depth + 1);
    }
}

void ast_free_all(void) {
    while (allocations) {
        Allocation *next = allocations->next;
        free(allocations->node.name);
        free(allocations->node.string_value);
        free(allocations);
        allocations = next;
    }
}
