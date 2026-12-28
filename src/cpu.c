#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"
#include "decode.h"
#include "execute.h"
#include "record_states.h"

void sys_init(RV_sys *cpu) { memset(cpu, 0, sizeof *cpu); }

void cpu_step(RV_sys *cpu)
{
    WORD instruction = (WORD)read_word(cpu->PC, 0, cpu->memory);
    Decoded decoded = decode(instruction);
    save_state(cpu, decoded);
    switch (decoded.opcode) {
        case OP_R:
            execute_R(cpu, decoded); break;
        case OP_LOAD: case OP_IMM: case OP_JALR:
            execute_I(cpu, decoded); break;
        case OP_STORE:
            execute_S(cpu, decoded); break;
        default: cpu->PC += 4; break;
    }
}

void cpu_prev(RV_sys *cpu)
{
    state_record *record = cpu->history;
    if (record == NULL) return;
    cpu->PC = record->saved.PC_val;
    if (record->saved.overwritten_size != 0)
        memcpy(&cpu->memory[record->saved.memory_address], &record->saved.mem_data, record->saved.overwritten_size);
    else if (record->saved.rd != 0)
        cpu->reg_x[record->saved.rd] = record->saved.rd_value;
    cpu->history = record->prev;
    free(record);
    cpu->reg_x[0] = 0;
}

void write_state(const RV_sys *cpu, const char *path, WORD memory_start)
{
    FILE *output = fopen(path, "w");
    if (output == NULL) return;
    if (memory_start > MEMORY_SIZE - MEMORY_VIEW_SIZE)
        memory_start = MEMORY_SIZE - MEMORY_VIEW_SIZE;
    fprintf(output, "PC: 0x%08x (%u)\n\nRegisters:\n", cpu->PC, cpu->PC);
    for (size_t index = 0; index < REGISTERS_NUM; index++)
        fprintf(output, "x%-2zu: 0x%08x (%d)%s", index, cpu->reg_x[index], (int32_t)cpu->reg_x[index], index % 2 == 1 ? "\n" : "    ");
    fprintf(output, "\nMemory (0x%08x - 0x%08x):", memory_start, memory_start + MEMORY_VIEW_SIZE - 1);
    for (size_t index = 0; index < MEMORY_VIEW_SIZE; index++) {
        if (index % 16 == 0) fprintf(output, "\n0x%08x: ", memory_start + (WORD)index);
        fprintf(output, "%02x ", cpu->memory[memory_start + index]);
    }
    fputc('\n', output);
    fclose(output);
}