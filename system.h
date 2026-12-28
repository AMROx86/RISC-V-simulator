#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdint.h>
#include <stddef.h>
#include "memory.h"

#define REGISTERS_NUM 32

typedef uint8_t BYTE;
typedef uint16_t HALF_WORD;
typedef uint32_t WORD;

typedef struct {
    WORD reg_x[REGISTERS_NUM]; // Register file
    WORD PC;                   // Program Counter
    BYTE memory[MEMORY_SIZE];  // Simulated Memory
}RV_sys;

typedef struct {
    uint8_t rd;
    WORD rd_value; // destination register state  

    uint8_t rs1;
    WORD rs1_value; // source register state  
    
    uint8_t rs2;
    WORD rs2_value; // source register state  

    BYTE *memory_address; // address of which data will be overwritten on excution
    size_t size; // number of bytes overwritten
    union {
        BYTE byte;
        HALF_WORD half_word;
        WORD word;
    } data;
}state_data;

typedef struct state_node {
    struct state_node *prev;
    state_data data;
    struct state_node *next;
}state_record;

void cpu_step(RV_sys *cpu);
void sys_init(RV_sys *cpu);
void load_program(RV_sys *cpu);

#endif