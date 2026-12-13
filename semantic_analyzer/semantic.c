#include "semantic.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Memory & Type Helpers
 * ========================================================================= */

static void *xcalloc(size_t n, size_t size) {
    void *p = calloc(n, size);
    if (!p) {
        fputs("Fatal error: out of memory in semantic analyzer.\n", stderr);
        exit(EXIT_FAILURE);
    }
    return p;
}

static char *xstrdup(const char *s) {
    size_t len = strlen(s);
    char *copy = xcalloc(len + 1, 1);
    memcpy(copy, s, len + 1);
    return copy;
}

static Type *alloc_type(SemanticContext *ctx, TypeKind kind) {
    Type *t = xcalloc(1, sizeof *t);
    t->kind = kind;
    t->array_len = -1;
    t->next_alloc = ctx->all_types;
    ctx->all_types = t;
    return t;
}

static Type *make_array_type(SemanticContext *ctx, Type *elem_type, int len) {
    Type *t = alloc_type(ctx, TYPE_ARRAY);
    t->elem_type = elem_type;
    t->array_len = len;
    return t;
}

static void semantic_error(SemanticContext *ctx, SourcePos pos, const char *fmt, ...) {
    va_list args;
    ++ctx->error_count;
    fprintf(stderr, "Semantic error @ %d:%d: ", pos.line, pos.column);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fputc('\n', stderr);
}

const char *type_to_string(const Type *type) {
    static char buf[128];
    if (!type) return "<unknown>";
    switch (type->kind) {
        case TYPE_VOID:   return "void";
        case TYPE_INT:    return "int";
        case TYPE_FLOAT:  return "float";
        case TYPE_BOOL:   return "bool";
        case TYPE_CHAR:   return "char";
        case TYPE_STRING: return "string";
        case TYPE_NULL:   return "null";
        case TYPE_ARRAY:
            snprintf(buf, sizeof buf, "%s[]", type_to_string(type->elem_type));
            return buf;
        case TYPE_STRUCT: return type->struct_name ? type->struct_name : "struct";
        case TYPE_ERROR:  return "<error>";
    }
    return "<unknown>";
}

int type_equals(const Type *a, const Type *b) {
    if (!a || !b) return 0;
    if (a->kind != b->kind) return 0;
    if (a->kind == TYPE_ARRAY) {
        return type_equals(a->elem_type, b->elem_type);
    }
    if (a->kind == TYPE_STRUCT) {
        if (!a->struct_name || !b->struct_name) return a == b;
        return strcmp(a->struct_name, b->struct_name) == 0;
    }
    return 1;
}

int struct_type_size(const Type *type) {
    if (!type || type->kind != TYPE_STRUCT) return 4;
    int size = 0;
    for (StructField *f = type->fields; f; f = f->next) {
        size += 4;
    }
    return size > 0 ? size : 4;
}

static int is_nullable_type(const Type *t) {
    return t && (t->kind == TYPE_STRING || t->kind == TYPE_ARRAY || t->kind == TYPE_STRUCT);
}

static int is_implicitly_convertible(const Type *from, const Type *to) {
    if (!from || !to) return 0;
    if (from->kind == TYPE_ERROR || to->kind == TYPE_ERROR) return 1;
    if (type_equals(from, to)) return 1;
    if (from->kind == TYPE_INT && to->kind == TYPE_FLOAT) return 1;
    if (from->kind == TYPE_NULL && is_nullable_type(to)) return 1;
    return 0;
}

/* =========================================================================
 * Scope & Symbol Table Management
 * ========================================================================= */

static void push_scope(SemanticContext *ctx) {
    Scope *s = xcalloc(1, sizeof *s);
    s->parent = ctx->current;
    s->depth = ctx->current ? ctx->current->depth + 1 : 0;
    s->next_allocated = ctx->all_scopes;
    ctx->all_scopes = s;
    ctx->current = s;
}

static void pop_scope(SemanticContext *ctx) {
    if (ctx->current && ctx->current->parent) {
        ctx->current = ctx->current->parent;
    }
}

static Symbol *lookup_in_scope(const Scope *scope, const char *name) {
    for (Symbol *sym = scope ? scope->symbols : NULL; sym; sym = sym->next) {
        if (strcmp(sym->name, name) == 0) {
            return sym;
        }
    }
    return NULL;
}

static Symbol *lookup_symbol(const SemanticContext *ctx, const char *name) {
    for (Scope *s = ctx->current; s; s = s->parent) {
        Symbol *sym = lookup_in_scope(s, name);
        if (sym) return sym;
    }
    return NULL;
}

static Symbol *add_symbol(SemanticContext *ctx, SymbolKind kind, const char *name,
                          Type *type, SourcePos pos) {
    Symbol *sym = xcalloc(1, sizeof *sym);
    sym->id = ctx->next_symbol_id++;
    sym->kind = kind;
    sym->name = xstrdup(name);
    sym->type = type;
    sym->declared_at = pos;
    sym->depth = ctx->current->depth;
    sym->is_global = (ctx->current == ctx->global);
    sym->next = ctx->current->symbols;
    ctx->current->symbols = sym;
    return sym;
}

static int signatures_equal(const ParamInfo *a, const ParamInfo *b) {
    while (a && b) {
        if (!type_equals(a->type, b->type)) return 0;
        a = a->next;
        b = b->next;
    }
    return a == NULL && b == NULL;
}

static Type *resolve_type_name(SemanticContext *ctx, const char *name, SourcePos pos) {
    if (strcmp(name, "int") == 0)    return ctx->t_int;
    if (strcmp(name, "float") == 0)  return ctx->t_float;
    if (strcmp(name, "bool") == 0)   return ctx->t_bool;
    if (strcmp(name, "char") == 0)   return ctx->t_char;
    if (strcmp(name, "string") == 0) return ctx->t_string;
    if (strcmp(name, "void") == 0)   return ctx->t_void;

    Symbol *sym = lookup_symbol(ctx, name);
    if (sym && sym->kind == SYM_STRUCT) {
        return sym->type;
    }
    semantic_error(ctx, pos, "unknown type '%s'", name);
    return ctx->t_error;
}

static Type *resolve_type_ast(SemanticContext *ctx, const AstNode *type_node) {
    if (!type_node) return ctx->t_error;
    if (type_node->kind == AST_ARRAY_TYPE) {
        Type *elem = resolve_type_ast(ctx, type_node->left);
        if (elem == ctx->t_error) return ctx->t_error;
        if (elem->kind == TYPE_VOID) {
            semantic_error(ctx, type_node->pos, "array element type cannot be 'void'");
            return ctx->t_error;
        }
        return make_array_type(ctx, elem, -1);
    }
    return resolve_type_name(ctx, type_node->name, type_node->pos);
}

