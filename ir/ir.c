#include "ir.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Internal Helpers & Loop Label Stack
 * ========================================================================= */

typedef struct LoopTarget {
    unsigned break_label;
    unsigned continue_label;
    struct LoopTarget *prev;
} LoopTarget;

typedef struct IRBuilder {
    IRProgram *ir;
    LoopTarget *loop_stack;
    int in_function;
} IRBuilder;

static void *xcalloc(size_t n, size_t size) {
    void *p = calloc(n, size);
    if (!p) {
        fputs("Fatal error: out of memory in IR generator.\n", stderr);
        exit(EXIT_FAILURE);
    }
    return p;
}

static Operand op_none(void) {
    return (Operand){ .kind = OPERAND_NONE };
}

static Operand op_int(long val, TypeKind tk) {
    return (Operand){ .kind = OPERAND_CONST_INT, .type_kind = tk, .int_val = val };
}

static Operand op_float(double val) {
    return (Operand){ .kind = OPERAND_CONST_FLOAT, .type_kind = TYPE_FLOAT, .float_val = val };
}

static Operand op_label(unsigned label_id) {
    return (Operand){ .kind = OPERAND_LABEL, .id = label_id };
}

static Operand op_symbol(const Symbol *sym) {
    return (Operand){
        .kind = OPERAND_SYMBOL,
        .type_kind = sym->type ? sym->type->kind : TYPE_INT,
        .id = sym->id,
        .sym = sym
    };
}

static Operand op_func(const Symbol *sym) {
    return (Operand){
        .kind = OPERAND_FUNC,
        .type_kind = sym->type ? sym->type->kind : TYPE_VOID,
        .id = sym->id,
        .sym = sym
    };
}

static Operand fresh_temp(IRProgram *ir, TypeKind tk) {
    return (Operand){
        .kind = OPERAND_TEMP,
        .type_kind = tk,
        .id = ir->next_temp++
    };
}

static unsigned fresh_label(IRProgram *ir) {
    return ir->next_label++;
}

static Operand intern_string(IRProgram *ir, const char *str) {
    for (StringLiteral *s = ir->strings; s; s = s->next) {
        if (strcmp(s->value, str) == 0) {
            return (Operand){ .kind = OPERAND_CONST_STR, .type_kind = TYPE_STRING, .id = s->id };
        }
    }
    StringLiteral *lit = xcalloc(1, sizeof *lit);
    lit->id = ir->next_string++;
    lit->value = xcalloc(strlen(str) + 1, 1);
    strcpy(lit->value, str);
    if (!ir->strings) ir->strings = lit; else ir->strings_tail->next = lit;
    ir->strings_tail = lit;
    return (Operand){ .kind = OPERAND_CONST_STR, .type_kind = TYPE_STRING, .id = lit->id };
}

static void emit(IRProgram *ir, IROp op, Operand op1, Operand op2, Operand res, SourcePos pos) {
    IRInstr *ins = xcalloc(1, sizeof *ins);
    ins->op = op;
    ins->op1 = op1;
    ins->op2 = op2;
    ins->result = res;
    ins->pos = pos;
    if (!ir->tail) ir->head = ins; else ir->tail->next = ins;
    ir->tail = ins;
}

static void push_loop(IRBuilder *b, unsigned break_lbl, unsigned cont_lbl) {
    LoopTarget *lt = xcalloc(1, sizeof *lt);
    lt->break_label = break_lbl;
    lt->continue_label = cont_lbl;
    lt->prev = b->loop_stack;
    b->loop_stack = lt;
}

static void pop_loop(IRBuilder *b) {
    if (b->loop_stack) {
        LoopTarget *prev = b->loop_stack->prev;
        free(b->loop_stack);
        b->loop_stack = prev;
    }
}

static unsigned current_break_label(const IRBuilder *b) {
    return b->loop_stack ? b->loop_stack->break_label : 0;
}

static unsigned current_continue_label(const IRBuilder *b) {
    for (const LoopTarget *lt = b->loop_stack; lt; lt = lt->prev) {
        if (lt->continue_label != 0) return lt->continue_label;
    }
    return 0;
}

