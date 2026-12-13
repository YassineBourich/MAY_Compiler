#include "riscv.h"
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * Stack Slot & Constant Pool Management
 * ========================================================================= */

typedef struct SlotEntry {
    int is_temp;
    unsigned id;
    int offset;         /* Negative offset from s0 (fp) */
    struct SlotEntry *next;
} SlotEntry;

typedef struct FloatConst {
    unsigned id;
    double value;
    struct FloatConst *next;
} FloatConst;

typedef struct CodegenState {
    FILE *out;
    const IRProgram *ir;
    const SemanticContext *sem;
    SlotEntry *slots;
    int next_offset;
    FloatConst *floats;
    FloatConst *floats_tail;
    unsigned next_float_id;
    int needs_strlen;
    int needs_streq;
    int needs_copy_bytes;
    int needs_copy_array;
    int needs_strdup;
} CodegenState;

static void *xcalloc(size_t n, size_t size) {
    void *p = calloc(n, size);
    if (!p) {
        fputs("Fatal error: out of memory in RISC-V codegen.\n", stderr);
        exit(EXIT_FAILURE);
    }
    return p;
}

static void free_slots(CodegenState *cg) {
    SlotEntry *s = cg->slots;
    while (s) {
        SlotEntry *next = s->next;
        free(s);
        s = next;
    }
    cg->slots = NULL;
    cg->next_offset = -12;
}

static int get_slot_offset(CodegenState *cg, int is_temp, unsigned id) {
    for (SlotEntry *s = cg->slots; s; s = s->next) {
        if (s->is_temp == is_temp && s->id == id) return s->offset;
    }
    SlotEntry *s = xcalloc(1, sizeof *s);
    s->is_temp = is_temp;
    s->id = id;
    s->offset = cg->next_offset;
    cg->next_offset -= 4;
    s->next = cg->slots;
    cg->slots = s;
    return s->offset;
}

static unsigned intern_float(CodegenState *cg, double val) {
    for (FloatConst *f = cg->floats; f; f = f->next) {
        if (f->value == val) return f->id;
    }
    FloatConst *f = xcalloc(1, sizeof *f);
    f->id = ++cg->next_float_id;
    f->value = val;
    if (!cg->floats) cg->floats = f; else cg->floats_tail->next = f;
    cg->floats_tail = f;
    return f->id;
}

static void prescan_operand(CodegenState *cg, Operand o) {
    if (o.kind == OPERAND_TEMP) {
        get_slot_offset(cg, 1, o.id);
    } else if (o.kind == OPERAND_SYMBOL && o.sym && !o.sym->is_global) {
        get_slot_offset(cg, 0, o.sym->id);
    } else if (o.kind == OPERAND_CONST_FLOAT) {
        intern_float(cg, o.float_val);
    }
}

static int compute_frame_size(CodegenState *cg, const IRInstr *start, const IRInstr *end,
                              const Symbol *func_sym) {
    free_slots(cg);
    if (func_sym) {
        for (const ParamInfo *p = func_sym->params; p; p = p->next) {
            if (p->symbol) get_slot_offset(cg, 0, p->symbol->id);
        }
    }
    int max_argc = 0;
    for (const IRInstr *i = start; i != end; i = i->next) {
        prescan_operand(cg, i->op1);
        prescan_operand(cg, i->op2);
        prescan_operand(cg, i->result);
        if (i->op == IR_CALL && i->op2.int_val > max_argc) {
            max_argc = (int)i->op2.int_val;
        }
        if (i->op == IR_LEN) cg->needs_strlen = 1;
        if ((i->op == IR_EQ || i->op == IR_NE) &&
            (i->op1.type_kind == TYPE_STRING || i->op2.type_kind == TYPE_STRING)) {
            cg->needs_streq = 1;
        }
        if (i->op == IR_COPY_STRUCT) cg->needs_copy_bytes = 1;
        if (i->op == IR_COPY_ARRAY)  cg->needs_copy_array = 1;
        if (i->op == IR_COPY_STR)    cg->needs_strdup = 1;
    }
    int extra_out = (max_argc > 8) ? (max_argc - 8) * 4 : 0;
    int raw_bytes = (-cg->next_offset) + extra_out;
    return (raw_bytes + 15) & ~15;
}

/* =========================================================================
 * Operand Load / Store Helpers
 * ========================================================================= */

