#include "cpu.h"
#include "decode.h"

typedef struct {
    WORD PC_val;  // program_counter

    uint8_t rd;
    WORD rd_value; // destination register state  
 
    uint32_t memory_address; // address, in simulated memory, of which data will be overwritten on excution
    size_t overwritten_size; // number of bytes overwritten
    union {
        BYTE byte;
        HALF_WORD half_word;
        WORD word;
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