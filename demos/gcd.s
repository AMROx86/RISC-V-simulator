# Purpose: Find the greatest common divisor of 84 and 30.
# Demonstrates: rem, mv, conditional branches, integer ecalls.
# Expected output: gcd(84, 30) = 6
# Registers: t0=dividend/result, t1=divisor, t2=remainder.
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    li t0, 84
    li t1, 30
    # Each remainder reduces the second operand toward zero.
.Lgcd:
    beqz t1, .Ldone
    rem t2, t0, t1
    mv t0, t1
    mv t1, t2
    j .Lgcd
.Ldone:
    la a0, label
    li a7, 4
    ecall
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
.section .rodata
label:
    .asciz "gcd(84, 30) = "
