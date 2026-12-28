#ifndef DECODE_H
#define DECODE_H

#include <stdint.h>
#include "cpu.h"

// opcode:
#define OP_LOAD   3
#define OP_IMM    19
#define OP_AUIPC  23
#define OP_STORE  35
#define OP_R      51
#define OP_LUI    55
#define OP_BRANCH 99
#define OP_JALR   103
#define OP_JAL    111
#define OP_SYSTEM 115

typedef struct 
{
    uint8_t opcode, rd, funct3, rs1, rs2, funct7;
    int32_t imm;
}Decoded;

Decoded decode(uint32_t instruction);

#endif