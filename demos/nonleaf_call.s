main:
 # Initalize stack as highest address in simulator
 lui sp, 0x10000
 # Prepare arguments
 addi a0, zero, 8 #-> a 
 addi a1, zero, 10 #-> b

 jal ra, f1
 j done

f1: # int f1(int a, int b)
 # Allocate memory on stack (12 byte, 4+4 for integers +4 for ra)
 addi sp, sp, -20
 # Push preserved registers to stack
 sw ra, 16(sp)
 sw s2, 12(sp)
 sw s3, 8(sp)
 sw s4, 4(sp)
 sw s5, 0(sp)

 # save arguments in saved register to survive f2 call
 addi s2, a0, 0
 addi s3, a1, 0

 # make operations 
 add s5, a0, a1 # x = (a+b) 
 sub t0, a0, a1 # t = (a-b)
 mul s5, s5, t0 # x = (a+b)*(a-b)

 # for (int i = 0; i < a; i++) {x = x + f2(b+i);}
 addi s4, zero, 0
 for:
  bge s4, a0, return

  # Prepare argument register and call f2
  add a0, s3, s4
  jal ra, f2 # return address gets mutated that's why pushed to stack above
  add s5, s5, a0 # x = x + return value of f2(b+i), stored at a0

  addi s4, s4, 1 # i++ 
  j for

 return:
  add a0, zero, s5 # prepare a0 ,return register, with x , stored at s5
  # Restore preserved registers (pop from stack)
  lw ra, 16(sp)
  lw s2, 12(sp)
  lw s3, 8(sp)  
  lw s4, 4(sp)
  lw s5, 0(sp)
  addi sp, sp, 20

  jr ra #return

# int f2(int p) {int r = p + 5; return r + p;}
f2:
 addi t0, a0, 5  # r = p + 5
 add a0, t0, a0 # prepare return register (a0) = r + p
 jr ra #return
done: