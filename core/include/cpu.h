#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include "console.h"
#include "memory.h"

#define REGISTERS_NUM 32
#define MEMORY_VIEW_SIZE 64u

typedef struct {
    uint32_t reg_x[REGISTERS_NUM]; // Register file
    uint32_t PC;                   // Program Counter
    uint8_t  memory[MEMORY_SIZE];  // Simulated Memory
    struct state_node *history;
    uint8_t is_halted;
    Console console;
}RV_sys;

typedef enum { STEP_OK, STEP_ILLEGAL, STEP_BAD_ADDRESS } step_result;

step_result cpu_step(RV_sys *cpu);
void cpu_prev(RV_sys *cpu);
void sys_init(RV_sys *cpu);

#endif