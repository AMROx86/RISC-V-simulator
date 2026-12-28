# Purpose: Print the first eight Fibonacci numbers.
# Demonstrates: add, branches, integer and character ecalls.
# Expected output: 0 1 1 2 3 5 8 13
# Registers: t0=current, t1=next, t2=terms left, t3=temporary sum.
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    li t0, 0
    li t1, 1
    li t2, 8
    # A short fixed run keeps each recurrence easy to follow.
.Lloop:
    mv a0, t0
    li a7, 1
    ecall
    addi t2, t2, -1
    beqz t2, .Ldone
    li a0, 32
    li a7, 11
    ecall
    add t3, t0, t1
    mv t0, t1
    mv t1, t3
    j .Lloop
.Ldone:
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