/* Emit a deep copy for value semantics (structs, arrays, strings) or scalar copy. */
static void emit_copy_value(IRBuilder *b, Operand src, const Type *type, Operand dst, SourcePos pos) {
    if (type && type->kind == TYPE_STRUCT) {
        int sz = struct_type_size(type);
        emit(b->ir, IR_COPY_STRUCT, src, op_int(sz, TYPE_INT), dst, pos);
    } else if (type && type->kind == TYPE_ARRAY) {
        emit(b->ir, IR_COPY_ARRAY, src, op_none(), dst, pos);
    } else if (type && type->kind == TYPE_STRING) {
        emit(b->ir, IR_COPY_STR, src, op_none(), dst, pos);
    } else {
        emit(b->ir, IR_COPY, src, op_none(), dst, pos);
    }
}

static Operand make_copy_if_composite(IRBuilder *b, Operand src, const Type *type, SourcePos pos) {
    if (type && (type->kind == TYPE_STRUCT || type->kind == TYPE_ARRAY || type->kind == TYPE_STRING)) {
        Operand tmp = fresh_temp(b->ir, type->kind);
        emit_copy_value(b, src, type, tmp, pos);
        return tmp;
    }
    return src;
}

/* =========================================================================
 * Expression & Statement Lowering
 * ========================================================================= */

static Operand gen_expr(IRBuilder *b, const AstNode *node);
static void gen_stmt(IRBuilder *b, const AstNode *node);
static void gen_stmt_list(IRBuilder *b, const AstNode *list);

static Operand apply_cast_if_needed(IRBuilder *b, const AstNode *node, Operand val) {
    if (node && node->cast_to && node->cast_to->kind == TYPE_FLOAT && val.type_kind == TYPE_INT) {
        Operand tmp = fresh_temp(b->ir, TYPE_FLOAT);
        emit(b->ir, IR_ITOF, val, op_none(), tmp, node->pos);
        return tmp;
    }
    return val;
}

static IROp ast_op_to_ir(NodeKind kind) {
    switch (kind) {
        case AST_ADDITION:               return IR_ADD;
        case AST_SUBTRACTION:            return IR_SUB;
        case AST_MUL:                    return IR_MUL;
        case AST_DIV:                    return IR_DIV;
        case AST_MOD:                    return IR_MOD;
        case AST_BITWISE_AND:            return IR_BAND;
        case AST_BITWISE_OR:             return IR_BOR;
        case AST_BITWISE_XOR:            return IR_BXOR;
        case AST_BIT_CLEAR:              return IR_BCLEAR;
        case AST_SHIFT_LIFT_LOGICAL:     return IR_SLL;
        case AST_SHIFT_RIGHT_LOGICAL:    return IR_SRL;
        case AST_SHIFT_RIGHT_ARITHMETIC: return IR_SRA;
        case AST_XOR:                    return IR_XOR;
        case AST_EQ:                     return IR_EQ;
        case AST_NE:                     return IR_NE;
        case AST_LT:                     return IR_LT;
        case AST_LE:                     return IR_LE;
        case AST_GT:                     return IR_GT;
        case AST_GE:                     return IR_GE;
        default:                         return IR_COPY;
    }
}

static Operand gen_func_call(IRBuilder *b, const AstNode *node) {
    const char *fname = node->left->name;
    const AstNode *args = node->right;

    if (strcmp(fname, "print") == 0) {
        for (const AstNode *a = args; a; a = a->next) {
            Operand v = gen_expr(b, a->left);
            emit(b->ir, IR_PRINT, v, op_none(), op_none(), a->pos);
        }
        return op_none();
    }

    if (strcmp(fname, "scan") == 0) {
        Operand tmp = fresh_temp(b->ir, TYPE_INT);
        emit(b->ir, IR_SCAN, op_none(), op_none(), tmp, node->pos);
        return apply_cast_if_needed(b, node, tmp);
    }

    if (strcmp(fname, "len") == 0) {
        Operand s = gen_expr(b, args->left);
        Operand tmp = fresh_temp(b->ir, TYPE_INT);
        emit(b->ir, IR_LEN, s, op_none(), tmp, node->pos);
        return apply_cast_if_needed(b, node, tmp);
    }

    int argc = 0;
    for (const AstNode *a = args; a; a = a->next) ++argc;

    Operand *arg_vals = argc > 0 ? xcalloc((size_t)argc, sizeof *arg_vals) : NULL;
    int idx = 0;
    for (const AstNode *a = args; a; a = a->next) {
        Operand v = gen_expr(b, a->left);
        /* Value semantics: pass composites by copy */
        arg_vals[idx++] = make_copy_if_composite(b, v, a->left->inferred_type, a->pos);
    }
    for (int i = 0; i < argc; ++i) {
        emit(b->ir, IR_PARAM, arg_vals[i], op_int(i, TYPE_INT), op_none(), node->pos);
    }
    free(arg_vals);

    const Symbol *fn = node->resolved_func;
    TypeKind ret_tk = fn && fn->type ? fn->type->kind : TYPE_VOID;
    Operand res = (ret_tk == TYPE_VOID) ? op_none() : fresh_temp(b->ir, ret_tk);
    emit(b->ir, IR_CALL, op_func(fn), op_int(argc, TYPE_INT), res, node->pos);
    return apply_cast_if_needed(b, node, res);
}

