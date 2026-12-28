#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"
#include "decode.h"
#include "execute.h"
#include "exec_history.h"

void sys_init(RV_sys *cpu)
{ 
    memset(cpu, 0, sizeof *cpu);
    console_init(&cpu->console);
}

void cpu_step(RV_sys *cpu)
{
    if (cpu->is_halted) return;

    // Fetch
    uint32_t instruction = (uint32_t)read_word(cpu->PC, 0, cpu->memory);
    
    // Decode
    Decoded decoded = decode(instruction);

    // Save state
    save_state(cpu, decoded);

    // Execute
    switch (decoded.opcode) {
        case OP_R:
            execute_R(cpu, decoded); break;

        case OP_LOAD: case OP_IMM: case OP_JALR: case OP_SYSTEM:
            execute_I(cpu, decoded); break;

        case OP_STORE:
            execute_S(cpu, decoded); break;

        case OP_AUIPC: case OP_LUI:
            execute_U(cpu, decoded); break;  
        
        case OP_BRANCH:
           execute_B(cpu, decoded); break;
        
        case OP_JAL:
           execute_J(cpu, decoded); break;   

        default: cpu->PC += 4; break;
    }

    return;
}

void cpu_prev(RV_sys *cpu)
{
    cpu->is_halted = 0;
    state_node *record = cpu->history;

    if (record == NULL) return;

    cpu->PC = record->saved.PC_val; // Restore PC value
    console_truncate(&cpu->console, record->saved.console_length); // Restore Console state

    // Restore overwritten memory
    if (record->saved.overwritten_size != 0)
    {
        memcpy(&cpu->memory[record->saved.memory_address], &record->saved.mem_data, record->saved.overwritten_size);
    }
    //Restore overwritten register
    else if (record->saved.rd != 0)
    {
        cpu->reg_x[record->saved.rd] = record->saved.rd_value;
    }

    // change history head pointer and delete node 
    cpu->history = record->prev;
    free(record);

    cpu->reg_x[0] = 0;
    return;
}
