.data
_g_y1_9: .word 0
_g_x1_8: .word 0

.text
.globl main

main:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    li   t0, 9
    la   t6, _g_x1_8
    sw   t0, 0(t6)
    li   t0, 8
    li   t1, 2
    sub  t0, t0, t1
    sw   t0, -12(s0)
    lw   t0, -12(s0)
    la   t6, _g_y1_9
    sw   t0, 0(t6)
    la   t6, _g_x1_8
    lw   t0, 0(t6)
    mv   a0, t0
    la   t6, _g_y1_9
    lw   t0, 0(t6)
    mv   a1, t0
    call func_add_7
    sw   a0, -16(s0)
    lw   a0, -16(s0)
    li   a7, 1
    ecall
.Lfunc_end_0:
    li   a7, 10
    ecall

func_return_number_neg_12:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    neg  t0, t0
    sw   t0, -16(s0)
    lw   a0, -16(s0)
    j    .Lfunc_end_12
.Lfunc_end_12:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_add_7:
    addi sp, sp, -48
    sw   ra, 44(sp)
    sw   s0, 40(sp)
    addi s0, sp, 48
    sw   a0, -12(s0)
    sw   a1, -16(s0)
    lw   t0, -12(s0)
    neg  t0, t0
    sw   t0, -20(s0)
    lw   t0, -20(s0)
    mv   a0, t0
    call func_return_number_neg_12
    sw   a0, -24(s0)
    lw   t0, -16(s0)
    neg  t0, t0
    sw   t0, -28(s0)
    lw   t0, -28(s0)
    mv   a0, t0
    call func_return_number_neg_12
    sw   a0, -32(s0)
    lw   t0, -24(s0)
    lw   t1, -32(s0)
    add  t0, t0, t1
    sw   t0, -36(s0)
    lw   a0, -36(s0)
    j    .Lfunc_end_7
.Lfunc_end_7:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 48
    ret