static Operand gen_expr_raw(IRBuilder *b, const AstNode *node) {
    if (!node) return op_none();

    switch (node->kind) {
        case AST_INT:
            return op_int(node->int_value, TYPE_INT);

        case AST_FLOAT:
            return op_float(node->float_value);

        case AST_CHAR:
            return op_int((unsigned char)node->char_value, TYPE_CHAR);

        case AST_STRING:
            return intern_string(b->ir, node->string_value);

        case AST_ID:
            if (strcmp(node->name, "true") == 0 && node->binding && node->binding->is_builtin) {
                return op_int(1, TYPE_BOOL);
            }
            if (strcmp(node->name, "false") == 0 && node->binding && node->binding->is_builtin) {
                return op_int(0, TYPE_BOOL);
            }
            if (strcmp(node->name, "null") == 0 && node->binding && node->binding->is_builtin) {
                return op_int(0, TYPE_NULL);
            }
            return op_symbol(node->binding);

        case AST_ARITHMETIC_NEGATION: {
            Operand v = gen_expr(b, node->left);
            Operand res = fresh_temp(b->ir, v.type_kind);
            emit(b->ir, IR_NEG, v, op_none(), res, node->pos);
            return res;
        }

        case AST_BOOLEAN_NEGATION: {
            Operand v = gen_expr(b, node->left);
            Operand res = fresh_temp(b->ir, TYPE_BOOL);
            emit(b->ir, IR_NOT, v, op_none(), res, node->pos);
            return res;
        }

        case AST_BITWISE_NEGATION: {
            Operand v = gen_expr(b, node->left);
            Operand res = fresh_temp(b->ir, TYPE_INT);
            emit(b->ir, IR_BNOT, v, op_none(), res, node->pos);
            return res;
        }

        /* Short-circuit && */
        case AST_AND: {
            unsigned end_lbl = fresh_label(b->ir);
            Operand res = fresh_temp(b->ir, TYPE_BOOL);
            emit(b->ir, IR_COPY, op_int(0, TYPE_BOOL), op_none(), res, node->pos);
            Operand l = gen_expr(b, node->left);
            emit(b->ir, IR_BRANCH_FALSE, l, op_none(), op_label(end_lbl), node->pos);
            Operand r = gen_expr(b, node->right);
            emit(b->ir, IR_BRANCH_FALSE, r, op_none(), op_label(end_lbl), node->pos);
            emit(b->ir, IR_COPY, op_int(1, TYPE_BOOL), op_none(), res, node->pos);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(end_lbl), node->pos);
            return res;
        }

        /* Short-circuit || */
        case AST_OR: {
            unsigned end_lbl = fresh_label(b->ir);
            Operand res = fresh_temp(b->ir, TYPE_BOOL);
            emit(b->ir, IR_COPY, op_int(1, TYPE_BOOL), op_none(), res, node->pos);
            Operand l = gen_expr(b, node->left);
            emit(b->ir, IR_BRANCH_TRUE, l, op_none(), op_label(end_lbl), node->pos);
            Operand r = gen_expr(b, node->right);
            emit(b->ir, IR_BRANCH_TRUE, r, op_none(), op_label(end_lbl), node->pos);
            emit(b->ir, IR_COPY, op_int(0, TYPE_BOOL), op_none(), res, node->pos);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(end_lbl), node->pos);
            return res;
        }

        case AST_ADDITION:
        case AST_SUBTRACTION:
        case AST_MUL:
        case AST_DIV:
        case AST_MOD:
        case AST_BITWISE_AND:
        case AST_BITWISE_OR:
        case AST_BITWISE_XOR:
        case AST_BIT_CLEAR:
        case AST_SHIFT_LIFT_LOGICAL:
        case AST_SHIFT_RIGHT_LOGICAL:
        case AST_SHIFT_RIGHT_ARITHMETIC:
        case AST_XOR:
        case AST_EQ:
        case AST_NE:
        case AST_LT:
        case AST_LE:
        case AST_GT:
        case AST_GE: {
            Operand l = gen_expr(b, node->left);
            Operand r = gen_expr(b, node->right);
            TypeKind res_tk = node->inferred_type ? node->inferred_type->kind : l.type_kind;
            Operand res = fresh_temp(b->ir, res_tk);
            emit(b->ir, ast_op_to_ir(node->kind), l, r, res, node->pos);
            return res;
        }

        case AST_FUNC_CALL:
            return gen_func_call(b, node);

        /* Array layout: word 0 = element count, words 1..count = elements */
        case AST_ARRAY_INITIALIZATION: {
            int count = 0;
            for (const AstNode *e = node->left; e; e = e->next) ++count;
            Operand base = fresh_temp(b->ir, TYPE_ARRAY);
            emit(b->ir, IR_ALLOC, op_int((count + 1) * 4, TYPE_INT), op_none(), base, node->pos);
            emit(b->ir, IR_STORE, base, op_int(0, TYPE_INT), op_int(count, TYPE_INT), node->pos);
            int idx = 0;
            for (const AstNode *e = node->left; e; e = e->next) {
                Operand val = gen_expr(b, e);
                emit(b->ir, IR_STORE, base, op_int((idx + 1) * 4, TYPE_INT), val, e->pos);
                ++idx;
            }
            return base;
        }

        case AST_ARRAY_ACCESS: {
            Operand base = gen_expr(b, node->left);
            Operand idx = gen_expr(b, node->right);
            Operand off = fresh_temp(b->ir, TYPE_INT);
            emit(b->ir, IR_MUL, idx, op_int(4, TYPE_INT), off, node->pos);
            Operand off_hdr = fresh_temp(b->ir, TYPE_INT);
            emit(b->ir, IR_ADD, off, op_int(4, TYPE_INT), off_hdr, node->pos);
            Operand addr = fresh_temp(b->ir, TYPE_INT);
            emit(b->ir, IR_ADD, base, off_hdr, addr, node->pos);
            TypeKind elem_tk = node->inferred_type ? node->inferred_type->kind : TYPE_INT;
            Operand res = fresh_temp(b->ir, elem_tk);
            emit(b->ir, IR_LOAD, addr, op_int(0, TYPE_INT), res, node->pos);
            return res;
        }

        case AST_STRUCT_INITIALIZATION: {
            int sz = struct_type_size(node->inferred_type);
            Operand base = fresh_temp(b->ir, TYPE_STRUCT);
            emit(b->ir, IR_ALLOC, op_int(sz, TYPE_INT), op_none(), base, node->pos);
            StructField *f = node->inferred_type ? node->inferred_type->fields : NULL;
            const AstNode *v = node->right;
            while (f && v) {
                Operand val = gen_expr(b, v);
                val = make_copy_if_composite(b, val, f->type, v->pos);
                emit(b->ir, IR_STORE, base, op_int(f->offset, TYPE_INT), val, v->pos);
                f = f->next;
                v = v->next;
            }
            return base;
        }

        case AST_ATTRIBUTE_ACCESS: {
            Operand base = gen_expr(b, node->left);
            int offset = 0;
            if (node->left->inferred_type && node->left->inferred_type->fields) {
                for (StructField *f = node->left->inferred_type->fields; f; f = f->next) {
                    if (strcmp(f->name, node->right->name) == 0) {
                        offset = f->offset;
                        break;
                    }
                }
            }
            TypeKind f_tk = node->inferred_type ? node->inferred_type->kind : TYPE_INT;
            Operand res = fresh_temp(b->ir, f_tk);
            emit(b->ir, IR_LOAD, base, op_int(offset, TYPE_INT), res, node->pos);
            return res;
        }

        default:
            return op_none();
    }
}

