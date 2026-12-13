.data
_str_1: .asciz "Hello, MAY!\n"
_str_2: .asciz "\n"
_str_3: .asciz "ten\n"
_str_4: .asciz "other\n"
_flt_1: .float 2.5
_flt_2: .float 1.5
_g_sum_25: .word 0
_g_arr_24: .word 0
_g_p_23: .word 0
_g_empty_21: .word 0
_g_msg_20: .word 0
_g_flag_19: .word 0
_g_mixed_18: .word 0
_g_b_17: .word 0
_g_a_16: .word 0

.text
.globl main

main:
    addi sp, sp, -112
    sw   ra, 108(sp)
    sw   s0, 104(sp)
    addi s0, sp, 112
    li   t0, 10
    la   t6, _g_a_16
    sw   t0, 0(t6)
    la   t6, _flt_1
    flw  ft0, 0(t6)
    la   t6, _g_b_17
    fsw  ft0, 0(t6)
    la   t6, _g_a_16
    lw   t0, 0(t6)
    fcvt.s.w ft0, t0
    fsw  ft0, -12(s0)
    flw  ft0, -12(s0)
    la   t6, _g_b_17
    flw  ft1, 0(t6)
    fadd.s ft0, ft0, ft1
    fsw  ft0, -16(s0)
    flw  ft0, -16(s0)
    la   t6, _g_mixed_18
    fsw  ft0, 0(t6)
    li   t0, 1
    la   t6, _g_flag_19
    sw   t0, 0(t6)
    la   a0, _str_1
    call __may_strdup
    la   t6, _g_msg_20
    sw   a0, 0(t6)
    li   a0, 0
    call __may_strdup
    la   t6, _g_empty_21
    sw   a0, 0(t6)
    la   t6, _g_msg_20
    lw   a0, 0(t6)
    li   a7, 4
    ecall
    la   t6, _g_msg_20
    lw   a0, 0(t6)
    call __may_strlen
    sw   a0, -20(s0)
    lw   a0, -20(s0)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    la   t6, _g_mixed_18
    flw  fa0, 0(t6)
    li   a7, 2
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    li   t0, 99
    sw   t0, -24(s0)
    lw   a0, -24(s0)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    la   t6, _g_a_16
    lw   a0, 0(t6)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    li   t0, 3
    mv   a0, t0
    li   t0, 4
    mv   a1, t0
    call func_add_8
    sw   a0, -28(s0)
    lw   a0, -28(s0)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    la   t6, _flt_2
    flw  ft0, 0(t6)
    fmv.s fa0, ft0
    la   t6, _flt_1
    flw  ft0, 0(t6)
    fmv.s fa1, ft0
    call func_add_9
    fsw  fa0, -32(s0)
    flw  fa0, -32(s0)
    li   a7, 2
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    li   t0, 5
    mv   a0, t0
    call func_factorial_10
    sw   a0, -36(s0)
    lw   a0, -36(s0)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    li   a0, 8
    li   a7, 9
    ecall
    sw   a0, -40(s0)
    lw   t0, -40(s0)
    li   t1, 10
    sw   t1, 0(t0)
    lw   t0, -40(s0)
    li   t1, 20
    sw   t1, 4(t0)
    lw   a0, -40(s0)
    li   a1, 8
    call __may_copy_bytes
    la   t6, _g_p_23
    sw   a0, 0(t6)
    la   t6, _g_p_23
    lw   t0, 0(t6)
    lw   t0, 0(t0)
    sw   t0, -44(s0)
    la   t6, _g_p_23
    lw   t0, 0(t6)
    lw   t0, 4(t0)
    sw   t0, -48(s0)
    lw   t0, -44(s0)
    lw   t1, -48(s0)
    add  t0, t0, t1
    sw   t0, -52(s0)
    lw   a0, -52(s0)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    li   a0, 16
    li   a7, 9
    ecall
    sw   a0, -56(s0)
    lw   t0, -56(s0)
    li   t1, 3
    sw   t1, 0(t0)
    lw   t0, -56(s0)
    li   t1, 10
    sw   t1, 4(t0)
    lw   t0, -56(s0)
    li   t1, 20
    sw   t1, 8(t0)
    lw   t0, -56(s0)
    li   t1, 30
    sw   t1, 12(t0)
    lw   a0, -56(s0)
    call __may_copy_array
    la   t6, _g_arr_24
    sw   a0, 0(t6)
    li   t0, 1
    li   t1, 4
    mul  t0, t0, t1
    sw   t0, -60(s0)
    lw   t0, -60(s0)
    li   t1, 4
    add  t0, t0, t1
    sw   t0, -64(s0)
    la   t6, _g_arr_24
    lw   t0, 0(t6)
    lw   t1, -64(s0)
    add  t0, t0, t1
    sw   t0, -68(s0)
    lw   t0, -68(s0)
    lw   t0, 0(t0)
    sw   t0, -72(s0)
    lw   a0, -72(s0)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    li   t0, 0
    la   t6, _g_sum_25
    sw   t0, 0(t6)
    li   t0, 0
    sw   t0, -76(s0)
