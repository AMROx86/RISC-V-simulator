#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#define MEMORY_SIZE (64u * 1024u)

void load_program(uint8_t memory[]);

int8_t read_byte(uint32_t base, int32_t offset, uint8_t memory[]);

int16_t read_half(uint32_t base, int32_t offset, uint8_t memory[]);

int32_t read_word(uint32_t base, int32_t offset, uint8_t memory[]);

void write_byte(uint32_t base, int32_t offset, uint8_t memory[], uint8_t value);

void write_half(uint32_t base, int32_t offset, uint8_t memory[], uint16_t value);

void write_word(uint32_t base, int32_t offset, uint8_t memory[], uint32_t value);

#endif