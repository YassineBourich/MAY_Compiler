.data
_str_1: .asciz "\n"
_str_2: .asciz "bad\n"
_str_3: .asciz "short-circuit ok\n"
_str_4: .asciz "abc"
_str_5: .asciz "strings equal\n"
_str_6: .asciz "matched 2\n"
_str_7: .asciz "other\n"
_g_s2_32: .word 0
_g_s1_31: .word 0
_g_np_30: .word 0
_g_arr2_29: .word 0
_g_arr1_28: .word 0
_g_p2_27: .word 0
_g_p1_26: .word 0
_g_q_25: .word 0

.text
.globl main

main:
    addi sp, sp, -144
    sw   ra, 140(sp)
    sw   s0, 136(sp)
    addi s0, sp, 144
    li   a0, 8
    li   a7, 9
    ecall
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    li   t1, 0
    sw   t1, 0(t0)
    lw   t0, -12(s0)
    li   t1, 0
    sw   t1, 4(t0)
    lw   t0, -12(s0)
    la   t6, _g_q_25
    sw   t0, 0(t6)
    la   t6, _g_q_25
    lw   t0, 0(t6)
    li   t1, 42
    sw   t1, 0(t0)
    la   t6, _g_q_25
    lw   t0, 0(t6)
    lw   t0, 0(t0)
    sw   t0, -16(s0)
    lw   a0, -16(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    li   a0, 8
    li   a7, 9
    ecall
    sw   a0, -20(s0)
    lw   t0, -20(s0)
    li   t1, 1
    sw   t1, 0(t0)
    lw   t0, -20(s0)
    li   t1, 2
    sw   t1, 4(t0)
    lw   a0, -20(s0)
    li   a1, 8
    call __may_copy_bytes
    la   t6, _g_p1_26
    sw   a0, 0(t6)
    la   t6, _g_p1_26
    lw   a0, 0(t6)
    li   a1, 8
    call __may_copy_bytes
    la   t6, _g_p2_27
    sw   a0, 0(t6)
    la   t6, _g_p2_27
    lw   t0, 0(t6)
    li   t1, 99
    sw   t1, 0(t0)
    la   t6, _g_p1_26
    lw   t0, 0(t6)
    lw   t0, 0(t0)
    sw   t0, -24(s0)
    lw   a0, -24(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    li   a0, 16
    li   a7, 9
    ecall
    sw   a0, -28(s0)
    lw   t0, -28(s0)
    li   t1, 3
    sw   t1, 0(t0)
    lw   t0, -28(s0)
    li   t1, 10
    sw   t1, 4(t0)
    lw   t0, -28(s0)
    li   t1, 20
    sw   t1, 8(t0)
    lw   t0, -28(s0)
    li   t1, 30
    sw   t1, 12(t0)
    lw   a0, -28(s0)
    call __may_copy_array
    la   t6, _g_arr1_28
    sw   a0, 0(t6)
    la   t6, _g_arr1_28
    lw   a0, 0(t6)
    call __may_copy_array
    sw   a0, -32(s0)
    lw   t0, -32(s0)
    mv   a0, t0
    call func_bump_first_11
    sw   a0, -36(s0)
    lw   a0, -36(s0)
    call __may_copy_array
    la   t6, _g_arr2_29
    sw   a0, 0(t6)
    li   t0, 0
    li   t1, 4
    mul  t0, t0, t1
    sw   t0, -40(s0)
    lw   t0, -40(s0)
    li   t1, 4
    add  t0, t0, t1
    sw   t0, -44(s0)
    la   t6, _g_arr1_28
    lw   t0, 0(t6)
    lw   t1, -44(s0)
    add  t0, t0, t1
    sw   t0, -48(s0)
    lw   t0, -48(s0)
    lw   t0, 0(t0)
    sw   t0, -52(s0)
    lw   a0, -52(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    li   t0, 0
    li   t1, 4
    mul  t0, t0, t1
    sw   t0, -56(s0)
    lw   t0, -56(s0)
    li   t1, 4
    add  t0, t0, t1
    sw   t0, -60(s0)
    la   t6, _g_arr2_29
    lw   t0, 0(t6)
    lw   t1, -60(s0)
    add  t0, t0, t1
    sw   t0, -64(s0)
    lw   t0, -64(s0)
    lw   t0, 0(t0)
    sw   t0, -68(s0)
    lw   a0, -68(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    li   t0, 1
    mv   a0, t0
    li   t0, 2
    mv   a1, t0
    li   t0, 3
    mv   a2, t0
    li   t0, 4
    mv   a3, t0
    li   t0, 5
    mv   a4, t0
    li   t0, 6
    mv   a5, t0
    li   t0, 7
    mv   a6, t0
    li   t0, 8
    mv   a7, t0
    li   t0, 9
    sw   t0, 0(sp)
    li   t0, 10
    sw   t0, 4(sp)
    call func_sum10_10
    sw   a0, -72(s0)
    lw   a0, -72(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    li   t0, 4
    mv   a0, t0
    call func_is_even_8
    sw   a0, -76(s0)
    lw   a0, -76(s0)
    li   a7, 1
    ecall
    la   a0, _str_1
    li   a7, 4
    ecall
    li   a0, 0
    li   a1, 8
    call __may_copy_bytes
    la   t6, _g_np_30
    sw   a0, 0(t6)
    li   t0, 0
    sw   t0, -80(s0)
    la   t6, _g_np_30
    lw   t0, 0(t6)
    li   t1, 0
    sub  t0, t0, t1
    snez t0, t0
    sw   t0, -84(s0)
    lw   t0, -84(s0)
    beqz t0, .L3
    la   t6, _g_np_30
    lw   t0, 0(t6)
    lw   t0, 0(t0)
    sw   t0, -88(s0)
    lw   t0, -88(s0)
    li   t1, 0
    slt  t0, t1, t0
    sw   t0, -92(s0)
    lw   t0, -92(s0)
    beqz t0, .L3
    li   t0, 1
    sw   t0, -80(s0)
.L3:
    lw   t0, -80(s0)
    beqz t0, .L2
    la   a0, _str_2
    li   a7, 4
    ecall
    j    .L1
.L2:
.L1:
    li   t0, 1
    sw   t0, -96(s0)
    li   t0, 1
    bnez t0, .L6
    la   t6, _g_np_30
    lw   t0, 0(t6)
    lw   t0, 0(t0)
    sw   t0, -100(s0)
    lw   t0, -100(s0)
    li   t1, 0
    slt  t0, t1, t0
    sw   t0, -104(s0)
    lw   t0, -104(s0)
    bnez t0, .L6
    li   t0, 0
    sw   t0, -96(s0)
.L6:
    lw   t0, -96(s0)
    beqz t0, .L5
    la   a0, _str_3
    li   a7, 4
    ecall
    j    .L4
.L5:
.L4:
    la   a0, _str_4
    call __may_strdup
    la   t6, _g_s1_31
    sw   a0, 0(t6)
    la   a0, _str_4
    call __may_strdup
    la   t6, _g_s2_32
    sw   a0, 0(t6)
    la   t6, _g_s1_31
    lw   a0, 0(t6)
    la   t6, _g_s2_32
    lw   a1, 0(t6)
    call __may_streq
    sw   a0, -108(s0)
    lw   t0, -108(s0)
    beqz t0, .L8
    la   a0, _str_5
    li   a7, 4
    ecall
    j    .L7
.L8:
.L7:
    la   t6, _g_p1_26
    lw   t0, 0(t6)
    lw   t0, 0(t0)
    sw   t0, -112(s0)
    lw   t0, -112(s0)
    li   t1, 1
    add  t0, t0, t1
    sw   t0, -116(s0)
    lw   t0, -116(s0)
    li   t1, 2
    sub  t0, t0, t1
    seqz t0, t0
    sw   t0, -120(s0)
    lw   t0, -120(s0)
    bnez t0, .L10
    j    .L11
.L10:
    la   a0, _str_6
    li   a7, 4
    ecall
    j    .L9
.L11:
    la   a0, _str_7
    li   a7, 4
    ecall
.L9:
.Lfunc_end_0:
    li   a7, 10
    ecall

func_is_even_8:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    li   t1, 0
    sub  t0, t0, t1
    seqz t0, t0
    sw   t0, -16(s0)
    lw   t0, -16(s0)
    beqz t0, .L13
    li   a0, 1
    j    .Lfunc_end_8
    j    .L12
.L13:
.L12:
    lw   t0, -12(s0)
    li   t1, 1
    sub  t0, t0, t1
    sw   t0, -20(s0)
    lw   t0, -20(s0)
    mv   a0, t0
    call func_is_odd_9
    sw   a0, -24(s0)
    lw   a0, -24(s0)
    j    .Lfunc_end_8
.Lfunc_end_8:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_is_odd_9:
    addi sp, sp, -32
    sw   ra, 28(sp)
    sw   s0, 24(sp)
    addi s0, sp, 32
    sw   a0, -12(s0)
    lw   t0, -12(s0)
    li   t1, 0
    sub  t0, t0, t1
    seqz t0, t0
    sw   t0, -16(s0)
    lw   t0, -16(s0)
    beqz t0, .L15
    li   a0, 0
    j    .Lfunc_end_9
    j    .L14
.L15:
.L14:
    lw   t0, -12(s0)
    li   t1, 1
    sub  t0, t0, t1
    sw   t0, -20(s0)
    lw   t0, -20(s0)
    mv   a0, t0
    call func_is_even_8
    sw   a0, -24(s0)
    lw   a0, -24(s0)
    j    .Lfunc_end_9
.Lfunc_end_9:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 32
    ret

func_sum10_10:
    addi sp, sp, -96
    sw   ra, 92(sp)
    sw   s0, 88(sp)
    addi s0, sp, 96
    sw   a0, -12(s0)
    sw   a1, -16(s0)
    sw   a2, -20(s0)
    sw   a3, -24(s0)
    sw   a4, -28(s0)
    sw   a5, -32(s0)
    sw   a6, -36(s0)
    sw   a7, -40(s0)
    lw   t0, 0(s0)
    sw   t0, -44(s0)
    lw   t0, 4(s0)
    sw   t0, -48(s0)
    lw   t0, -12(s0)
    lw   t1, -16(s0)
    add  t0, t0, t1
    sw   t0, -52(s0)
    lw   t0, -52(s0)
    lw   t1, -20(s0)
    add  t0, t0, t1
    sw   t0, -56(s0)
    lw   t0, -56(s0)
    lw   t1, -24(s0)
    add  t0, t0, t1
    sw   t0, -60(s0)
    lw   t0, -60(s0)
    lw   t1, -28(s0)
    add  t0, t0, t1
    sw   t0, -64(s0)
    lw   t0, -64(s0)
    lw   t1, -32(s0)
    add  t0, t0, t1
    sw   t0, -68(s0)
    lw   t0, -68(s0)
    lw   t1, -36(s0)
    add  t0, t0, t1
    sw   t0, -72(s0)
    lw   t0, -72(s0)
    lw   t1, -40(s0)
    add  t0, t0, t1
    sw   t0, -76(s0)
    lw   t0, -76(s0)
    lw   t1, -44(s0)
    add  t0, t0, t1
    sw   t0, -80(s0)
    lw   t0, -80(s0)
    lw   t1, -48(s0)
    add  t0, t0, t1
    sw   t0, -84(s0)
    lw   a0, -84(s0)
    j    .Lfunc_end_10
.Lfunc_end_10:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 96
    ret

func_bump_first_11:
    addi sp, sp, -64
    sw   ra, 60(sp)
    sw   s0, 56(sp)
    addi s0, sp, 64
    sw   a0, -12(s0)
    li   t0, 0
    li   t1, 4
    mul  t0, t0, t1
    sw   t0, -16(s0)
    lw   t0, -16(s0)
    li   t1, 4
    add  t0, t0, t1
    sw   t0, -20(s0)
    lw   t0, -12(s0)
    lw   t1, -20(s0)
    add  t0, t0, t1
    sw   t0, -24(s0)
    li   t0, 0
    li   t1, 4
    mul  t0, t0, t1
    sw   t0, -28(s0)
    lw   t0, -28(s0)
    li   t1, 4
    add  t0, t0, t1
    sw   t0, -32(s0)
    lw   t0, -12(s0)
    lw   t1, -32(s0)
    add  t0, t0, t1
    sw   t0, -36(s0)
    lw   t0, -36(s0)
    lw   t0, 0(t0)
    sw   t0, -40(s0)
    lw   t0, -40(s0)
    li   t1, 100
    add  t0, t0, t1
    sw   t0, -44(s0)
    lw   t0, -24(s0)
    lw   t1, -44(s0)
    sw   t1, 0(t0)
    lw   a0, -12(s0)
    call __may_copy_array
    sw   a0, -48(s0)
    lw   a0, -48(s0)
    j    .Lfunc_end_11
.Lfunc_end_11:
    lw   ra, -4(s0)
    lw   s0, -8(s0)
    addi sp, sp, 64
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

__may_streq:
    beq  a0, a1, __may_streq_true
    beqz a0, __may_streq_false
    beqz a1, __may_streq_false
__may_streq_loop:
    lbu  t0, 0(a0)
    lbu  t1, 0(a1)
    bne  t0, t1, __may_streq_false
    beqz t0, __may_streq_true
    addi a0, a0, 1
    addi a1, a1, 1
    j    __may_streq_loop
__may_streq_true:
    li   a0, 1
    ret
__may_streq_false:
    li   a0, 0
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