static Operand gen_expr(IRBuilder *b, const AstNode *node) {
    Operand val = gen_expr_raw(b, node);
    return apply_cast_if_needed(b, node, val);
}

static IROp compound_assign_op(NodeKind kind) {
    switch (kind) {
        case AST_PLUS_ASSIGN:  return IR_ADD;
        case AST_MINUS_ASSIGN: return IR_SUB;
        case AST_STAR_ASSIGN:  return IR_MUL;
        case AST_SLASH_ASSIGN: return IR_DIV;
        case AST_MOD_ASSIGN:   return IR_MOD;
        case AST_AND_ASSIGN:   return IR_BAND;
        case AST_OR_ASSIGN:    return IR_BOR;
        case AST_XOR_ASSIGN:   return IR_BXOR;
        case AST_SLL_ASSIGN:   return IR_SLL;
        case AST_SRL_ASSIGN:   return IR_SRL;
        case AST_SRA_ASSIGN:   return IR_SRA;
        case AST_CLEAR_ASSIGN: return IR_BCLEAR;
        default:               return IR_COPY;
    }
}

static void gen_stmt(IRBuilder *b, const AstNode *node) {
    if (!node) return;

    switch (node->kind) {
        case AST_DECLARATION:
            if (node->binding) {
                Operand dst = op_symbol(node->binding);
                if (node->binding->type && node->binding->type->kind == TYPE_STRUCT) {
                    int sz = struct_type_size(node->binding->type);
                    Operand tmp = fresh_temp(b->ir, TYPE_STRUCT);
                    emit(b->ir, IR_ALLOC, op_int(sz, TYPE_INT), op_none(), tmp, node->pos);
                    for (int off = 0; off < sz; off += 4) {
                        emit(b->ir, IR_STORE, tmp, op_int(off, TYPE_INT), op_int(0, TYPE_INT), node->pos);
                    }
                    emit(b->ir, IR_COPY, tmp, op_none(), dst, node->pos);
                } else {
                    Operand z = (dst.type_kind == TYPE_FLOAT) ? op_float(0.0) : op_int(0, dst.type_kind);
                    emit(b->ir, IR_COPY, z, op_none(), dst, node->pos);
                }
            }
            break;

        case AST_VAR_INIT_TYPED:
        case AST_VAR_INIT_IMPLICIT:
        case AST_CONST_INIT_TYPED:
        case AST_CONST_INIT_IMPLICIT: {
            Operand val = gen_expr(b, node->right);
            Operand dst = op_symbol(node->binding);
            emit_copy_value(b, val, node->binding->type, dst, node->pos);
            break;
        }

        case AST_ASSIGN: {
            const AstNode *lhs = node->left;
            if (lhs->kind == AST_ARRAY_ACCESS) {
                Operand base = gen_expr(b, lhs->left);
                Operand idx = gen_expr(b, lhs->right);
                Operand off = fresh_temp(b->ir, TYPE_INT);
                emit(b->ir, IR_MUL, idx, op_int(4, TYPE_INT), off, lhs->pos);
                Operand off_hdr = fresh_temp(b->ir, TYPE_INT);
                emit(b->ir, IR_ADD, off, op_int(4, TYPE_INT), off_hdr, lhs->pos);
                Operand addr = fresh_temp(b->ir, TYPE_INT);
                emit(b->ir, IR_ADD, base, off_hdr, addr, lhs->pos);
                Operand val = gen_expr(b, node->right);
                val = make_copy_if_composite(b, val, lhs->inferred_type, node->pos);
                emit(b->ir, IR_STORE, addr, op_int(0, TYPE_INT), val, node->pos);
            } else if (lhs->kind == AST_ATTRIBUTE_ACCESS) {
                Operand base = gen_expr(b, lhs->left);
                int offset = 0;
                if (lhs->left->inferred_type && lhs->left->inferred_type->fields) {
                    for (StructField *f = lhs->left->inferred_type->fields; f; f = f->next) {
                        if (strcmp(f->name, lhs->right->name) == 0) {
                            offset = f->offset;
                            break;
                        }
                    }
                }
                Operand val = gen_expr(b, node->right);
                val = make_copy_if_composite(b, val, lhs->inferred_type, node->pos);
                emit(b->ir, IR_STORE, base, op_int(offset, TYPE_INT), val, node->pos);
            } else {
                Operand val = gen_expr(b, node->right);
                Operand dst = op_symbol(node->binding);
                emit_copy_value(b, val, node->binding->type, dst, node->pos);
            }
            break;
        }

        case AST_INCREMENT:
        case AST_DECREMENT: {
            Operand dst = op_symbol(node->binding);
            Operand tmp = fresh_temp(b->ir, TYPE_INT);
            IROp op = (node->kind == AST_INCREMENT) ? IR_ADD : IR_SUB;
            emit(b->ir, op, dst, op_int(1, TYPE_INT), tmp, node->pos);
            emit(b->ir, IR_COPY, tmp, op_none(), dst, node->pos);
            break;
        }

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
        case AST_CLEAR_ASSIGN: {
            Operand dst = op_symbol(node->binding);
            Operand rhs = gen_expr(b, node->right);
            Operand tmp = fresh_temp(b->ir, dst.type_kind);
            emit(b->ir, compound_assign_op(node->kind), dst, rhs, tmp, node->pos);
            emit(b->ir, IR_COPY, tmp, op_none(), dst, node->pos);
            break;
        }

        case AST_FUNC_CALL:
            gen_func_call(b, node);
            break;

        case AST_EXPRESSION:
            gen_expr(b, node->left);
            break;

        case AST_BLOCK:
            gen_stmt_list(b, node->left);
            break;

        case AST_IF_STATEMENT: {
            unsigned end_lbl = fresh_label(b->ir);
            const AstNode *first = node->left;
            unsigned next_lbl = fresh_label(b->ir);

            Operand cond = gen_expr(b, first->left);
            emit(b->ir, IR_BRANCH_FALSE, cond, op_none(), op_label(next_lbl), first->pos);
            gen_stmt(b, first->right);
            emit(b->ir, IR_JUMP, op_none(), op_none(), op_label(end_lbl), first->pos);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(next_lbl), first->pos);

            for (const AstNode *br = node->right; br; br = br->next) {
                if (br->kind == AST_RAW_IF) {
                    unsigned br_next = fresh_label(b->ir);
                    Operand bc = gen_expr(b, br->left);
                    emit(b->ir, IR_BRANCH_FALSE, bc, op_none(), op_label(br_next), br->pos);
                    gen_stmt(b, br->right);
                    emit(b->ir, IR_JUMP, op_none(), op_none(), op_label(end_lbl), br->pos);
                    emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(br_next), br->pos);
                } else if (br->kind == AST_ELSE_BLOCK) {
                    gen_stmt(b, br->left);
                }
            }
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(end_lbl), node->pos);
            break;
        }

        case AST_SWITCH: {
            Operand sw_val = gen_expr(b, node->left);
            unsigned end_lbl = fresh_label(b->ir);
            push_loop(b, end_lbl, 0);

            int case_count = 0;
            for (const AstNode *c = node->right; c; c = c->next) ++case_count;
            unsigned *labels = case_count > 0 ? xcalloc((size_t)case_count, sizeof *labels) : NULL;
            for (int i = 0; i < case_count; ++i) labels[i] = fresh_label(b->ir);

            unsigned default_lbl = end_lbl;
            int idx = 0;
            for (const AstNode *c = node->right; c; c = c->next, ++idx) {
                if (c->kind == AST_SWITCH_CASE) {
                    Operand cv = gen_expr(b, c->left);
                    Operand cmp = fresh_temp(b->ir, TYPE_BOOL);
                    emit(b->ir, IR_EQ, sw_val, cv, cmp, c->pos);
                    emit(b->ir, IR_BRANCH_TRUE, cmp, op_none(), op_label(labels[idx]), c->pos);
                } else if (c->kind == AST_SWITCH_DEFAULT) {
                    default_lbl = labels[idx];
                }
            }
            emit(b->ir, IR_JUMP, op_none(), op_none(), op_label(default_lbl), node->pos);

            idx = 0;
            for (const AstNode *c = node->right; c; c = c->next, ++idx) {
                emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(labels[idx]), c->pos);
                if (c->kind == AST_SWITCH_CASE) {
                    gen_stmt_list(b, c->right);
                } else if (c->kind == AST_SWITCH_DEFAULT) {
                    gen_stmt_list(b, c->left);
                }
            }
            free(labels);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(end_lbl), node->pos);
            pop_loop(b);
            break;
        }

        case AST_WHILE: {
            unsigned cond_lbl = fresh_label(b->ir);
            unsigned end_lbl = fresh_label(b->ir);
            push_loop(b, end_lbl, cond_lbl);

            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(cond_lbl), node->pos);
            Operand cond = gen_expr(b, node->left);
            emit(b->ir, IR_BRANCH_FALSE, cond, op_none(), op_label(end_lbl), node->pos);
            gen_stmt(b, node->right);
            emit(b->ir, IR_JUMP, op_none(), op_none(), op_label(cond_lbl), node->pos);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(end_lbl), node->pos);

            pop_loop(b);
            break;
        }

        case AST_DO_WHILE: {
            unsigned body_lbl = fresh_label(b->ir);
            unsigned cond_lbl = fresh_label(b->ir);
            unsigned end_lbl = fresh_label(b->ir);
            push_loop(b, end_lbl, cond_lbl);

            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(body_lbl), node->pos);
            gen_stmt(b, node->left);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(cond_lbl), node->pos);
            Operand cond = gen_expr(b, node->right);
            emit(b->ir, IR_BRANCH_TRUE, cond, op_none(), op_label(body_lbl), node->pos);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(end_lbl), node->pos);

            pop_loop(b);
            break;
        }

        case AST_FOR: {
            const AstNode *args = node->left;
            const AstNode *triplet = args->left;
            const AstNode *init = triplet->left;
            const AstNode *cond = triplet->right;
            const AstNode *update = args->right;

            unsigned cond_lbl = fresh_label(b->ir);
            unsigned update_lbl = fresh_label(b->ir);
            unsigned end_lbl = fresh_label(b->ir);
            push_loop(b, end_lbl, update_lbl);

            if (init) gen_stmt(b, init);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(cond_lbl), node->pos);
            if (cond) {
                Operand cv = gen_expr(b, cond);
                emit(b->ir, IR_BRANCH_FALSE, cv, op_none(), op_label(end_lbl), cond->pos);
            }
            gen_stmt_list(b, node->right->left);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(update_lbl), node->pos);
            if (update) gen_stmt(b, update);
            emit(b->ir, IR_JUMP, op_none(), op_none(), op_label(cond_lbl), node->pos);
            emit(b->ir, IR_LABEL, op_none(), op_none(), op_label(end_lbl), node->pos);

            pop_loop(b);
            break;
        }

        case AST_BREAK: {
            unsigned lbl = current_break_label(b);
            if (lbl) emit(b->ir, IR_JUMP, op_none(), op_none(), op_label(lbl), node->pos);
            break;
        }

        case AST_CONTINUE: {
            unsigned lbl = current_continue_label(b);
            if (lbl) emit(b->ir, IR_JUMP, op_none(), op_none(), op_label(lbl), node->pos);
            break;
        }

        case AST_RETURN: {
            if (node->left) {
                Operand v = gen_expr(b, node->left);
                v = make_copy_if_composite(b, v, node->left->inferred_type, node->pos);
                emit(b->ir, IR_RETURN, v, op_none(), op_none(), node->pos);
            } else {
                emit(b->ir, IR_RETURN, op_none(), op_none(), op_none(), node->pos);
            }
            break;
        }

        case AST_FUNC_DECL:
        case AST_STRUCT_DECLARATION:
            break;

        default:
            break;
    }
}