static void register_builtins(SemanticContext *ctx) {
    SourcePos builtin_pos = {0, 0};

    Symbol *s_true = add_symbol(ctx, SYM_CONST, "true", ctx->t_bool, builtin_pos);
    s_true->is_builtin = 1;

    Symbol *s_false = add_symbol(ctx, SYM_CONST, "false", ctx->t_bool, builtin_pos);
    s_false->is_builtin = 1;

    Symbol *s_null = add_symbol(ctx, SYM_CONST, "null", ctx->t_null, builtin_pos);
    s_null->is_builtin = 1;

    Symbol *s_print = add_symbol(ctx, SYM_FUNC, "print", ctx->t_void, builtin_pos);
    s_print->is_builtin = 1;
    s_print->is_variadic = 1;

    Symbol *s_scan = add_symbol(ctx, SYM_FUNC, "scan", ctx->t_int, builtin_pos);
    s_scan->is_builtin = 1;
    s_scan->param_count = 0;

    Symbol *s_len = add_symbol(ctx, SYM_FUNC, "len", ctx->t_int, builtin_pos);
    s_len->is_builtin = 1;
    s_len->param_count = 1;
    ParamInfo *p = xcalloc(1, sizeof *p);
    p->name = xstrdup("s");
    p->type = ctx->t_string;
    s_len->params = p;
}

void semantic_context_init(SemanticContext *ctx) {
    memset(ctx, 0, sizeof *ctx);
    ctx->next_symbol_id = 1;
    ctx->t_void   = alloc_type(ctx, TYPE_VOID);
    ctx->t_int    = alloc_type(ctx, TYPE_INT);
    ctx->t_float  = alloc_type(ctx, TYPE_FLOAT);
    ctx->t_bool   = alloc_type(ctx, TYPE_BOOL);
    ctx->t_char   = alloc_type(ctx, TYPE_CHAR);
    ctx->t_string = alloc_type(ctx, TYPE_STRING);
    ctx->t_null   = alloc_type(ctx, TYPE_NULL);
    ctx->t_error  = alloc_type(ctx, TYPE_ERROR);

    push_scope(ctx);
    ctx->global = ctx->current;
    register_builtins(ctx);
}

/* =========================================================================
 * Return-Path Analysis
 * ========================================================================= */

static int stmt_list_always_returns(const AstNode *list);

static int stmt_always_returns(const AstNode *s) {
    if (!s) return 0;
    switch (s->kind) {
        case AST_RETURN:
            return 1;
        case AST_BLOCK:
            return stmt_list_always_returns(s->left);
        case AST_IF_STATEMENT: {
            const AstNode *first = s->left;
            if (!first || !stmt_always_returns(first->right)) return 0;
            int has_else = 0;
            for (const AstNode *br = s->right; br; br = br->next) {
                if (br->kind == AST_RAW_IF) {
                    if (!stmt_always_returns(br->right)) return 0;
                } else if (br->kind == AST_ELSE_BLOCK) {
                    has_else = 1;
                    if (!stmt_always_returns(br->left)) return 0;
                }
            }
            return has_else;
        }
        case AST_SWITCH: {
            int has_default = 0;
            for (const AstNode *c = s->right; c; c = c->next) {
                if (c->kind == AST_SWITCH_CASE) {
                    if (!stmt_list_always_returns(c->right)) return 0;
                } else if (c->kind == AST_SWITCH_DEFAULT) {
                    has_default = 1;
                    if (!stmt_list_always_returns(c->left)) return 0;
                }
            }
            return has_default;
        }
        default:
            return 0;
    }
}

static int stmt_list_always_returns(const AstNode *list) {
    for (const AstNode *s = list; s; s = s->next) {
        if (stmt_always_returns(s)) return 1;
    }
    return 0;
}

/* =========================================================================
 * Expression & Statement Type Checking
 * ========================================================================= */

static Type *check_expr(SemanticContext *ctx, AstNode *node);
static void check_stmt(SemanticContext *ctx, AstNode *node);
static void check_stmt_list(SemanticContext *ctx, AstNode *list);

static Type *set_node_type(AstNode *node, Type *t) {
    if (node) node->inferred_type = t;
    return t;
}

static void format_signature(char *buf, size_t cap, const char *ret_name,
                             const char *fname, const ParamInfo *params) {
    size_t pos = (size_t)snprintf(buf, cap, "%s %s(", ret_name, fname);
    for (const ParamInfo *p = params; p && pos < cap; p = p->next) {
        pos += (size_t)snprintf(buf + pos, cap - pos, "%s%s",
                                p == params ? "" : ", ", type_to_string(p->type));
    }
    if (pos < cap) snprintf(buf + pos, cap - pos, ")");
}

static void format_actual_signature(char *buf, size_t cap, const char *ret_name,
                                    const char *fname, const AstNode *args) {
    size_t pos = (size_t)snprintf(buf, cap, "%s %s(", ret_name, fname);
    for (const AstNode *a = args; a && pos < cap; a = a->next) {
        pos += (size_t)snprintf(buf + pos, cap - pos, "%s%s",
                                a == args ? "" : ", ",
                                type_to_string(a->left->inferred_type));
    }
    if (pos < cap) snprintf(buf + pos, cap - pos, ")");
}

static Symbol *find_closest_overload(const SemanticContext *ctx, const char *fname,
                                     const AstNode *args, int arg_count) {
    Symbol *best = NULL;
    int best_score = 1000000;
    for (Scope *s = ctx->current; s; s = s->parent) {
        for (Symbol *sym = s->symbols; sym; sym = sym->next) {
            if (sym->kind != SYM_FUNC || strcmp(sym->name, fname) != 0) continue;
            int diff = sym->param_count - arg_count;
            if (diff < 0) diff = -diff;
            int score = diff * 10;
            const ParamInfo *p = sym->params;
            const AstNode *a = args;
            while (p && a) {
                if (!is_implicitly_convertible(a->left->inferred_type, p->type)) {
                    score += 1;
                }
                p = p->next;
                a = a->next;
            }
            if (score < best_score) {
                best_score = score;
                best = sym;
            }
        }
    }
    return best;
}

