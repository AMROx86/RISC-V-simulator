.text
.globl main
main:
    # Put 65536 (just outside the 64 KiB memory) into a register.
    lui sp, 0x10

    # lw is 4 bytes, and address 65536 is outside simulator memory.
    # cpu_step should report STEP_BAD_ADDRESS before this load executes.
    lw a0, 0(sp)
