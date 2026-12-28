main:
 #initalize stack as highest address in simulator
 lui sp, 0x1
 #prepare arguments
 addi a0, zero, 2
 addi a1, zero, 3
 addi a2, zero, 4
 addi a3, zero, 5
 jal diffofsum
 #store return to memory
 addi sp, sp, -4
 sw a0, 0(sp)
 addi sp, sp, 4
 j done
 
diffofsum:
 #store registers in stack
 addi sp, sp, -12 #allocate memory in stack
 sw s3, 0(sp)
 sw t0, 4(sp)
 sw t1, 8(sp)
 
 add t0, a0, a1
 add t1, a2, a3
 sub s3, t0, t1
 add a0, zero, s3 #put return value at expected a0
 
 #restore register states from stack
 lw s3, 0(sp)
 lw t0, 4(sp)
 lw t1, 8(sp)
 addi sp, sp, 12 # deallocate
 
 jalr zero, ra, 0 
 
done:
addi a7, zero, 10
ecall