#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#define MEMORY_SIZE 64u*1024u

int8_t read_byte(uint32_t base, int32_t offset, uint8_t memory[]);

int16_t read_half(uint32_t base, int32_t offset, uint8_t memory[]);

int32_t read_word(uint32_t base, int32_t offset, uint8_t memory[]);

#endif