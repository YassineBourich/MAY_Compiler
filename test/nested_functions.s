.data
_str_1: .asciz "\n"

.text
.globl main

main:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    li   t0, 3
    mv   a0, t0
    call func_outer_7
    sw   a0, -12(s0)
    lw   a0, -12(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    li   t0, 5
    mv   a0, t0
    call func_level1_11
    sw   a0, -16(s0)
    lw   a0, -16(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    call func_f1_17
    sw   a0, -20(s0)
    lw   a0, -20(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    call func_f2_19
    sw   a0, -24(s0)
    lw   a0, -24(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
.Lfunc_end_0:
    li   a7, 10
    ecall

func_outer_7:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    mv   a0, t0
    call func_square_9
    sw   a0, -16(s0)
    lw   t0, -16(s0)
    li   t1, 1
    add  t0, t0, t1
    sw   t0, -20(s0)
    lw   a0, -20(s0)
    j    .Lfunc_end_7
.Lfunc_end_7:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_square_9:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    lw   t1, -12(s0)
    mul  t0, t0, t1
    sw   t0, -16(s0)
    lw   a0, -16(s0)
    j    .Lfunc_end_9
.Lfunc_end_9:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_level1_11:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    mv   a0, t0
    call func_level2_13
    sw   a0, -16(s0)
    lw   t0, -16(s0)
    li   t1, 1
    add  t0, t0, t1
    sw   t0, -20(s0)
    lw   a0, -20(s0)
    j    .Lfunc_end_11
.Lfunc_end_11:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_level2_13:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    mv   a0, t0
    call func_level3_15
    sw   a0, -16(s0)
    lw   t0, -16(s0)
    li   t1, 1
    add  t0, t0, t1
    sw   t0, -20(s0)
    lw   a0, -20(s0)
    j    .Lfunc_end_13
.Lfunc_end_13:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_level3_15:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    li   t1, 2
    mul  t0, t0, t1
    sw   t0, -16(s0)
    lw   a0, -16(s0)
    j    .Lfunc_end_15
.Lfunc_end_15:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_f1_17:
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)
    addi s0, sp, 16
    call func_helper_18
    sw   a0, -12(s0)
    lw   a0, -12(s0)
    j    .Lfunc_end_17
.Lfunc_end_17:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 16
    ret

func_helper_18:
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)
    addi s0, sp, 16
    li   a0, 1
    j    .Lfunc_end_18
.Lfunc_end_18:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 16
    ret

func_f2_19:
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)
    addi s0, sp, 16
    call func_helper_20
    sw   a0, -12(s0)
    lw   a0, -12(s0)
    j    .Lfunc_end_19
.Lfunc_end_19:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 16
    ret

func_helper_20:
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)
    addi s0, sp, 16
    li   a0, 2
    j    .Lfunc_end_20
.Lfunc_end_20:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 16
    ret
