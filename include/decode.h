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

typedef struct 
{
    uint8_t opcode, rd, funct3, rs1, rs2, funct7;
    int32_t imm;
}Decoded;

Decoded decode(WORD instruction);
// Return the 7-bit opcode from bits 6:0.
uint8_t opcode(WORD instruction);

// Return the destination register index from bits 11:7.
uint8_t rd(WORD instruction);

// Return the 3-bit funct3 field from bits 14:12.
uint8_t funct3(WORD instruction);

// Return the first source register index from bits 19:15.
uint8_t rs1(WORD instruction);

// Return the second source register index from bits 24:20.
uint8_t rs2(WORD instruction);

// Return the 7-bit funct7 field from bits 31:25.
uint8_t funct7(WORD instruction);

// Return the sign-extended 12-bit I-type immediate.
int32_t imm_I(WORD instruction);

// Return the 5-bit unsigned shift amount from the I-type immediate or rs2 value;
int32_t shamt(WORD instruction);

// Return the sign-extended 12-bit S-type immediate.
int32_t imm_S(WORD instruction);

// Return the sign-extended 13-bit B-type branch immediate.
int32_t imm_B(WORD instruction);

// Return the 20-bit U-type immediate positioned in bits 31:12.
int32_t imm_U(WORD instruction);

// Return the sign-extended 21-bit J-type jump immediate.
int32_t imm_J(WORD instruction);

#endif