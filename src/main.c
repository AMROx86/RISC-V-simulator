#include <stdio.h>

#include "cpu.h"
#include "display.h"
#include "program_loader.h"
#include "record_states.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s program.bin\n", argv[0]);
        return 1;
    }

    RV_sys cpu;
    sys_init(&cpu);

    if (load_program(cpu.memory, argv[1]) != 0)
    {
        fprintf(stderr, "Could not load program: %s\n", argv[1]);
        return 1;
    }

    int status = display_run(&cpu);
    discard_states(cpu.history);
    return status;
}