static Type *check_func_call(SemanticContext *ctx, AstNode *node) {
    const char *fname = node->left->name;
    AstNode *args = node->right;

    int arg_count = 0;
    for (AstNode *a = args; a; a = a->next) {
        check_expr(ctx, a->left);
        ++arg_count;
    }

    for (AstNode *a = args; a; a = a->next) {
        if (a->left->inferred_type == ctx->t_error) {
            return set_node_type(node, ctx->t_error);
        }
    }

    if (strcmp(fname, "print") == 0) {
        Symbol *s_print = lookup_symbol(ctx, "print");
        if (arg_count == 0) {
            semantic_error(ctx, node->pos, "print() requires at least 1 argument");
            return set_node_type(node, ctx->t_error);
        }
        for (AstNode *a = args; a; a = a->next) {
            Type *at = a->left->inferred_type;
            if (at->kind != TYPE_INT && at->kind != TYPE_FLOAT &&
                at->kind != TYPE_BOOL && at->kind != TYPE_CHAR &&
                at->kind != TYPE_STRING) {
                semantic_error(ctx, a->pos, "print() cannot display value of type '%s'",
                               type_to_string(at));
                return set_node_type(node, ctx->t_error);
            }
        }
        node->resolved_func = s_print;
        return set_node_type(node, ctx->t_void);
    }

    if (strcmp(fname, "len") == 0) {
        Symbol *s_len = lookup_symbol(ctx, "len");
        if (arg_count != 1) {
            semantic_error(ctx, node->pos, "len() expects 1 argument, got %d", arg_count);
            return set_node_type(node, ctx->t_error);
        }
        Type *at = args->left->inferred_type;
        if (at->kind != TYPE_STRING) {
            semantic_error(ctx, args->pos, "len() expects a string argument, got '%s'",
                           type_to_string(at));
            return set_node_type(node, ctx->t_error);
        }
        node->resolved_func = s_len;
        return set_node_type(node, ctx->t_int);
    }

    Symbol *exact_match = NULL;
    Symbol *cast_match = NULL;
    int cast_matches = 0;
    int found_any_func = 0;
    int found_non_func = 0;

    for (Scope *s = ctx->current; s; s = s->parent) {
        for (Symbol *sym = s->symbols; sym; sym = sym->next) {
            if (strcmp(sym->name, fname) != 0) continue;
            if (sym->kind != SYM_FUNC) {
                found_non_func = 1;
                continue;
            }
            found_any_func = 1;
            if (sym->param_count != arg_count) continue;

            int exact = 1;
            int convertible = 1;
            ParamInfo *p = sym->params;
            AstNode *a = args;
            while (p && a) {
                Type *at = a->left->inferred_type;
                if (!type_equals(at, p->type)) exact = 0;
                if (!is_implicitly_convertible(at, p->type)) {
                    convertible = 0;
                    break;
                }
                p = p->next;
                a = a->next;
            }
            if (exact) {
                exact_match = sym;
                break;
            }
            if (convertible) {
                cast_match = sym;
                ++cast_matches;
            }
        }
        if (exact_match) break;
    }

    if (!found_any_func) {
        if (found_non_func) {
            semantic_error(ctx, node->pos, "'%s' is not a function", fname);
        } else {
            semantic_error(ctx, node->pos, "undeclared function '%s'", fname);
        }
        return set_node_type(node, ctx->t_error);
    }

    Symbol *chosen = exact_match;
    if (!chosen) {
        if (cast_matches == 1) {
            chosen = cast_match;
        } else if (cast_matches > 1) {
            semantic_error(ctx, node->pos, "ambiguous call to overloaded function '%s'", fname);
            return set_node_type(node, ctx->t_error);
        } else {
            Symbol *closest = find_closest_overload(ctx, fname, args, arg_count);
            if (closest) {
                char exp_buf[256], got_buf[256];
                const char *ret_str = type_to_string(closest->type);
                format_signature(exp_buf, sizeof exp_buf, ret_str, fname, closest->params);
                format_actual_signature(got_buf, sizeof got_buf, ret_str, fname, args);
                semantic_error(ctx, node->pos, "expected %s got %s", exp_buf, got_buf);
            } else {
                semantic_error(ctx, node->pos, "no matching overload for call to '%s'", fname);
            }
            return set_node_type(node, ctx->t_error);
        }
    }

    ParamInfo *p = chosen->params;
    AstNode *a = args;
    while (p && a) {
        if (!type_equals(a->left->inferred_type, p->type) &&
            a->left->inferred_type->kind == TYPE_INT && p->type->kind == TYPE_FLOAT) {
            a->left->cast_to = ctx->t_float;
        }
        p = p->next;
        a = a->next;
    }

    node->resolved_func = chosen;
    return set_node_type(node, chosen->type);
}

static Type *check_binary_arith(SemanticContext *ctx, AstNode *node, const char *op) {
    Type *lt = check_expr(ctx, node->left);
    Type *rt = check_expr(ctx, node->right);
    if (lt == ctx->t_error || rt == ctx->t_error) return set_node_type(node, ctx->t_error);

    if (lt->kind == TYPE_INT && rt->kind == TYPE_INT) {
        return set_node_type(node, ctx->t_int);
    }
    if ((lt->kind == TYPE_FLOAT || lt->kind == TYPE_INT) &&
        (rt->kind == TYPE_FLOAT || rt->kind == TYPE_INT)) {
        if (lt->kind == TYPE_INT) node->left->cast_to = ctx->t_float;
        if (rt->kind == TYPE_INT) node->right->cast_to = ctx->t_float;
        return set_node_type(node, ctx->t_float);
    }
    semantic_error(ctx, node->pos, "operator '%s' invalid for types '%s' and '%s'",
                   op, type_to_string(lt), type_to_string(rt));
    return set_node_type(node, ctx->t_error);
}

static Type *check_binary_int_only(SemanticContext *ctx, AstNode *node, const char *op) {
    Type *lt = check_expr(ctx, node->left);
    Type *rt = check_expr(ctx, node->right);
    if (lt == ctx->t_error || rt == ctx->t_error) return set_node_type(node, ctx->t_error);

    if (lt->kind == TYPE_INT && rt->kind == TYPE_INT) {
        return set_node_type(node, ctx->t_int);
    }
    semantic_error(ctx, node->pos, "operator '%s' requires int operands, got '%s' and '%s'",
                   op, type_to_string(lt), type_to_string(rt));
    return set_node_type(node, ctx->t_error);
}

static Type *check_binary_bool(SemanticContext *ctx, AstNode *node, const char *op) {
    Type *lt = check_expr(ctx, node->left);
    Type *rt = check_expr(ctx, node->right);
    if (lt == ctx->t_error || rt == ctx->t_error) return set_node_type(node, ctx->t_error);

    if (lt->kind == TYPE_BOOL && rt->kind == TYPE_BOOL) {
        return set_node_type(node, ctx->t_bool);
    }
    semantic_error(ctx, node->pos, "logical operator '%s' requires bool operands, got '%s' and '%s'",
                   op, type_to_string(lt), type_to_string(rt));
    return set_node_type(node, ctx->t_error);
}

