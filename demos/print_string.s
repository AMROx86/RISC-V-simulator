main:
    lui sp, 0x10

    la a0, message
    addi a7, zero, 4 # print string
    ecall

    la a0, message2
    addi a7, zero, 4
    ecall

    addi a7, zero, 10 # exit program
    ecall

.section .rodata
message:
    .asciz "Hello world!\n"    
message2:    
    .asciz "This is CS50!\n" 