static void emit_load_int(CodegenState *cg, Operand o, const char *reg) {
    FILE *out = cg->out;
    switch (o.kind) {
        case OPERAND_CONST_INT:
            fprintf(out, "    li   %s, %ld\n", reg, o.int_val);
            break;
        case OPERAND_CONST_STR:
            fprintf(out, "    la   %s, _str_%u\n", reg, o.id);
            break;
        case OPERAND_TEMP: {
            int off = get_slot_offset(cg, 1, o.id);
            fprintf(out, "    lw   %s, %d(s0)\n", reg, off);
            break;
        }
        case OPERAND_SYMBOL:
            if (o.sym && o.sym->is_global) {
                fprintf(out, "    la   t6, _g_%s_%u\n", o.sym->name, o.sym->id);
                fprintf(out, "    lw   %s, 0(t6)\n", reg);
            } else {
                int off = get_slot_offset(cg, 0, o.id);
                fprintf(out, "    lw   %s, %d(s0)\n", reg, off);
            }
            break;
        default:
            fprintf(out, "    li   %s, 0\n", reg);
            break;
    }
}

static void emit_load_float(CodegenState *cg, Operand o, const char *freg) {
    FILE *out = cg->out;
    switch (o.kind) {
        case OPERAND_CONST_FLOAT: {
            unsigned fid = intern_float(cg, o.float_val);
            fprintf(out, "    la   t6, _flt_%u\n", fid);
            fprintf(out, "    flw  %s, 0(t6)\n", freg);
            break;
        }
        case OPERAND_TEMP: {
            int off = get_slot_offset(cg, 1, o.id);
            fprintf(out, "    flw  %s, %d(s0)\n", freg, off);
            break;
        }
        case OPERAND_SYMBOL:
            if (o.sym && o.sym->is_global) {
                fprintf(out, "    la   t6, _g_%s_%u\n", o.sym->name, o.sym->id);
                fprintf(out, "    flw  %s, 0(t6)\n", freg);
            } else {
                int off = get_slot_offset(cg, 0, o.id);
                fprintf(out, "    flw  %s, %d(s0)\n", freg, off);
            }
            break;
        default:
            break;
    }
}

static void emit_store_int(CodegenState *cg, Operand dst, const char *reg) {
    FILE *out = cg->out;
    if (dst.kind == OPERAND_TEMP) {
        int off = get_slot_offset(cg, 1, dst.id);
        fprintf(out, "    sw   %s, %d(s0)\n", reg, off);
    } else if (dst.kind == OPERAND_SYMBOL) {
        if (dst.sym && dst.sym->is_global) {
            fprintf(out, "    la   t6, _g_%s_%u\n", dst.sym->name, dst.sym->id);
            fprintf(out, "    sw   %s, 0(t6)\n", reg);
        } else {
            int off = get_slot_offset(cg, 0, dst.id);
            fprintf(out, "    sw   %s, %d(s0)\n", reg, off);
        }
    }
}

static void emit_store_float(CodegenState *cg, Operand dst, const char *freg) {
    FILE *out = cg->out;
    if (dst.kind == OPERAND_TEMP) {
        int off = get_slot_offset(cg, 1, dst.id);
        fprintf(out, "    fsw  %s, %d(s0)\n", freg, off);
    } else if (dst.kind == OPERAND_SYMBOL) {
        if (dst.sym && dst.sym->is_global) {
            fprintf(out, "    la   t6, _g_%s_%u\n", dst.sym->name, dst.sym->id);
            fprintf(out, "    fsw  %s, 0(t6)\n", freg);
        } else {
            int off = get_slot_offset(cg, 0, dst.id);
            fprintf(out, "    fsw  %s, %d(s0)\n", freg, off);
        }
    }
}

/* =========================================================================
 * Instruction Emission
 * ========================================================================= */

