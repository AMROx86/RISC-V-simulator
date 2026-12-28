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

static int bad_address(const RV_sys *cpu, Decoded instr)
{
    if (instr.opcode != OP_LOAD && instr.opcode != OP_STORE) return 0;

    uint32_t size = 1u << (instr.funct3 & 3u);
    uint32_t addr = cpu->reg_x[instr.rs1] + (uint32_t)instr.imm;
    return addr > MEMORY_SIZE - size;
}

step_result cpu_step(RV_sys *cpu)
{
    if (cpu->is_halted) return STEP_OK;

    // Fetch
    uint32_t instruction = (uint32_t)read_word(cpu->PC, 0, cpu->memory);
    
    // Decode
    Decoded decoded = decode(instruction);

    if (bad_address(cpu, decoded)) return STEP_BAD_ADDRESS;

    // Save state
    save_state(cpu, decoded);

    // Execute
    switch (decoded.opcode) {
        case OP_R:
            return execute_R(cpu, decoded);

        case OP_LOAD: case OP_IMM: case OP_JALR: case OP_SYSTEM:
            return execute_I(cpu, decoded);

        case OP_STORE:
            return execute_S(cpu, decoded);

        case OP_AUIPC: case OP_LUI:
            return execute_U(cpu, decoded);  
        
        case OP_BRANCH:
            return execute_B(cpu, decoded);
        
        case OP_JAL:
            return execute_J(cpu, decoded);   

        default:
            return STEP_ILLEGAL;
    }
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