static Type *check_comparison(SemanticContext *ctx, AstNode *node, const char *op, int eq_only) {
    Type *lt = check_expr(ctx, node->left);
    Type *rt = check_expr(ctx, node->right);
    if (lt == ctx->t_error || rt == ctx->t_error) return set_node_type(node, ctx->t_error);

    if ((lt->kind == TYPE_INT || lt->kind == TYPE_FLOAT) &&
        (rt->kind == TYPE_INT || rt->kind == TYPE_FLOAT)) {
        if (lt->kind == TYPE_FLOAT && rt->kind == TYPE_INT) node->right->cast_to = ctx->t_float;
        if (lt->kind == TYPE_INT && rt->kind == TYPE_FLOAT) node->left->cast_to = ctx->t_float;
        return set_node_type(node, ctx->t_bool);
    }
    if (lt->kind == TYPE_CHAR && rt->kind == TYPE_CHAR) {
        return set_node_type(node, ctx->t_bool);
    }
    if (eq_only) {
        if ((lt->kind == TYPE_BOOL && rt->kind == TYPE_BOOL) ||
            (lt->kind == TYPE_STRING && rt->kind == TYPE_STRING) ||
            (lt->kind == TYPE_NULL && (is_nullable_type(rt) || rt->kind == TYPE_NULL)) ||
            (rt->kind == TYPE_NULL && is_nullable_type(lt))) {
            return set_node_type(node, ctx->t_bool);
        }
    }
    semantic_error(ctx, node->pos, "comparison '%s' invalid for types '%s' and '%s'",
                   op, type_to_string(lt), type_to_string(rt));
    return set_node_type(node, ctx->t_error);
}

static Type *check_expr(SemanticContext *ctx, AstNode *node) {
    if (!node) return ctx->t_void;

    switch (node->kind) {
        case AST_INT:    return set_node_type(node, ctx->t_int);
        case AST_FLOAT:  return set_node_type(node, ctx->t_float);
        case AST_STRING: return set_node_type(node, ctx->t_string);
        case AST_CHAR:   return set_node_type(node, ctx->t_char);

        case AST_ID: {
            Symbol *sym = lookup_symbol(ctx, node->name);
            if (!sym) {
                semantic_error(ctx, node->pos, "undeclared identifier '%s'", node->name);
                return set_node_type(node, ctx->t_error);
            }
            if (sym->kind == SYM_FUNC || sym->kind == SYM_STRUCT) {
                semantic_error(ctx, node->pos, "'%s' cannot be used as a value", node->name);
                return set_node_type(node, ctx->t_error);
            }
            if (!sym->is_global && !sym->is_builtin && ctx->current_function &&
                sym->depth <= ctx->current_function->depth) {
                semantic_error(ctx, node->pos,
                               "nested function '%s' cannot capture local variable '%s' from enclosing scope",
                               ctx->current_function->name, node->name);
                return set_node_type(node, ctx->t_error);
            }
            node->binding = sym;
            return set_node_type(node, sym->type);
        }

        case AST_ADDITION:    return check_binary_arith(ctx, node, "+");
        case AST_SUBTRACTION: return check_binary_arith(ctx, node, "-");
        case AST_MUL:         return check_binary_arith(ctx, node, "*");
        case AST_DIV:         return check_binary_arith(ctx, node, "/");

        case AST_MOD:                    return check_binary_int_only(ctx, node, "%");
        case AST_BITWISE_AND:            return check_binary_int_only(ctx, node, "&");
        case AST_BITWISE_OR:             return check_binary_int_only(ctx, node, "|");
        case AST_BITWISE_XOR:            return check_binary_int_only(ctx, node, "^");
        case AST_BIT_CLEAR:              return check_binary_int_only(ctx, node, "&^");
        case AST_SHIFT_LIFT_LOGICAL:     return check_binary_int_only(ctx, node, "<<");
        case AST_SHIFT_RIGHT_LOGICAL:    return check_binary_int_only(ctx, node, ">>");
        case AST_SHIFT_RIGHT_ARITHMETIC: return check_binary_int_only(ctx, node, ">>>");

        case AST_AND: return check_binary_bool(ctx, node, "&&");
        case AST_OR:  return check_binary_bool(ctx, node, "||");
        case AST_XOR: return check_binary_bool(ctx, node, "^^");

        case AST_EQ: return check_comparison(ctx, node, "==", 1);
        case AST_NE: return check_comparison(ctx, node, "!=", 1);
        case AST_LT: return check_comparison(ctx, node, "<", 0);
        case AST_LE: return check_comparison(ctx, node, "<=", 0);
        case AST_GT: return check_comparison(ctx, node, ">", 0);
        case AST_GE: return check_comparison(ctx, node, ">=", 0);

        case AST_ARITHMETIC_NEGATION: {
            Type *t = check_expr(ctx, node->left);
            if (t == ctx->t_error) return set_node_type(node, ctx->t_error);
            if (t->kind != TYPE_INT && t->kind != TYPE_FLOAT) {
                semantic_error(ctx, node->pos, "unary '-' invalid for type '%s'", type_to_string(t));
                return set_node_type(node, ctx->t_error);
            }
            return set_node_type(node, t);
        }

        case AST_BOOLEAN_NEGATION: {
            Type *t = check_expr(ctx, node->left);
            if (t == ctx->t_error) return set_node_type(node, ctx->t_error);
            if (t->kind != TYPE_BOOL) {
                semantic_error(ctx, node->pos, "unary '!' requires bool, got '%s'", type_to_string(t));
                return set_node_type(node, ctx->t_error);
            }
            return set_node_type(node, ctx->t_bool);
        }

        case AST_BITWISE_NEGATION: {
            Type *t = check_expr(ctx, node->left);
            if (t == ctx->t_error) return set_node_type(node, ctx->t_error);
            if (t->kind != TYPE_INT) {
                semantic_error(ctx, node->pos, "unary '~' requires int, got '%s'", type_to_string(t));
                return set_node_type(node, ctx->t_error);
            }
            return set_node_type(node, ctx->t_int);
        }

        case AST_FUNC_CALL:
            return check_func_call(ctx, node);

        case AST_ARRAY_INITIALIZATION: {
            AstNode *elem = node->left;
            if (!elem) {
                semantic_error(ctx, node->pos, "empty array literal cannot infer element type");
                return set_node_type(node, ctx->t_error);
            }
            Type *elem_type = NULL;
            int count = 0;
            for (AstNode *e = elem; e; e = e->next) {
                Type *et = check_expr(ctx, e);
                if (et == ctx->t_error) return set_node_type(node, ctx->t_error);
                if (!elem_type) {
                    elem_type = et;
                } else if (!type_equals(elem_type, et)) {
                    if (elem_type->kind == TYPE_INT && et->kind == TYPE_FLOAT) {
                        elem_type = ctx->t_float;
                    } else if (elem_type->kind == TYPE_FLOAT && et->kind == TYPE_INT) {
                        /* keep float */
                    } else {
                        semantic_error(ctx, e->pos, "inconsistent element type '%s' in array literal (expected '%s')",
                                       type_to_string(et), type_to_string(elem_type));
                        return set_node_type(node, ctx->t_error);
                    }
                }
                ++count;
            }
            if (elem_type->kind == TYPE_FLOAT) {
                for (AstNode *e = elem; e; e = e->next) {
                    if (e->inferred_type->kind == TYPE_INT) e->cast_to = ctx->t_float;
                }
            }
            return set_node_type(node, make_array_type(ctx, elem_type, count));
        }

        case AST_ARRAY_ACCESS: {
            Type *arr_t = check_expr(ctx, node->left);
            Type *idx_t = check_expr(ctx, node->right);
            if (arr_t == ctx->t_error || idx_t == ctx->t_error) {
                return set_node_type(node, ctx->t_error);
            }
            if (idx_t->kind != TYPE_INT) {
                semantic_error(ctx, node->right->pos, "array index must be int, got '%s'",
                               type_to_string(idx_t));
                return set_node_type(node, ctx->t_error);
            }
            if (arr_t->kind == TYPE_ARRAY) {
                if (arr_t->array_len >= 0 && node->right->kind == AST_INT) {
                    long idx = node->right->int_value;
                    if (idx < 0 || idx >= arr_t->array_len) {
                        semantic_error(ctx, node->right->pos,
                                       "array index %ld out of bounds for array of length %d",
                                       idx, arr_t->array_len);
                        return set_node_type(node, ctx->t_error);
                    }
                }
                return set_node_type(node, arr_t->elem_type);
            }
            if (arr_t->kind == TYPE_STRING) {
                return set_node_type(node, ctx->t_char);
            }
            semantic_error(ctx, node->pos, "cannot index into type '%s'", type_to_string(arr_t));
            return set_node_type(node, ctx->t_error);
        }

        case AST_STRUCT_INITIALIZATION: {
            const char *sname = node->left->name;
            Symbol *sym = lookup_symbol(ctx, sname);
            if (!sym || sym->kind != SYM_STRUCT) {
                semantic_error(ctx, node->pos, "unknown struct '%s'", sname);
                return set_node_type(node, ctx->t_error);
            }
            StructField *f = sym->type->fields;
            AstNode *v = node->right;
            while (f && v) {
                Type *vt = check_expr(ctx, v);
                if (vt == ctx->t_error) return set_node_type(node, ctx->t_error);
                if (!is_implicitly_convertible(vt, f->type)) {
                    semantic_error(ctx, v->pos, "field '%s' of struct '%s' expects '%s', got '%s'",
                                   f->name, sname, type_to_string(f->type), type_to_string(vt));
                    return set_node_type(node, ctx->t_error);
                }
                if (vt->kind == TYPE_INT && f->type->kind == TYPE_FLOAT) {
                    v->cast_to = ctx->t_float;
                }
                f = f->next;
                v = v->next;
            }
            if (f || v) {
                semantic_error(ctx, node->pos, "wrong number of initializers for struct '%s'", sname);
                return set_node_type(node, ctx->t_error);
            }
            node->binding = sym;
            return set_node_type(node, sym->type);
        }

        case AST_ATTRIBUTE_ACCESS: {
            Type *obj_t = check_expr(ctx, node->left);
            if (obj_t == ctx->t_error) return set_node_type(node, ctx->t_error);
            if (obj_t->kind != TYPE_STRUCT) {
                semantic_error(ctx, node->pos, "cannot access field '%s' on non-struct type '%s'",
                               node->right->name, type_to_string(obj_t));
                return set_node_type(node, ctx->t_error);
            }
            for (StructField *f = obj_t->fields; f; f = f->next) {
                if (strcmp(f->name, node->right->name) == 0) {
                    return set_node_type(node, f->type);
                }
            }
            semantic_error(ctx, node->pos, "struct '%s' has no field '%s'",
                           obj_t->struct_name, node->right->name);
            return set_node_type(node, ctx->t_error);
        }

        default:
            semantic_error(ctx, node->pos, "unsupported expression kind");
            return set_node_type(node, ctx->t_error);
    }
}

