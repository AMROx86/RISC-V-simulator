#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "system.h"
#include "execute.h"

void sys_init(RV_sys *cpu)
{
    memset(cpu, 0, sizeof *cpu);
}

void load_program(RV_sys *cpu)
{
    FILE *program = fopen("test_program.bin", "rb");
    size_t program_size;

    if (program == NULL) {
        perror("test_program.bin");
        exit(EXIT_FAILURE);
    }

    if (fseek(program, 0, SEEK_END) != 0) {
        perror("test_program.bin");
        fclose(program);
        exit(EXIT_FAILURE);
    }

    program_size = (size_t)ftell(program);
    if (program_size > MEMORY_SIZE) {
        puts("Program is too large for simulated memory");
        fclose(program);
        exit(EXIT_FAILURE);
    }

    rewind(program);
    if (fread(cpu->memory, 1, program_size, program) != program_size) {
        perror("test_program.bin");
        fclose(program);
        exit(EXIT_FAILURE);
    }

    fclose(program);
}

void cpu_step(RV_sys *cpu)
{
    //(1) Fetch Instruction
    WORD instruction;
    memcpy(&instruction, &cpu->memory[cpu->PC], sizeof(instruction));

    //(2) extract opcode to determine instruction type
    uint8_t opcode = instruction & 0x7F; 
    
    //(3) Execute
    switch(opcode)
    {
        case 51: execute_R(cpu, instruction); break;
        case 3: case 19: execute_I(cpu, instruction); break;
        default: puts("Unsuported unstruction");
    }

    cpu->PC +=4;
}
