# Purpose: Compute and print factorial(5) using recursion.
# Demonstrates: jal/jalr, stack frames, lw/sw, mul, integer ecalls.
# Expected output: factorial(5) = 120
# Registers: a0=argument/result, t0=saved n after recursion, sp=stack,
# ra=return address (saved in each frame).
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    la a0, label
    li a7, 4
    ecall
    li a0, 5
    jal ra, factorial
    addi sp, sp, -4
    sw a0, 0(sp)
    la a0, equals
    li a7, 4
    ecall
    lw a0, 0(sp)
    addi sp, sp, 4
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
factorial:
    # Preserve caller state because recursion reuses a0 and ra.
    addi sp, sp, -8
    sw a0, 0(sp)
    sw ra, 4(sp)
    li t0, 1
    ble a0, t0, .Lbase
    addi a0, a0, -1
    jal ra, factorial
    lw t0, 0(sp)
    lw ra, 4(sp)
    addi sp, sp, 8
    mul a0, t0, a0
    jalr zero, 0(ra)
.Lbase:
    li a0, 1
    lw ra, 4(sp)
    addi sp, sp, 8
    jalr zero, 0(ra)
.section .rodata
label:
    .asciz "factorial(5)"
equals:
    .asciz " = "