static void check_var_or_const_init(SemanticContext *ctx, AstNode *node, SymbolKind kind, int explicit_type) {
    AstNode *id_node = explicit_type ? node->left->right : node->left;
    AstNode *type_node = explicit_type ? node->left->left : NULL;
    AstNode *init_expr = node->right;

    if (lookup_in_scope(ctx->current, id_node->name)) {
        semantic_error(ctx, id_node->pos, "redeclaration of '%s' in the same scope", id_node->name);
        return;
    }

    Type *init_t = check_expr(ctx, init_expr);
    Type *var_t = NULL;

    if (explicit_type) {
        var_t = resolve_type_ast(ctx, type_node);
        if (var_t->kind == TYPE_VOID) {
            semantic_error(ctx, type_node->pos, "variable '%s' cannot have type 'void'", id_node->name);
            var_t = ctx->t_error;
        } else if (init_t != ctx->t_error && var_t != ctx->t_error) {
            if (!is_implicitly_convertible(init_t, var_t)) {
                semantic_error(ctx, node->pos, "cannot initialize '%s' of type '%s' with '%s'",
                               id_node->name, type_to_string(var_t), type_to_string(init_t));
            } else if (init_t->kind == TYPE_INT && var_t->kind == TYPE_FLOAT) {
                init_expr->cast_to = ctx->t_float;
            }
        }
    } else {
        if (init_t->kind == TYPE_VOID || init_t->kind == TYPE_NULL) {
            semantic_error(ctx, node->pos, "cannot infer type for '%s' from '%s'",
                           id_node->name, type_to_string(init_t));
            var_t = ctx->t_error;
        } else {
            var_t = init_t;
        }
    }

    Symbol *sym = add_symbol(ctx, kind, id_node->name, var_t, id_node->pos);
    id_node->binding = sym;
    id_node->inferred_type = var_t;
    node->binding = sym;
    node->inferred_type = var_t;
}

