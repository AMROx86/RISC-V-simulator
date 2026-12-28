#ifndef EXEC_HISTORY_H
#define EXEC_HISTORY_H

#include "cpu.h"
#include "decode.h"

typedef struct {
    uint32_t PC_val;  // program_counter

    uint8_t rd;
    uint32_t rd_value; // destination register state  

    size_t console_length;
 
    uint32_t memory_address; // address, in simulated memory, of which data will be overwritten on excution
    size_t overwritten_size; // number of bytes overwritten
    union {
        uint8_t  byte;
        uint16_t half_word;
        uint32_t word;
    } mem_data;
}state_data;

typedef struct state_node {
    struct state_node *prev;
    state_data saved;
}state_record;



//Initialize state node
void state_init(state_record *ptr);

//Save to-be-overwritten data before the next instruction (takes next instruction as its first argument) 
void save_state(RV_sys *cpu, Decoded instr);
void discard_states(state_record *record_head);

#endif