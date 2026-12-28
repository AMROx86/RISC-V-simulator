#include <stdlib.h>
#include "exec_history.h"

void state_init(state_record *record) { record->prev = NULL; record->saved = (state_data){0}; }

void save_state(RV_sys *cpu, Decoded instruction)
{
    state_record *record = malloc(sizeof *record);
    if (record == NULL) exit(EXIT_FAILURE);

    state_init(record);

    // Save program counter value
    record->saved.PC_val = cpu->PC;

    // Save Console length
    record->saved.console_length = cpu->console.length;

    // Save overwitten memory before store instructions
    if (instruction.opcode == OP_STORE) {
        record->saved.memory_address = cpu->reg_x[instruction.rs1] + instruction.imm;
        switch (instruction.funct3) {
            case 0: 
                record->saved.overwritten_size = 1;
                record->saved.mem_data.byte = read_byte(0, record->saved.memory_address, cpu->memory); break;

            case 1: 
                record->saved.overwritten_size = 2; 
                record->saved.mem_data.half_word = read_half(0, record->saved.memory_address, cpu->memory); break;
            
            case 2: 
               record->saved.overwritten_size = 4;
               record->saved.mem_data.word = read_word(0, record->saved.memory_address, cpu->memory); break;

            default: free(record); return;
        }
    }
     
    // Save overwitten register
    else if (instruction.opcode != OP_BRANCH) {
        record->saved.rd = instruction.rd;
        record->saved.rd_value = cpu->reg_x[instruction.rd];
    }

    // Push to history list
    record->prev = cpu->history;
    cpu->history = record;
}

void discard_states(state_record *record)
{
    while (record != NULL)
    {
        state_record *previous = record->prev;
        free(record);
        record = previous;
    }
}