static void check_assignment(SemanticContext *ctx, AstNode *node) {
    AstNode *lhs = node->left;

    /* Element or field assignment: a[i] = v or p.x = v */
    if (lhs->kind == AST_ARRAY_ACCESS || lhs->kind == AST_ATTRIBUTE_ACCESS) {
        Type *lt = check_expr(ctx, lhs);
        Type *rt = check_expr(ctx, node->right);
        if (lhs->left && lhs->left->kind == AST_ID && lhs->left->binding &&
            lhs->left->binding->kind == SYM_CONST) {
            semantic_error(ctx, lhs->left->pos, "cannot modify constant '%s'", lhs->left->name);
            return;
        }
        if (lhs->kind == AST_ARRAY_ACCESS && lhs->left && lhs->left->inferred_type &&
            lhs->left->inferred_type->kind == TYPE_STRING) {
            semantic_error(ctx, lhs->pos, "strings are immutable and cannot be assigned by index");
            return;
        }
        if (lt == ctx->t_error || rt == ctx->t_error) return;
        if (!is_implicitly_convertible(rt, lt)) {
            semantic_error(ctx, node->pos, "cannot assign '%s' to '%s'",
                           type_to_string(rt), type_to_string(lt));
        } else if (rt->kind == TYPE_INT && lt->kind == TYPE_FLOAT) {
            node->right->cast_to = ctx->t_float;
        }
        return;
    }

    AstNode *id_node = lhs;
    Symbol *sym = lookup_symbol(ctx, id_node->name);
    if (!sym) {
        semantic_error(ctx, id_node->pos, "undeclared variable '%s'", id_node->name);
        if (node->right) check_expr(ctx, node->right);
        return;
    }
    if (sym->kind == SYM_CONST) {
        semantic_error(ctx, id_node->pos, "cannot assign to constant '%s'", id_node->name);
        return;
    }
    if (sym->kind == SYM_FUNC || sym->kind == SYM_STRUCT) {
        semantic_error(ctx, id_node->pos, "'%s' is not assignable", id_node->name);
        return;
    }
    if (!sym->is_global && !sym->is_builtin && ctx->current_function &&
        sym->depth <= ctx->current_function->depth) {
        semantic_error(ctx, id_node->pos,
                       "nested function '%s' cannot modify local variable '%s' from enclosing scope",
                       ctx->current_function->name, id_node->name);
        return;
    }
    id_node->binding = sym;
    id_node->inferred_type = sym->type;
    node->binding = sym;

    if (node->kind == AST_INCREMENT || node->kind == AST_DECREMENT) {
        if (sym->type->kind != TYPE_INT && sym->type->kind != TYPE_ERROR) {
            semantic_error(ctx, node->pos, "'++/--' requires int variable, got '%s'",
                           type_to_string(sym->type));
        }
        return;
    }

    Type *rt = check_expr(ctx, node->right);
    if (sym->type == ctx->t_error || rt == ctx->t_error) return;

    if (node->kind == AST_ASSIGN) {
        if (!is_implicitly_convertible(rt, sym->type)) {
            semantic_error(ctx, node->pos, "cannot assign '%s' to '%s' of type '%s'",
                           type_to_string(rt), id_node->name, type_to_string(sym->type));
        } else if (rt->kind == TYPE_INT && sym->type->kind == TYPE_FLOAT) {
            node->right->cast_to = ctx->t_float;
        }
        return;
    }

    if (node->kind == AST_PLUS_ASSIGN || node->kind == AST_MINUS_ASSIGN ||
        node->kind == AST_STAR_ASSIGN || node->kind == AST_SLASH_ASSIGN) {
        if (sym->type->kind == TYPE_INT && rt->kind == TYPE_INT) return;
        if (sym->type->kind == TYPE_FLOAT && (rt->kind == TYPE_FLOAT || rt->kind == TYPE_INT)) {
            if (rt->kind == TYPE_INT) node->right->cast_to = ctx->t_float;
            return;
        }
        semantic_error(ctx, node->pos, "compound arithmetic assignment invalid for '%s' and '%s'",
                       type_to_string(sym->type), type_to_string(rt));
        return;
    }

    if (sym->type->kind != TYPE_INT || rt->kind != TYPE_INT) {
        semantic_error(ctx, node->pos, "compound bitwise/mod assignment requires int operands, got '%s' and '%s'",
                       type_to_string(sym->type), type_to_string(rt));
    }
}

/* Pass 1 helper: pre-register struct name */
static void preregister_struct(SemanticContext *ctx, AstNode *node) {
    const char *sname = node->left->name;
    if (lookup_in_scope(ctx->current, sname)) {
        semantic_error(ctx, node->pos, "redeclaration of '%s'", sname);
        return;
    }
    Type *st = alloc_type(ctx, TYPE_STRUCT);
    st->struct_name = xstrdup(sname);
    Symbol *sym = add_symbol(ctx, SYM_STRUCT, sname, st, node->pos);
    node->binding = sym;
}

/* Pass 1 helper: resolve struct fields after all struct names in scope are registered */
static void resolve_struct_fields(SemanticContext *ctx, AstNode *node) {
    Symbol *sym = node->binding;
    if (!sym || sym->kind != SYM_STRUCT) return;
    const char *sname = sym->name;
    Type *st = sym->type;

    StructField *head = NULL, *tail = NULL;
    int offset = 0;
    for (AstNode *f = node->right; f; f = f->next) {
        AstNode *type_node = f->left;
        const char *fname = f->right->name;
        for (StructField *existing = head; existing; existing = existing->next) {
            if (strcmp(existing->name, fname) == 0) {
                semantic_error(ctx, f->pos, "duplicate field '%s' in struct '%s'", fname, sname);
            }
        }
        Type *ft = resolve_type_ast(ctx, type_node);
        if (ft->kind == TYPE_VOID) {
            semantic_error(ctx, type_node->pos, "struct field '%s' cannot have type 'void'", fname);
            ft = ctx->t_error;
        }
        StructField *sf = xcalloc(1, sizeof *sf);
        sf->name = xstrdup(fname);
        sf->type = ft;
        sf->offset = offset;
        offset += 4;
        if (!head) head = sf; else tail->next = sf;
        tail = sf;
    }
    st->fields = head;
}