static void gen_stmt_list(IRBuilder *b, const AstNode *list) {
    for (const AstNode *s = list; s; s = s->next) {
        gen_stmt(b, s);
    }
}

/* Recursively find and emit all function declarations (including nested ones). */
static void gen_functions_in_stmt(IRBuilder *b, const AstNode *s);

static void gen_functions_in_list(IRBuilder *b, const AstNode *list) {
    for (const AstNode *s = list; s; s = s->next) {
        gen_functions_in_stmt(b, s);
    }
}

static void gen_functions_in_stmt(IRBuilder *b, const AstNode *s) {
    if (!s) return;
    switch (s->kind) {
        case AST_FUNC_DECL:
            if (s->binding) {
                /* Emit any nested functions inside this function's body first or after */
                gen_functions_in_list(b, s->right->left);
                emit(b->ir, IR_FUNC_BEGIN, op_func(s->binding), op_none(), op_none(), s->pos);
                b->in_function = 1;
                gen_stmt_list(b, s->right->left);
                b->in_function = 0;
                emit(b->ir, IR_FUNC_END, op_func(s->binding), op_none(), op_none(), s->pos);
            }
            break;
        case AST_BLOCK:
            gen_functions_in_list(b, s->left);
            break;
        case AST_IF_STATEMENT:
            if (s->left) gen_functions_in_stmt(b, s->left->right);
            for (const AstNode *br = s->right; br; br = br->next) {
                if (br->kind == AST_RAW_IF) gen_functions_in_stmt(b, br->right);
                else if (br->kind == AST_ELSE_BLOCK) gen_functions_in_stmt(b, br->left);
            }
            break;
        case AST_FOR:
        case AST_WHILE:
            gen_functions_in_stmt(b, s->right);
            break;
        case AST_DO_WHILE:
            gen_functions_in_stmt(b, s->left);
            break;
        case AST_SWITCH:
            for (const AstNode *c = s->right; c; c = c->next) {
                if (c->kind == AST_SWITCH_CASE) gen_functions_in_list(b, c->right);
                else if (c->kind == AST_SWITCH_DEFAULT) gen_functions_in_list(b, c->left);
            }
            break;
        default:
            break;
    }
}

