.data
    message: .asciz "\nFactorial of: "
    output:  .asciz "\nResult: "

.text
.globl main
main:
    lui sp, 0x10
    
    ## printf("\nFactorial of: ")
    la a0, message
    li a7, 4             #print string
    ecall

    li a0, 5             # Input goes to a0
    li a7, 1             # print integer
    ecall 
    jal factorial        # call factorial(a0 = 5) expected 120

    # save output in memory 
    addi sp, sp, -4
    sw a0, 0(sp)

    #print output text
    la a0, output  # string address at a0
    li a7, 4       # Syscall print string
    ecall
 
    lw a0, 0(sp)      # load result from memory to a0 to get printed
    addi sp, sp, 4    # free stack
    li a7, 1          # Syscall 1: Print Integer (printf("%d", result);
    ecall

    # exit program
    li a7, 10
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