# Purpose: Exercise integer corner cases and the hardwired zero register.
# Demonstrates: x0 writes, slt/sltu, div/rem by zero, signed overflow.
# Expected output: x0=0; signed=1 unsigned=0; div0=-1 rem0=7;
# wrap=-2147483648
# Registers: t0/t1=operands, t2/t3=division results, t4/t5=comparisons.
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    la a0, xzero
    li a7, 4
    ecall
    addi zero, zero, 9
    li a0, 0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, -1
    slt t4, t0, zero
    sltu t5, t0, zero
    la a0, signed_label
    li a7, 4
    ecall
    mv a0, t4
    li a7, 1
    ecall
    la a0, unsigned_label
    li a7, 4
    ecall
    mv a0, t5
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    # RV32M defines division by zero without raising a trap.
    li t0, 7
    li t1, 0
    div t2, t0, t1
    rem t3, t0, t1
    la a0, div_label
    li a7, 4
    ecall
    mv a0, t2
    li a7, 1
    ecall
    la a0, rem_label
    li a7, 4
    ecall
    mv a0, t3
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 0x7fffffff
    addi t0, t0, 1
    la a0, wrap_label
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
xzero: .asciz "x0="
signed_label: .asciz "signed(-1<0)="
unsigned_label: .asciz " unsigned(-1<0)="
div_label: .asciz "div0="
rem_label: .asciz " rem0="
wrap_label: .asciz "wrap="