.L1:
    lw   t0, -76(s0)
    li   t1, 5
    slt  t0, t0, t1
    sw   t0, -80(s0)
    lw   t0, -80(s0)
    beqz t0, .L3
    lw   t0, -76(s0)
    li   t1, 2
    sub  t0, t0, t1
    seqz t0, t0
    sw   t0, -84(s0)
    lw   t0, -84(s0)
    beqz t0, .L5
    j    .L2
    j    .L4
.L5:
.L4:
    la   t6, _g_sum_25
    lw   t0, 0(t6)
    lw   t1, -76(s0)
    add  t0, t0, t1
    sw   t0, -88(s0)
    lw   t0, -88(s0)
    la   t6, _g_sum_25
    sw   t0, 0(t6)
.L2:
    lw   t0, -76(s0)
    li   t1, 1
    add  t0, t0, t1
    sw   t0, -92(s0)
    lw   t0, -92(s0)
    sw   t0, -76(s0)
    j    .L1
.L3:
    la   t6, _g_sum_25
    lw   a0, 0(t6)
    li   a7, 1
    ecall
    la   a0, _str_2
    li   a7, 4
    ecall
    la   t6, _g_a_16
    lw   t0, 0(t6)
    li   t1, 10
    sub  t0, t0, t1
    seqz t0, t0
    sw   t0, -96(s0)
    lw   t0, -96(s0)
    bnez t0, .L7
    j    .L8
.L7:
    la   a0, _str_3
    li   a7, 4
    ecall
    j    .L6
.L8:
    la   a0, _str_4
    li   a7, 4
    ecall
.L6:
.Lfunc_end_0:
    li   a7, 10
    ecall

func_add_8:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    sw   a1, -16(s0)
    lw   t0, -12(s0)
    lw   t1, -16(s0)
    add  t0, t0, t1
    sw   t0, -20(s0)
    lw   a0, -20(s0)
    j    .Lfunc_end_8
.Lfunc_end_8:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_add_9:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    fsw  fa0, -12(s0)
    fsw  fa1, -16(s0)
    flw  ft0, -12(s0)
    flw  ft1, -16(s0)
    fadd.s ft0, ft0, ft1
    fsw  ft0, -20(s0)
    flw  fa0, -20(s0)
    j    .Lfunc_end_9
.Lfunc_end_9:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_factorial_10:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    li   t1, 1
    slt  t0, t1, t0
    xori t0, t0, 1
    sw   t0, -16(s0)
    lw   t0, -16(s0)
    beqz t0, .L10
    li   a0, 1
    j    .Lfunc_end_10
    j    .L9
.L10:
.L9:
    lw   t0, -12(s0)
    li   t1, 1
    sub  t0, t0, t1
    sw   t0, -20(s0)
    lw   t0, -20(s0)
    mv   a0, t0
    call func_factorial_10
    sw   a0, -24(s0)
    lw   t0, -12(s0)
    lw   t1, -24(s0)
    mul  t0, t0, t1
    sw   t0, -28(s0)
    lw   a0, -28(s0)
    j    .Lfunc_end_10
.Lfunc_end_10:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

__may_strlen:
    li   t0, 0
    beqz a0, __may_strlen_done
__may_strlen_loop:
    lbu  t1, 0(a0)
    beqz t1, __may_strlen_done
    addi a0, a0, 1
    addi t0, t0, 1
    j    __may_strlen_loop
__may_strlen_done:
    mv   a0, t0
    ret

__may_copy_bytes:
    beqz a0, __may_copy_bytes_null
    mv   t2, a0
    mv   t3, a1
    mv   a0, t3
    li   a7, 9
    ecall
    mv   t4, a0
    li   t5, 0
__may_copy_bytes_loop:
    bge  t5, t3, __may_copy_bytes_done
    lbu  t0, 0(t2)
    sb   t0, 0(t4)
    addi t2, t2, 1
    addi t4, t4, 1
    addi t5, t5, 1
    j    __may_copy_bytes_loop
__may_copy_bytes_done:
    ret
__may_copy_bytes_null:
    li   a0, 0
    ret

__may_copy_array:
    beqz a0, __may_copy_array_null
    mv   t2, a0
    lw   t3, 0(t2)
    addi t3, t3, 1
    slli t3, t3, 2
    mv   a0, t3
    li   a7, 9
    ecall
    mv   t4, a0
    li   t5, 0
__may_copy_array_loop:
    bge  t5, t3, __may_copy_array_done
    lw   t0, 0(t2)
    sw   t0, 0(t4)
    addi t2, t2, 4
    addi t4, t4, 4
    addi t5, t5, 4
    j    __may_copy_array_loop
__may_copy_array_done:
    ret
__may_copy_array_null:
    li   a0, 0
    ret

__may_strdup:
    beqz a0, __may_strdup_null
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s1, 8(sp)
    mv   s1, a0
    call __may_strlen
    addi a0, a0, 1
    mv   t3, a0
    li   a7, 9
    ecall
    mv   t4, a0
    mv   t2, s1
__may_strdup_loop:
    lbu  t0, 0(t2)
    sb   t0, 0(t4)
    beqz t0, __may_strdup_done
    addi t2, t2, 1
    addi t4, t4, 1
    j    __may_strdup_loop
__may_strdup_done:
    lw   ra, 12(sp)
    lw   s1, 8(sp)
    addi sp, sp, 16
    ret
__may_strdup_null:
    li   a0, 0
    ret
