# Purpose: Sum a small fixed array and print the result.
# Demonstrates: la, lw, add, pointer updates, loop branches.
# Expected output: sum = 22
# Registers: t0=array pointer, t1=elements left, t2=sum, t3=current value.
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    la t0, values
    li t1, 5
    li t2, 0
    # A count avoids relying on a sentinel value in the array.
.Lsum:
    lw t3, 0(t0)
    add t2, t2, t3
    addi t0, t0, 4
    addi t1, t1, -1
    bnez t1, .Lsum
    la a0, label
    li a7, 4
    ecall
    mv a0, t2
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
.section .rodata
label:
    .asciz "sum = "
.section .data
values:
    .word 4, 7, 1, 8, 2