/* Pass 1 helper: pre-register function signature for mutual recursion */
static void preregister_func(SemanticContext *ctx, AstNode *node) {
    AstNode *header = node->left;
    AstNode *ret_type_node = header->left;
    AstNode *name_params = header->right;
    AstNode *fname_node = name_params->left;
    AstNode *params_ast = name_params->right;

    const char *fname = fname_node->name;
    Type *ret_type = resolve_type_ast(ctx, ret_type_node);

    ParamInfo *p_head = NULL, *p_tail = NULL;
    int param_count = 0;
    for (AstNode *p = params_ast; p; p = p->next) {
        Type *pt = resolve_type_ast(ctx, p->left);
        if (pt->kind == TYPE_VOID) {
            semantic_error(ctx, p->left->pos, "parameter '%s' cannot have type 'void'", p->right->name);
            pt = ctx->t_error;
        }
        ParamInfo *pi = xcalloc(1, sizeof *pi);
        pi->name = xstrdup(p->right->name);
        pi->type = pt;
        if (!p_head) p_head = pi; else p_tail->next = pi;
        p_tail = pi;
        ++param_count;
    }

    for (Symbol *existing = ctx->current->symbols; existing; existing = existing->next) {
        if (strcmp(existing->name, fname) != 0) continue;
        if (existing->kind != SYM_FUNC) {
            semantic_error(ctx, fname_node->pos, "'%s' already declared as non-function", fname);
            return;
        }
        if (signatures_equal(existing->params, p_head)) {
            semantic_error(ctx, fname_node->pos,
                           "redefinition of function '%s' with identical signature", fname);
            return;
        }
    }

    Symbol *fsym = add_symbol(ctx, SYM_FUNC, fname, ret_type, fname_node->pos);
    fsym->params = p_head;
    fsym->param_count = param_count;
    node->binding = fsym;
    fname_node->binding = fsym;
}

/* Pass 2: check function body and return paths */
static void check_func_body(SemanticContext *ctx, AstNode *node) {
    Symbol *fsym = node->binding;
    if (!fsym || fsym->kind != SYM_FUNC) return;

    AstNode *params_ast = node->left->right->right;
    AstNode *fname_node = node->left->right->left;
    AstNode *body = node->right;

    Symbol *prev_func = ctx->current_function;
    ctx->current_function = fsym;
    push_scope(ctx);

    ParamInfo *pi = fsym->params;
    AstNode *pa = params_ast;
    while (pi && pa) {
        if (lookup_in_scope(ctx->current, pi->name)) {
            semantic_error(ctx, pa->right->pos, "duplicate parameter name '%s'", pi->name);
        } else {
            Symbol *psym = add_symbol(ctx, SYM_PARAM, pi->name, pi->type, pa->right->pos);
            pi->symbol = psym;
            pa->right->binding = psym;
            pa->binding = psym;
        }
        pi = pi->next;
        pa = pa->next;
    }

    check_stmt_list(ctx, body->left);

    if (fsym->type && fsym->type->kind != TYPE_VOID && fsym->type->kind != TYPE_ERROR &&
        !stmt_list_always_returns(body->left)) {
        semantic_error(ctx, fname_node->pos,
                       "non-void function '%s' may reach end without returning a value of type '%s'",
                       fsym->name, type_to_string(fsym->type));
    }

    pop_scope(ctx);
    ctx->current_function = prev_func;
}

static int eval_const_int(const AstNode *expr, long *out) {
    if (!expr) return 0;
    switch (expr->kind) {
        case AST_INT:
            *out = expr->int_value;
            return 1;
        case AST_CHAR:
            *out = (unsigned char)expr->char_value;
            return 1;
        case AST_ARITHMETIC_NEGATION:
            if (expr->left && expr->left->kind == AST_INT) {
                *out = -expr->left->int_value;
                return 1;
            }
            return 0;
        case AST_ID:
            if (strcmp(expr->name, "true") == 0)  { *out = 1; return 1; }
            if (strcmp(expr->name, "false") == 0) { *out = 0; return 1; }
            return 0;
        default:
            return 0;
    }
}

