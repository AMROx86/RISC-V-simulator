#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stddef.h>
#include "memory.h"

#define REGISTERS_NUM 32
#define MEMORY_VIEW_SIZE 64u

typedef uint8_t BYTE;
typedef uint16_t HALF_WORD;
typedef uint32_t WORD;

typedef struct {
    WORD reg_x[REGISTERS_NUM]; // Register file
    WORD PC;                   // Program Counter
    BYTE memory[MEMORY_SIZE];  // Simulated Memory
    struct state_node *history;
}RV_sys;


void cpu_step(RV_sys *cpu);
void cpu_prev(RV_sys *cpu);
void sys_init(RV_sys *cpu);
void write_state(const RV_sys *cpu, const char *path, WORD memory_start);

#endif