#include "memory.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int8_t read_byte(uint32_t base, int32_t offset, uint8_t memory[])
{
    uint32_t address = base + (uint32_t)offset;
    if (address >= MEMORY_SIZE) {puts("Invalid memory address"); exit(EXIT_FAILURE);}
    return (int8_t)memory[address];
}

int16_t read_half(uint32_t base, int32_t offset, uint8_t memory[])
{
    uint32_t address = base + (uint32_t)offset;
    if (address >= MEMORY_SIZE) {puts("Invalid memory address"); exit(EXIT_FAILURE);}
    return (int16_t)( (uint16_t)memory[address]
                     |(uint16_t)memory[address + 1] << 8 );
}

int32_t read_word(uint32_t base, int32_t offset, uint8_t memory[])
{
    uint32_t address = base + (uint32_t)offset;
    if (address >= MEMORY_SIZE) {puts("Invalid memory address"); exit(EXIT_FAILURE);}
    return (int32_t)( (uint32_t)memory[address]
                     |(uint32_t)memory[address + 1] << 8
                     |(uint32_t)memory[address + 2] << 16
                     |(uint32_t)memory[address + 3] << 24);                     
}

