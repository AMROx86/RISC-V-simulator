# Purpose: Print primes from 2 through 20 using trial division.
# Demonstrates: mul, rem, signed branches, loops, integer and char ecalls.
# Expected output: 2 3 5 7 11 13 17 19
# Registers: t0=candidate, t1=limit, t2=divisor, t4=divisor squared,
# t5=remainder, t6=whether this is the first printed prime.
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    li t0, 2
    li t1, 20
    li t6, 1
.Lcandidate:
    blt t1, t0, .Ldone
    li t2, 2
    # Once d*d exceeds n, no larger divisor needs checking.
.Ltest:
    mul t4, t2, t2
    blt t0, t4, .Lprint_prime
    rem t5, t0, t2
    beqz t5, .Lnext
    addi t2, t2, 1
    j .Ltest
.Lprint_prime:
    bnez t6, .Lfirst
    li a0, 32
    li a7, 11
    ecall
.Lfirst:
    li t6, 0
    mv a0, t0
    li a7, 1
    ecall
.Lnext:
    addi t0, t0, 1
    j .Lcandidate
.Ldone:
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
