#include <stdio.h>
#include <string.h>
#include "system.h"
#include "execute.h"

int main()
{
    RV_sys cpu;

    const uint8_t destinations[] = {
        1, 2, 3, 4, 11, 12, 13, 14, 15, 16, 17, 18, 19, 21, 22, 23, 24, 25,
        1, 2, 3, 4, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20
    };
    const size_t instruction_count = sizeof(destinations) / sizeof(destinations[0]);

    sys_init(&cpu);

    cpu.reg_x[5] = 10;
    cpu.reg_x[6] = 3;
    cpu.reg_x[7] = 0xfffffff0u;
    cpu.reg_x[8] = 16;
    cpu.reg_x[9] = 0x80000000u;
    cpu.reg_x[20] = 256;

    cpu.memory[256] = 0xfe;
    cpu.memory[257] = 0x80;
    cpu.memory[258] = 0x01;
    cpu.memory[259] = 0x7f;

    load_program(&cpu);

    for (size_t instruction_index = 0;
         instruction_index < instruction_count;
         instruction_index++) {
        WORD instruction;
        uint8_t destination = destinations[instruction_index];

        memcpy(&instruction, &cpu.memory[cpu.PC], sizeof(instruction));
        cpu_step(&cpu);
        printf("PC=%03u instruction=0x%08x x%u=0x%08x (%d)\n",
               cpu.PC - 4, instruction, destination, cpu.reg_x[destination],
               (int32_t)cpu.reg_x[destination]);
    }
}