static void emit_instruction(CodegenState *cg, const IRInstr *i, unsigned func_end_id) {
    FILE *out = cg->out;

    switch (i->op) {
        case IR_COPY:
            if (i->result.type_kind == TYPE_FLOAT) {
                emit_load_float(cg, i->op1, "ft0");
                emit_store_float(cg, i->result, "ft0");
            } else {
                emit_load_int(cg, i->op1, "t0");
                emit_store_int(cg, i->result, "t0");
            }
            break;

        case IR_COPY_STRUCT:
            emit_load_int(cg, i->op1, "a0");
            fprintf(out, "    li   a1, %ld\n", i->op2.int_val);
            fprintf(out, "    call __may_copy_bytes\n");
            emit_store_int(cg, i->result, "a0");
            break;

        case IR_COPY_ARRAY:
            emit_load_int(cg, i->op1, "a0");
            fprintf(out, "    call __may_copy_array\n");
            emit_store_int(cg, i->result, "a0");
            break;

        case IR_COPY_STR:
            emit_load_int(cg, i->op1, "a0");
            fprintf(out, "    call __may_strdup\n");
            emit_store_int(cg, i->result, "a0");
            break;

        case IR_ITOF:
            emit_load_int(cg, i->op1, "t0");
            fprintf(out, "    fcvt.s.w ft0, t0\n");
            emit_store_float(cg, i->result, "ft0");
            break;

        case IR_NEG:
            if (i->result.type_kind == TYPE_FLOAT) {
                emit_load_float(cg, i->op1, "ft0");
                fprintf(out, "    fneg.s ft0, ft0\n");
                emit_store_float(cg, i->result, "ft0");
            } else {
                emit_load_int(cg, i->op1, "t0");
                fprintf(out, "    neg  t0, t0\n");
                emit_store_int(cg, i->result, "t0");
            }
            break;

        case IR_NOT:
            emit_load_int(cg, i->op1, "t0");
            fprintf(out, "    seqz t0, t0\n");
            emit_store_int(cg, i->result, "t0");
            break;

        case IR_BNOT:
            emit_load_int(cg, i->op1, "t0");
            fprintf(out, "    not  t0, t0\n");
            emit_store_int(cg, i->result, "t0");
            break;

        case IR_ADD:
        case IR_SUB:
        case IR_MUL:
        case IR_DIV:
            if (i->result.type_kind == TYPE_FLOAT) {
                const char *fop = i->op == IR_ADD ? "fadd.s" :
                                  i->op == IR_SUB ? "fsub.s" :
                                  i->op == IR_MUL ? "fmul.s" : "fdiv.s";
                emit_load_float(cg, i->op1, "ft0");
                emit_load_float(cg, i->op2, "ft1");
                fprintf(out, "    %s ft0, ft0, ft1\n", fop);
                emit_store_float(cg, i->result, "ft0");
            } else {
                const char *iop = i->op == IR_ADD ? "add" :
                                  i->op == IR_SUB ? "sub" :
                                  i->op == IR_MUL ? "mul" : "div";
                emit_load_int(cg, i->op1, "t0");
                emit_load_int(cg, i->op2, "t1");
                fprintf(out, "    %s  t0, t0, t1\n", iop);
                emit_store_int(cg, i->result, "t0");
            }
            break;

        case IR_MOD:
        case IR_BAND:
        case IR_BOR:
        case IR_BXOR:
        case IR_SLL:
        case IR_SRL:
        case IR_SRA: {
            const char *iop = i->op == IR_MOD  ? "rem" :
                              i->op == IR_BAND ? "and" :
                              i->op == IR_BOR  ? "or"  :
                              i->op == IR_BXOR ? "xor" :
                              i->op == IR_SLL  ? "sll" :
                              i->op == IR_SRL  ? "srl" : "sra";
            emit_load_int(cg, i->op1, "t0");
            emit_load_int(cg, i->op2, "t1");
            fprintf(out, "    %s  t0, t0, t1\n", iop);
            emit_store_int(cg, i->result, "t0");
            break;
        }

        case IR_BCLEAR:
            emit_load_int(cg, i->op1, "t0");
            emit_load_int(cg, i->op2, "t1");
            fprintf(out, "    not  t1, t1\n");
            fprintf(out, "    and  t0, t0, t1\n");
            emit_store_int(cg, i->result, "t0");
            break;

        case IR_AND:
        case IR_OR:
        case IR_XOR: {
            const char *bop = i->op == IR_AND ? "and" : i->op == IR_OR ? "or" : "xor";
            emit_load_int(cg, i->op1, "t0");
            emit_load_int(cg, i->op2, "t1");
            fprintf(out, "    snez t0, t0\n");
            fprintf(out, "    snez t1, t1\n");
            fprintf(out, "    %s  t0, t0, t1\n", bop);
            emit_store_int(cg, i->result, "t0");
            break;
        }

        case IR_EQ:
        case IR_NE:
        case IR_LT:
        case IR_LE:
        case IR_GT:
        case IR_GE:
            if ((i->op == IR_EQ || i->op == IR_NE) &&
                (i->op1.type_kind == TYPE_STRING || i->op2.type_kind == TYPE_STRING)) {
                emit_load_int(cg, i->op1, "a0");
                emit_load_int(cg, i->op2, "a1");
                fprintf(out, "    call __may_streq\n");
                if (i->op == IR_NE) fprintf(out, "    xori a0, a0, 1\n");
                emit_store_int(cg, i->result, "a0");
            } else if (i->op1.type_kind == TYPE_FLOAT || i->op2.type_kind == TYPE_FLOAT) {
                emit_load_float(cg, i->op1, "ft0");
                emit_load_float(cg, i->op2, "ft1");
                if (i->op == IR_EQ)      fprintf(out, "    feq.s t0, ft0, ft1\n");
                else if (i->op == IR_NE) fprintf(out, "    feq.s t0, ft0, ft1\n    xori t0, t0, 1\n");
                else if (i->op == IR_LT) fprintf(out, "    flt.s t0, ft0, ft1\n");
                else if (i->op == IR_LE) fprintf(out, "    fle.s t0, ft0, ft1\n");
                else if (i->op == IR_GT) fprintf(out, "    flt.s t0, ft1, ft0\n");
                else if (i->op == IR_GE) fprintf(out, "    fle.s t0, ft1, ft0\n");
                emit_store_int(cg, i->result, "t0");
            } else {
                emit_load_int(cg, i->op1, "t0");
                emit_load_int(cg, i->op2, "t1");
                if (i->op == IR_EQ) {
                    fprintf(out, "    sub  t0, t0, t1\n    seqz t0, t0\n");
                } else if (i->op == IR_NE) {
                    fprintf(out, "    sub  t0, t0, t1\n    snez t0, t0\n");
                } else if (i->op == IR_LT) {
                    fprintf(out, "    slt  t0, t0, t1\n");
                } else if (i->op == IR_GT) {
                    fprintf(out, "    slt  t0, t1, t0\n");
                } else if (i->op == IR_LE) {
                    fprintf(out, "    slt  t0, t1, t0\n    xori t0, t0, 1\n");
                } else if (i->op == IR_GE) {
                    fprintf(out, "    slt  t0, t0, t1\n    xori t0, t0, 1\n");
                }
                emit_store_int(cg, i->result, "t0");
            }
            break;

        case IR_LABEL:
            fprintf(out, ".L%u:\n", i->result.id);
            break;

        case IR_JUMP:
            fprintf(out, "    j    .L%u\n", i->result.id);
            break;

        case IR_BRANCH_FALSE:
            emit_load_int(cg, i->op1, "t0");
            fprintf(out, "    beqz t0, .L%u\n", i->result.id);
            break;

        case IR_BRANCH_TRUE:
            emit_load_int(cg, i->op1, "t0");
            fprintf(out, "    bnez t0, .L%u\n", i->result.id);
            break;

        case IR_PARAM: {
            int arg_idx = (int)i->op2.int_val;
            if (arg_idx < 8) {
                if (i->op1.type_kind == TYPE_FLOAT) {
                    emit_load_float(cg, i->op1, "ft0");
                    fprintf(out, "    fmv.s fa%d, ft0\n", arg_idx);
                } else {
                    emit_load_int(cg, i->op1, "t0");
                    fprintf(out, "    mv   a%d, t0\n", arg_idx);
                }
            } else {
                int stack_off = (arg_idx - 8) * 4;
                if (i->op1.type_kind == TYPE_FLOAT) {
                    emit_load_float(cg, i->op1, "ft0");
                    fprintf(out, "    fsw  ft0, %d(sp)\n", stack_off);
                } else {
                    emit_load_int(cg, i->op1, "t0");
                    fprintf(out, "    sw   t0, %d(sp)\n", stack_off);
                }
            }
            break;
        }

        case IR_CALL:
            fprintf(out, "    call func_%s_%u\n", i->op1.sym->name, i->op1.sym->id);
            if (i->result.kind != OPERAND_NONE) {
                if (i->result.type_kind == TYPE_FLOAT) {
                    emit_store_float(cg, i->result, "fa0");
                } else {
                    emit_store_int(cg, i->result, "a0");
                }
            }
            break;

        case IR_RETURN:
            if (i->op1.kind != OPERAND_NONE) {
                if (i->op1.type_kind == TYPE_FLOAT) {
                    emit_load_float(cg, i->op1, "fa0");
                } else {
                    emit_load_int(cg, i->op1, "a0");
                }
            }
            fprintf(out, "    j    .Lfunc_end_%u\n", func_end_id);
            break;

        case IR_PRINT:
            if (i->op1.type_kind == TYPE_FLOAT) {
                emit_load_float(cg, i->op1, "fa0");
                fprintf(out, "    li   a7, 2\n");
            } else if (i->op1.type_kind == TYPE_STRING) {
                emit_load_int(cg, i->op1, "a0");
                fprintf(out, "    li   a7, 4\n");
            } else if (i->op1.type_kind == TYPE_CHAR) {
                emit_load_int(cg, i->op1, "a0");
                fprintf(out, "    li   a7, 11\n");
            } else {
                emit_load_int(cg, i->op1, "a0");
                fprintf(out, "    li   a7, 1\n");
            }
            fprintf(out, "    ecall\n");
            break;

        case IR_SCAN:
            fprintf(out, "    li   a7, 5\n");
            fprintf(out, "    ecall\n");
            emit_store_int(cg, i->result, "a0");
            break;

        case IR_LEN:
            emit_load_int(cg, i->op1, "a0");
            fprintf(out, "    call __may_strlen\n");
            emit_store_int(cg, i->result, "a0");
            break;

        case IR_ALLOC:
            emit_load_int(cg, i->op1, "a0");
            fprintf(out, "    li   a7, 9\n");
            fprintf(out, "    ecall\n");
            emit_store_int(cg, i->result, "a0");
            break;

        case IR_LOAD:
            emit_load_int(cg, i->op1, "t0");
            if (i->result.type_kind == TYPE_FLOAT) {
                fprintf(out, "    flw  ft0, %ld(t0)\n", i->op2.int_val);
                emit_store_float(cg, i->result, "ft0");
            } else {
                fprintf(out, "    lw   t0, %ld(t0)\n", i->op2.int_val);
                emit_store_int(cg, i->result, "t0");
            }
            break;

        case IR_STORE:
            emit_load_int(cg, i->op1, "t0");
            if (i->result.type_kind == TYPE_FLOAT) {
                emit_load_float(cg, i->result, "ft1");
                fprintf(out, "    fsw  ft1, %ld(t0)\n", i->op2.int_val);
            } else {
                emit_load_int(cg, i->result, "t1");
                fprintf(out, "    sw   t1, %ld(t0)\n", i->op2.int_val);
            }
            break;

        default:
            break;
    }
}

