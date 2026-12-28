.text
.globl main
main:
    # Reserved opcode: the decoder cannot classify this 32-bit word.
    # cpu_step should report STEP_ILLEGAL at this instruction.
    .word 0xffffffff