int ir_generate(const AstNode *program, IRProgram *ir) {
    if (!program || program->kind != AST_PROGRAM) return 1;
    memset(ir, 0, sizeof *ir);
    ir->next_temp = 1;
    ir->next_label = 1;
    ir->next_string = 1;

    IRBuilder builder = { .ir = ir, .loop_stack = NULL, .in_function = 0 };

    gen_stmt_list(&builder, program->left);
    gen_functions_in_list(&builder, program->left);
    return 0;
}

/* =========================================================================
 * Quadruple IR Printing & Cleanup
 * ========================================================================= */

static const char *ir_op_name(IROp op) {
    switch (op) {
        case IR_COPY:         return "COPY";
        case IR_COPY_STRUCT:  return "COPY_STRUCT";
        case IR_COPY_ARRAY:   return "COPY_ARRAY";
        case IR_COPY_STR:     return "COPY_STR";
        case IR_ITOF:         return "ITOF";
        case IR_NEG:          return "NEG";
        case IR_NOT:          return "NOT";
        case IR_BNOT:         return "BNOT";
        case IR_ADD:          return "ADD";
        case IR_SUB:          return "SUB";
        case IR_MUL:          return "MUL";
        case IR_DIV:          return "DIV";
        case IR_MOD:          return "MOD";
        case IR_BAND:         return "BAND";
        case IR_BOR:          return "BOR";
        case IR_BXOR:         return "BXOR";
        case IR_BCLEAR:       return "BCLEAR";
        case IR_SLL:          return "SLL";
        case IR_SRL:          return "SRL";
        case IR_SRA:          return "SRA";
        case IR_AND:          return "AND";
        case IR_OR:           return "OR";
        case IR_XOR:          return "XOR";
        case IR_EQ:           return "EQ";
        case IR_NE:           return "NE";
        case IR_LT:           return "LT";
        case IR_LE:           return "LE";
        case IR_GT:           return "GT";
        case IR_GE:           return "GE";
        case IR_LABEL:        return "LABEL";
        case IR_JUMP:         return "JUMP";
        case IR_BRANCH_FALSE: return "BR_FALSE";
        case IR_BRANCH_TRUE:  return "BR_TRUE";
        case IR_FUNC_BEGIN:   return "FUNC_BEGIN";
        case IR_FUNC_END:     return "FUNC_END";
        case IR_PARAM:        return "PARAM";
        case IR_CALL:         return "CALL";
        case IR_RETURN:       return "RETURN";
        case IR_PRINT:        return "PRINT";
        case IR_SCAN:         return "SCAN";
        case IR_LEN:          return "LEN";
        case IR_ALLOC:        return "ALLOC";
        case IR_LOAD:         return "LOAD";
        case IR_STORE:        return "STORE";
    }
    return "UNKNOWN";
}