static void emit_escaped_asciz(FILE *out, const char *s) {
    fputc('"', out);
    for (const char *p = s; *p; ++p) {
        switch (*p) {
            case '\n': fputs("\\n", out); break;
            case '\t': fputs("\\t", out); break;
            case '\r': fputs("\\r", out); break;
            case '\\': fputs("\\\\", out); break;
            case '"':  fputs("\\\"", out); break;
            default:   fputc(*p, out); break;
        }
    }
    fputc('"', out);
}

static void emit_block(CodegenState *cg, const char *label, const IRInstr *start,
                       const IRInstr *end, const Symbol *func_sym, int is_main) {
    FILE *out = cg->out;
    unsigned end_id = func_sym ? func_sym->id : 0;
    int frame = compute_frame_size(cg, start, end, func_sym);

    fprintf(out, "\n%s:\n", label);
    fprintf(out, "    addi sp, sp, -%d\n", frame);
    fprintf(out, "    sw   ra, %d(sp)\n", frame - 4);
    fprintf(out, "    sw   s0, %d(sp)\n", frame - 8);
    fprintf(out, "    addi s0, sp, %d\n", frame);

    /* Spill incoming register (0..7) and stack (8+) arguments into local slots */
    if (func_sym) {
        int idx = 0;
        for (const ParamInfo *p = func_sym->params; p; p = p->next, ++idx) {
            if (!p->symbol) continue;
            int off = get_slot_offset(cg, 0, p->symbol->id);
            if (idx < 8) {
                if (p->type && p->type->kind == TYPE_FLOAT) {
                    fprintf(out, "    fsw  fa%d, %d(s0)\n", idx, off);
                } else {
                    fprintf(out, "    sw   a%d, %d(s0)\n", idx, off);
                }
            } else {
                int caller_off = (idx - 8) * 4;
                if (p->type && p->type->kind == TYPE_FLOAT) {
                    fprintf(out, "    flw  ft0, %d(s0)\n", caller_off);
                    fprintf(out, "    fsw  ft0, %d(s0)\n", off);
                } else {
                    fprintf(out, "    lw   t0, %d(s0)\n", caller_off);
                    fprintf(out, "    sw   t0, %d(s0)\n", off);
                }
            }
        }
    }

    for (const IRInstr *i = start; i != end; i = i->next) {
        emit_instruction(cg, i, end_id);
    }

    fprintf(out, ".Lfunc_end_%u:\n", end_id);
    if (is_main) {
        fprintf(out, "    li   a7, 10\n");
        fprintf(out, "    ecall\n");
    } else {
        fprintf(out, "    lw   ra, -4(s0)\n");
        fprintf(out, "    lw   s0, -8(s0)\n");
        fprintf(out, "    addi sp, sp, %d\n", frame);
        fprintf(out, "    ret\n");
    }
}

