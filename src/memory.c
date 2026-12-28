#include "memory.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Load program binaries to memory
void load_program(uint8_t *memory)
{
    FILE *program = fopen("tests/test_program.bin", "rb");
    size_t program_size;

    if (program == NULL) {
        perror("test_program.bin");
        exit(EXIT_FAILURE);
    }

    if (fseek(program, 0, SEEK_END) != 0) {
        perror("test_program.bin");
        fclose(program);
        exit(EXIT_FAILURE);
    }

    program_size = (size_t)ftell(program);
    if (program_size > MEMORY_SIZE) {
        puts("Program is too large for simulated memory");
        fclose(program);
        exit(EXIT_FAILURE);
    }

    rewind(program);
    if (fread(memory, 1, program_size, program) != program_size) {
        perror("test_program.bin");
        fclose(program);
        exit(EXIT_FAILURE);
    }

    fclose(program);
}

// Helpers: Load from memory -------------------------------------------------------------------------------------
int8_t read_byte(uint32_t base, int32_t offset, uint8_t memory[])
{
    uint32_t address = base + (uint32_t)offset;
    if (address >= MEMORY_SIZE) { puts("Invalid memory address"); exit(EXIT_FAILURE); }
    return (int8_t)memory[address];
}

int16_t read_half(uint32_t base, int32_t offset, uint8_t memory[])
{
    uint32_t address = base + (uint32_t)offset;
    if (address > MEMORY_SIZE - 2) { puts("Invalid memory address"); exit(EXIT_FAILURE); }
    return (int16_t)( (uint16_t)memory[address]
                     |(uint16_t)memory[address + 1] << 8 );
}

int32_t read_word(uint32_t base, int32_t offset, uint8_t memory[])
{
    uint32_t address = base + (uint32_t)offset;
    if (address > MEMORY_SIZE - 4) { puts("Invalid memory address"); exit(EXIT_FAILURE); }
    return (int32_t)( (uint32_t)memory[address]
                     |(uint32_t)memory[address + 1] << 8
                     |(uint32_t)memory[address + 2] << 16
                     |(uint32_t)memory[address + 3] << 24);                     
}

// Helpers: write to memory ----------------------------------------------------------------------------------------------------
void write_byte(uint32_t base, int32_t offset, uint8_t memory[], uint8_t value)
{
    uint32_t address = base + (uint32_t)offset;
    if (address >= MEMORY_SIZE) { puts("Invalid memory address"); exit(EXIT_FAILURE); }
    memory[address] = value;
}

void write_half(uint32_t base, int32_t offset, uint8_t memory[], uint16_t value)
{
    uint32_t address = base + (uint32_t)offset;
    if (address > MEMORY_SIZE - 2) { puts("Invalid memory address"); exit(EXIT_FAILURE); }
    memcpy(&memory[address], &value, sizeof(value));
}

void write_word(uint32_t base, int32_t offset, uint8_t memory[], uint32_t value)
{
    uint32_t address = base + (uint32_t)offset;
    if (address > MEMORY_SIZE - 4) { puts("Invalid memory address"); exit(EXIT_FAILURE); }
    memcpy(&memory[address], &value, sizeof(value));
}