static void check_stmt(SemanticContext *ctx, AstNode *node) {
    if (!node) return;

    switch (node->kind) {
        case AST_DECLARATION: {
            AstNode *type_node = node->left;
            AstNode *id_node = node->right;
            if (lookup_in_scope(ctx->current, id_node->name)) {
                semantic_error(ctx, id_node->pos, "redeclaration of '%s' in the same scope", id_node->name);
                break;
            }
            Type *t = resolve_type_ast(ctx, type_node);
            if (t->kind == TYPE_VOID) {
                semantic_error(ctx, type_node->pos, "variable '%s' cannot have type 'void'", id_node->name);
                t = ctx->t_error;
            }
            Symbol *sym = add_symbol(ctx, SYM_VAR, id_node->name, t, id_node->pos);
            id_node->binding = sym;
            node->binding = sym;
            node->inferred_type = t;
            break;
        }

        case AST_VAR_INIT_TYPED:      check_var_or_const_init(ctx, node, SYM_VAR, 1); break;
        case AST_VAR_INIT_IMPLICIT:   check_var_or_const_init(ctx, node, SYM_VAR, 0); break;
        case AST_CONST_INIT_TYPED:    check_var_or_const_init(ctx, node, SYM_CONST, 1); break;
        case AST_CONST_INIT_IMPLICIT: check_var_or_const_init(ctx, node, SYM_CONST, 0); break;

        case AST_ASSIGN:
        case AST_PLUS_ASSIGN:
        case AST_MINUS_ASSIGN:
        case AST_STAR_ASSIGN:
        case AST_SLASH_ASSIGN:
        case AST_MOD_ASSIGN:
        case AST_AND_ASSIGN:
        case AST_OR_ASSIGN:
        case AST_XOR_ASSIGN:
        case AST_SLL_ASSIGN:
        case AST_SRL_ASSIGN:
        case AST_SRA_ASSIGN:
        case AST_CLEAR_ASSIGN:
        case AST_INCREMENT:
        case AST_DECREMENT:
            check_assignment(ctx, node);
            break;

        case AST_STRUCT_DECLARATION:
            /* Handled in Pass 1 */
            break;

        case AST_FUNC_DECL:
            check_func_body(ctx, node);
            break;

        case AST_FUNC_CALL:
            check_func_call(ctx, node);
            break;

        case AST_EXPRESSION:
            check_expr(ctx, node->left);
            break;

        case AST_BLOCK:
            push_scope(ctx);
            check_stmt_list(ctx, node->left);
            pop_scope(ctx);
            break;

        case AST_IF_STATEMENT: {
            AstNode *first_if = node->left;
            if (first_if) {
                Type *ct = check_expr(ctx, first_if->left);
                if (ct != ctx->t_error && ct->kind != TYPE_BOOL) {
                    semantic_error(ctx, first_if->left->pos, "if condition must be bool, got '%s'",
                                   type_to_string(ct));
                }
                check_stmt(ctx, first_if->right);
            }
            for (AstNode *branch = node->right; branch; branch = branch->next) {
                if (branch->kind == AST_RAW_IF) {
                    Type *ct = check_expr(ctx, branch->left);
                    if (ct != ctx->t_error && ct->kind != TYPE_BOOL) {
                        semantic_error(ctx, branch->left->pos, "else-if condition must be bool, got '%s'",
                                       type_to_string(ct));
                    }
                    check_stmt(ctx, branch->right);
                } else if (branch->kind == AST_ELSE_BLOCK) {
                    check_stmt(ctx, branch->left);
                }
            }
            break;
        }

        case AST_SWITCH: {
            AstNode *scrutinee = node->left;
            Type *sw_t = check_expr(ctx, scrutinee);
            if (sw_t != ctx->t_error && sw_t->kind != TYPE_INT &&
                sw_t->kind != TYPE_CHAR && sw_t->kind != TYPE_BOOL) {
                semantic_error(ctx, scrutinee->pos, "switch expression must be int, char, or bool, got '%s'",
                               type_to_string(sw_t));
            }
            long seen_vals[256];
            int seen_count = 0;
            ++ctx->switch_depth;
            for (AstNode *c = node->right; c; c = c->next) {
                if (c->kind == AST_SWITCH_CASE) {
                    Type *ct = check_expr(ctx, c->left);
                    if (sw_t != ctx->t_error && ct != ctx->t_error && !type_equals(sw_t, ct)) {
                        semantic_error(ctx, c->left->pos, "case type '%s' does not match switch type '%s'",
                                       type_to_string(ct), type_to_string(sw_t));
                    }
                    long cval = 0;
                    if (!eval_const_int(c->left, &cval)) {
                        semantic_error(ctx, c->left->pos, "case label must be a constant expression");
                    } else {
                        int dup = 0;
                        for (int k = 0; k < seen_count; ++k) {
                            if (seen_vals[k] == cval) { dup = 1; break; }
                        }
                        if (dup) {
                            semantic_error(ctx, c->left->pos, "duplicate case value '%ld' in switch", cval);
                        } else if (seen_count < 256) {
                            seen_vals[seen_count++] = cval;
                        }
                    }
                    check_stmt_list(ctx, c->right);
                } else if (c->kind == AST_SWITCH_DEFAULT) {
                    check_stmt_list(ctx, c->left);
                }
            }
            --ctx->switch_depth;
            break;
        }

        case AST_FOR: {
            AstNode *args = node->left;
            AstNode *triplet = args->left;
            AstNode *init = triplet->left;
            AstNode *cond = triplet->right;
            AstNode *update = args->right;

            push_scope(ctx);
            if (init) check_stmt(ctx, init);
            if (cond) {
                Type *ct = check_expr(ctx, cond);
                if (ct != ctx->t_error && ct->kind != TYPE_BOOL) {
                    semantic_error(ctx, cond->pos, "for condition must be bool, got '%s'",
                                   type_to_string(ct));
                }
            }
            if (update) check_stmt(ctx, update);
            ++ctx->loop_depth;
            check_stmt_list(ctx, node->right->left);
            --ctx->loop_depth;
            pop_scope(ctx);
            break;
        }

        case AST_WHILE: {
            Type *ct = check_expr(ctx, node->left);
            if (ct != ctx->t_error && ct->kind != TYPE_BOOL) {
                semantic_error(ctx, node->left->pos, "while condition must be bool, got '%s'",
                               type_to_string(ct));
            }
            ++ctx->loop_depth;
            check_stmt(ctx, node->right);
            --ctx->loop_depth;
            break;
        }

        case AST_DO_WHILE: {
            ++ctx->loop_depth;
            check_stmt(ctx, node->left);
            --ctx->loop_depth;
            Type *ct = check_expr(ctx, node->right);
            if (ct != ctx->t_error && ct->kind != TYPE_BOOL) {
                semantic_error(ctx, node->right->pos, "do-while condition must be bool, got '%s'",
                               type_to_string(ct));
            }
            break;
        }

        case AST_RETURN: {
            if (!ctx->current_function) {
                semantic_error(ctx, node->pos, "'return' outside of function");
                if (node->left) check_expr(ctx, node->left);
                break;
            }
            Type *rt = check_expr(ctx, node->left);
            Type *expected = ctx->current_function->type;
            if (rt != ctx->t_error && expected != ctx->t_error) {
                if (!is_implicitly_convertible(rt, expected)) {
                    semantic_error(ctx, node->pos, "return type '%s' incompatible with function '%s' return type '%s'",
                                   type_to_string(rt), ctx->current_function->name, type_to_string(expected));
                } else if (rt->kind == TYPE_INT && expected->kind == TYPE_FLOAT) {
                    node->left->cast_to = ctx->t_float;
                }
            }
            break;
        }

        case AST_BREAK:
            if (ctx->loop_depth == 0 && ctx->switch_depth == 0) {
                semantic_error(ctx, node->pos, "'break' outside of loop or switch");
            }
            break;

        case AST_CONTINUE:
            if (ctx->loop_depth == 0) {
                semantic_error(ctx, node->pos, "'continue' outside of loop");
            }
            break;

        default:
            break;
    }
}

static void check_stmt_list(SemanticContext *ctx, AstNode *list) {
    /* Pass 1: register structs and function signatures in this scope */
    for (AstNode *s = list; s; s = s->next) {
        if (s->kind == AST_STRUCT_DECLARATION) preregister_struct(ctx, s);
    }
    for (AstNode *s = list; s; s = s->next) {
        if (s->kind == AST_STRUCT_DECLARATION) resolve_struct_fields(ctx, s);
    }
    for (AstNode *s = list; s; s = s->next) {
        if (s->kind == AST_FUNC_DECL) preregister_func(ctx, s);
    }
    /* Pass 2: check all statements and function bodies */
    for (AstNode *s = list; s; s = s->next) {
        check_stmt(ctx, s);
    }
}

int semantic_check_program(SemanticContext *ctx, AstNode *program) {
    if (!program || program->kind != AST_PROGRAM) return 1;
    check_stmt_list(ctx, program->left);
    return ctx->error_count == 0 ? 0 : 1;
}

void semantic_context_destroy(SemanticContext *ctx) {
    Scope *s = ctx->all_scopes;
    while (s) {
        Scope *next_s = s->next_allocated;
        Symbol *sym = s->symbols;
        while (sym) {
            Symbol *next_sym = sym->next;
            ParamInfo *p = sym->params;
            while (p) {
                ParamInfo *next_p = p->next;
                free(p->name);
                free(p);
                p = next_p;
            }
            free(sym->name);
            free(sym);
            sym = next_sym;
        }
        free(s);
        s = next_s;
    }

    Type *t = ctx->all_types;
    while (t) {
        Type *next_t = t->next_alloc;
        StructField *f = t->fields;
        while (f) {
            StructField *next_f = f->next;
            free(f->name);
            free(f);
            f = next_f;
        }
        free(t->struct_name);
        free(t);
        t = next_t;
    }
    memset(ctx, 0, sizeof *ctx);
}
