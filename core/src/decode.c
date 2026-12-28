#include "cpu.h"
#include "decode.h"

static uint8_t opcode(uint32_t instruction);
static uint8_t rd(uint32_t instruction);
static uint8_t funct3(uint32_t instruction);
static uint8_t rs1(uint32_t instruction);
static uint8_t rs2(uint32_t instruction);
static uint8_t funct7(uint32_t instruction);
static int32_t imm_I(uint32_t instruction);
static int32_t imm_S(uint32_t instruction);
static int32_t imm_B(uint32_t instruction);
static int32_t imm_U(uint32_t instruction);
static int32_t imm_J(uint32_t instruction);

Decoded decode(uint32_t instruction)
{
    uint8_t op = opcode(instruction);
    int32_t imm = 0;
    switch(op)
    {
        case OP_IMM:
            imm = imm_I(instruction); break;

        case OP_LOAD: case OP_JALR: 
            imm = imm_I(instruction); break;

        case OP_STORE:
            imm = imm_S(instruction); break;
        
        case OP_AUIPC: case OP_LUI:
            imm = imm_U(instruction); break;
         
        case OP_BRANCH:
            imm = imm_B(instruction); break;
            
        case OP_JAL:
            imm = imm_J(instruction); break;

        default: imm = 0;    
    }
    return (Decoded){
        .opcode = op,
        .rd = rd(instruction),
        .funct3 = funct3(instruction),
        .rs1 = rs1(instruction),
        .rs2 = rs2(instruction),
        .funct7 = funct7(instruction),
        .imm = imm
    };
}

// Field decoding -----------------------------------------------------------------------------------------------------------------
static uint8_t opcode(uint32_t instruction)
{
    // 7-bit 6:0
    return instruction & 0x7F;
}

static uint8_t rd(uint32_t instruction)
{
    // 5-bit 11:7
    return (instruction >> 7)  & 0x1F;
}

static uint8_t funct3(uint32_t instruction)
{
    // 3-bit 14:12
    return (instruction >> 12) & 0x07;
}

static uint8_t rs1(uint32_t instruction)
{
    // 5-bit 19:15
    return (instruction >> 15) & 0x1F;
}

static uint8_t rs2(uint32_t instruction)
{
    // 5-bit 19:15
    return (instruction >> 20) & 0x1F;
}

static uint8_t funct7(uint32_t instruction)
{
    // 7-bit 31:25
    return (instruction >> 25) & 0x7F;
}

// immediate extraction -------------------------------------------------------------------------------------------------
static int32_t imm_I(uint32_t instruction)
{
    // 12-bit signed | bits 11:0     |
    return (int32_t)instruction >> 20;
}

static int32_t imm_S(uint32_t instruction)
{
    // 12-bit
    return ((int32_t)instruction >> 20 & ~0x1F) | ((instruction >> 7) & 0x1F); 
}

static int32_t imm_B(uint32_t instruction)
{   // 13-bit signed |      bits   12, 10:5             | bit 11                      | bits 4:1                   | bit 0 always 0
    return (((int32_t) instruction >> 20) & 0xFFFFF7E0) | ((instruction & 0x80) << 4) | ((instruction >> 7) & 0x1E);
}

static int32_t imm_U(uint32_t instruction)
{
    // 20-bit | bits 31:12              |
    return (int32_t)instruction & ~0xFFF;
}

static int32_t imm_J(uint32_t instruction)
{
    // 21-bit signed | bits 20, 10:1                  | bit 11                       | bits 19:12             | bit 0 always 0
    return ((int32_t) instruction >> 20 & 0xFFF007FE) | ((instruction >> 9) & 0x800) | (instruction & 0xFF000);
}
