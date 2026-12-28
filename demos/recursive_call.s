.data
    prompt: .asciiz "Enter a number: "
    output: .asciiz "\nFactorial result: "

.text
.globl main
main:
    lui sp, 0x80000

    # print prompt string
    li a0, 4          # Syscall 4: Print String
    la a1, prompt     # Argument in a1
    ecall
 
    # get input from user
    li a0, 0x130         # Syscall 5: Read Integer
    ecall 
    li a0, 0x131
    ecall
    mv a0, a1            # Input goes to a0
    jal factorial     # call factorial(user input)

    # save output in memory
    addi sp, sp, -4
    sw a0, 0(sp)

    # print the output text
    li a0, 4
    la a1, output
    ecall
 
    # print result
    lw a1, 0(sp)      # load result to a1 to get printed
    addi sp, sp, 4    
    li a0, 1          # Syscall 1: Print Integer
    ecall

    # exit program
    li a0, 10
    ecall

factorial:
    addi sp, sp, -8   
    sw a0, 4(sp)      
    sw ra, 0(sp)      
 
    addi t0, zero, 1  
    bge t0, a0, base_return  
 
    # prepare argument for factorial(n-1) 
    addi a0, a0, -1
    jal factorial
 
    # prepare for return
    lw t1, 4(sp) 
    lw ra, 0(sp) 
    addi sp, sp, 8 
    mul a0, t1, a0 
    jr ra
 
base_return:
    addi a0, zero, 1 
    lw ra, 0(sp)      
    addi sp, sp, 8   
    jr ra