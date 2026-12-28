# Purpose: Sort five integers in place, then print them.
# Demonstrates: lw/sw, signed comparison, nested loops, integer ecalls.
# Expected output: 1 2 3 4 5
# Registers: t0=outer passes, t1=inner pairs, t3=array pointer,
# t4/t5=adjacent values, t2=print count.
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    # Each pass settles one value at the end of the array.
    li t0, 4
.Louter:
    mv t1, t0
    la t3, values
.Linner:
    lw t4, 0(t3)
    lw t5, 4(t3)
    bge t5, t4, .Lordered
    sw t5, 0(t3)
    sw t4, 4(t3)
.Lordered:
    addi t3, t3, 4
    addi t1, t1, -1
    bnez t1, .Linner
    addi t0, t0, -1
    bnez t0, .Louter
    la t3, values
    li t2, 5
.Lprint:
    lw a0, 0(t3)
    li a7, 1
    ecall
    addi t2, t2, -1
    beqz t2, .Lnewline
    li a0, 32
    li a7, 11
    ecall
    addi t3, t3, 4
    j .Lprint
.Lnewline:
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
.section .data
values:
    .word 5, 1, 4, 2, 3
