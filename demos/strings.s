# Purpose: Print a message and punctuation through different ecalls.
# Demonstrates: la, print-string (4), print-char (11).
# Expected output: RVISS says hello! followed by a newline.
# Registers: a0=string address or character, a7=ecall service number.
.section .text.startup
.globl _start
_start:
    lui sp, 0x10
    # The null-terminated message also exercises a relocated address.
    la a0, message
    li a7, 4
    ecall
    li a0, 33
    li a7, 11
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
.section .rodata
message:
    .asciz "RVISS says hello"