static void print_operand(Operand o) {
    switch (o.kind) {
        case OPERAND_NONE:        printf("_"); break;
        case OPERAND_CONST_INT:   printf("%ld", o.int_val); break;
        case OPERAND_CONST_FLOAT: printf("%g", o.float_val); break;
        case OPERAND_CONST_STR:   printf("str#%u", o.id); break;
        case OPERAND_TEMP:        printf("t%u", o.id); break;
        case OPERAND_SYMBOL:      printf("%s#%u", o.sym ? o.sym->name : "sym", o.id); break;
        case OPERAND_LABEL:       printf("L%u", o.id); break;
        case OPERAND_FUNC:        printf("%s#%u", o.sym ? o.sym->name : "fn", o.id); break;
    }
}

void ir_dump(const IRProgram *ir) {
    puts("=== Quadruple IR (op, op1, op2, result) ===");
    for (const IRInstr *i = ir->head; i; i = i->next) {
        printf("  (%-11s, ", ir_op_name(i->op));
        print_operand(i->op1);
        printf(", ");
        print_operand(i->op2);
        printf(", ");
        print_operand(i->result);
        puts(")");
    }
}

void ir_free(IRProgram *ir) {
    IRInstr *i = ir->head;
    while (i) {
        IRInstr *next = i->next;
        free(i);
        i = next;
    }
    StringLiteral *s = ir->strings;
    while (s) {
        StringLiteral *next = s->next;
        free(s->value);
        free(s);
        s = next;
    }
    memset(ir, 0, sizeof *ir);
}