/* =========================================================================
 * Public Entry Point
 * ========================================================================= */

int riscv_generate(const IRProgram *ir, const SemanticContext *sem, FILE *out) {
    if (!ir || !sem || !out) return 1;

    CodegenState cg = { .out = out, .ir = ir, .sem = sem, .next_offset = -12 };

    for (const IRInstr *i = ir->head; i; i = i->next) {
        if (i->op1.kind == OPERAND_CONST_FLOAT) intern_float(&cg, i->op1.float_val);
        if (i->op2.kind == OPERAND_CONST_FLOAT) intern_float(&cg, i->op2.float_val);
        if (i->result.kind == OPERAND_CONST_FLOAT) intern_float(&cg, i->result.float_val);
        if (i->op == IR_LEN) cg.needs_strlen = 1;
        if ((i->op == IR_EQ || i->op == IR_NE) &&
            (i->op1.type_kind == TYPE_STRING || i->op2.type_kind == TYPE_STRING)) {
            cg.needs_streq = 1;
        }
        if (i->op == IR_COPY_STRUCT) cg.needs_copy_bytes = 1;
        if (i->op == IR_COPY_ARRAY)  cg.needs_copy_array = 1;
        if (i->op == IR_COPY_STR)    cg.needs_strdup = 1;
    }

    fprintf(out, ".data\n");
    for (const StringLiteral *s = ir->strings; s; s = s->next) {
        fprintf(out, "_str_%u: .asciz ", s->id);
        emit_escaped_asciz(out, s->value);
        fputc('\n', out);
    }
    for (const FloatConst *f = cg.floats; f; f = f->next) {
        fprintf(out, "_flt_%u: .float %g\n", f->id, f->value);
    }
    if (sem->global) {
        for (const Symbol *sym = sem->global->symbols; sym; sym = sym->next) {
            if ((sym->kind == SYM_VAR || sym->kind == SYM_CONST) && !sym->is_builtin) {
                fprintf(out, "_g_%s_%u: .word 0\n", sym->name, sym->id);
            }
        }
    }

    fprintf(out, "\n.text\n.globl main\n");

    const IRInstr *first_func = ir->head;
    while (first_func && first_func->op != IR_FUNC_BEGIN) {
        first_func = first_func->next;
    }
    emit_block(&cg, "main", ir->head, first_func, NULL, 1);

    const IRInstr *cur = first_func;
    while (cur) {
        if (cur->op == IR_FUNC_BEGIN) {
            const Symbol *fn = cur->op1.sym;
            const IRInstr *body_start = cur->next;
            const IRInstr *body_end = body_start;
            while (body_end && body_end->op != IR_FUNC_END) {
                body_end = body_end->next;
            }
            char lbl[128];
            snprintf(lbl, sizeof lbl, "func_%s_%u", fn->name, fn->id);
            emit_block(&cg, lbl, body_start, body_end, fn, 0);
            cur = body_end ? body_end->next : NULL;
        } else {
            cur = cur->next;
        }
    }

    if (cg.needs_strlen || cg.needs_strdup) {
        fprintf(out,
            "\n__may_strlen:\n"
            "    li   t0, 0\n"
            "    beqz a0, __may_strlen_done\n"
            "__may_strlen_loop:\n"
            "    lbu  t1, 0(a0)\n"
            "    beqz t1, __may_strlen_done\n"
            "    addi a0, a0, 1\n"
            "    addi t0, t0, 1\n"
            "    j    __may_strlen_loop\n"
            "__may_strlen_done:\n"
            "    mv   a0, t0\n"
            "    ret\n");
    }

    if (cg.needs_streq) {
        fprintf(out,
            "\n__may_streq:\n"
            "    beq  a0, a1, __may_streq_true\n"
            "    beqz a0, __may_streq_false\n"
            "    beqz a1, __may_streq_false\n"
            "__may_streq_loop:\n"
            "    lbu  t0, 0(a0)\n"
            "    lbu  t1, 0(a1)\n"
            "    bne  t0, t1, __may_streq_false\n"
            "    beqz t0, __may_streq_true\n"
            "    addi a0, a0, 1\n"
            "    addi a1, a1, 1\n"
            "    j    __may_streq_loop\n"
            "__may_streq_true:\n"
            "    li   a0, 1\n"
            "    ret\n"
            "__may_streq_false:\n"
            "    li   a0, 0\n"
            "    ret\n");
    }

    if (cg.needs_copy_bytes) {
        fprintf(out,
            "\n__may_copy_bytes:\n"
            "    beqz a0, __may_copy_bytes_null\n"
            "    mv   t2, a0\n"
            "    mv   t3, a1\n"
            "    mv   a0, t3\n"
            "    li   a7, 9\n"
            "    ecall\n"
            "    mv   t4, a0\n"
            "    li   t5, 0\n"
            "__may_copy_bytes_loop:\n"
            "    bge  t5, t3, __may_copy_bytes_done\n"
            "    lbu  t0, 0(t2)\n"
            "    sb   t0, 0(t4)\n"
            "    addi t2, t2, 1\n"
            "    addi t4, t4, 1\n"
            "    addi t5, t5, 1\n"
            "    j    __may_copy_bytes_loop\n"
            "__may_copy_bytes_done:\n"
            "    ret\n"
            "__may_copy_bytes_null:\n"
            "    li   a0, 0\n"
            "    ret\n");
    }

    if (cg.needs_copy_array) {
        fprintf(out,
            "\n__may_copy_array:\n"
            "    beqz a0, __may_copy_array_null\n"
            "    mv   t2, a0\n"
            "    lw   t3, 0(t2)\n"
            "    addi t3, t3, 1\n"
            "    slli t3, t3, 2\n"
            "    mv   a0, t3\n"
            "    li   a7, 9\n"
            "    ecall\n"
            "    mv   t4, a0\n"
            "    li   t5, 0\n"
            "__may_copy_array_loop:\n"
            "    bge  t5, t3, __may_copy_array_done\n"
            "    lw   t0, 0(t2)\n"
            "    sw   t0, 0(t4)\n"
            "    addi t2, t2, 4\n"
            "    addi t4, t4, 4\n"
            "    addi t5, t5, 4\n"
            "    j    __may_copy_array_loop\n"
            "__may_copy_array_done:\n"
            "    ret\n"
            "__may_copy_array_null:\n"
            "    li   a0, 0\n"
            "    ret\n");
    }

    if (cg.needs_strdup) {
        fprintf(out,
            "\n__may_strdup:\n"
            "    beqz a0, __may_strdup_null\n"
            "    addi sp, sp, -16\n"
            "    sw   ra, 12(sp)\n"
            "    sw   s1, 8(sp)\n"
            "    mv   s1, a0\n"
            "    call __may_strlen\n"
            "    addi a0, a0, 1\n"
            "    mv   t3, a0\n"
            "    li   a7, 9\n"
            "    ecall\n"
            "    mv   t4, a0\n"
            "    mv   t2, s1\n"
            "__may_strdup_loop:\n"
            "    lbu  t0, 0(t2)\n"
            "    sb   t0, 0(t4)\n"
            "    beqz t0, __may_strdup_done\n"
            "    addi t2, t2, 1\n"
            "    addi t4, t4, 1\n"
            "    j    __may_strdup_loop\n"
            "__may_strdup_done:\n"
            "    lw   ra, 12(sp)\n"
            "    lw   s1, 8(sp)\n"
            "    addi sp, sp, 16\n"
            "    ret\n"
            "__may_strdup_null:\n"
            "    li   a0, 0\n"
            "    ret\n");
    }

    free_slots(&cg);
    FloatConst *f = cg.floats;
    while (f) {
        FloatConst *next = f->next;
        free(f);
        f = next;
    }
    return 0;
}
