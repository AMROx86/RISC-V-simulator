#include <stdint.h>
#include "execute.h"

static void advance(RV_sys *cpu) { cpu->PC += 4; cpu->reg_x[0] = 0; }

void execute_R(RV_sys *cpu, Decoded instr)
{
    WORD *regs = cpu->reg_x;
    uint32_t shamt = regs[instr.rs2] & 0x1f;

    if (instr.rd == 0) { advance(cpu); return; }
    
    if (instr.funct7 == 0) {
        switch (instr.funct3) {
            case 0: //add
                 regs[instr.rd] = regs[instr.rs1] + regs[instr.rs2]; break;
            case 1: //sll
                 regs[instr.rd] = regs[instr.rs1] << shamt; break;
            case 2: //slt 
                 regs[instr.rd] = (int32_t)regs[instr.rs1] < (int32_t)regs[instr.rs2]; break;
            case 3: //sltu
                 regs[instr.rd] = regs[instr.rs1] < regs[instr.rs2]; break;
            case 4: //xor
                 regs[instr.rd] = regs[instr.rs1] ^ regs[instr.rs2]; break;
            case 5: //srl
                 regs[instr.rd] = regs[instr.rs1] >> shamt; break;
            case 6: //or
                 regs[instr.rd] = regs[instr.rs1] | regs[instr.rs2]; break;
            case 7: //and
                 regs[instr.rd] = regs[instr.rs1] & regs[instr.rs2]; break;
            default:
                advance(cpu);
                return;
        }
    }   
    
    else if (instr.funct7 == 32)
    {
        switch(instr.funct3)
        {
            case 0: //sub
                regs[instr.rd] = regs[instr.rs1] - regs[instr.rs2]; break;
            case 5: //sra
                regs[instr.rd] = (int32_t)regs[instr.rs1] >> shamt; break;  
            default:
                advance(cpu);
                return;    
        }
    }

    if (instr.funct7 == 1) //Multiply instrs (RVM)
    {
        int32_t left_signed = (int32_t)regs[instr.rs1];
        int32_t right_signed = (int32_t)regs[instr.rs2];

        switch (instr.funct3) {
            case 0: //mul
                regs[instr.rd] = regs[instr.rs1] * regs[instr.rs2]; break;
            case 1: //mulh
                regs[instr.rd] = (WORD)(((int64_t)left_signed * right_signed) >> 32); break;
            case 2: //mulhsu
                regs[instr.rd] = (WORD)(((int64_t)left_signed * (uint64_t)regs[instr.rs2]) >> 32); break;
            case 3: //mulhu
                regs[instr.rd] = (WORD)(((uint64_t)regs[instr.rs1] * regs[instr.rs2]) >> 32); break;
            case 4: //div
                regs[instr.rd] = (right_signed == 0)? UINT32_MAX 
                    : (left_signed == INT32_MIN && right_signed == -1 ? (WORD)INT32_MIN : (WORD)(left_signed / right_signed));
                break;
            case 5: //divu
                regs[instr.rd] = (regs[instr.rs2] == 0)? UINT32_MAX : regs[instr.rs1] / regs[instr.rs2]; break;
            case 6: //rem
                regs[instr.rd] = right_signed == 0 ? (WORD)left_signed
                    : ((left_signed == INT32_MIN && right_signed == -1)? 0 : (WORD)(left_signed % right_signed));
                break;
            case 7: //remu
                regs[instr.rd] = (regs[instr.rs2] == 0)? regs[instr.rs1] : regs[instr.rs1] % regs[instr.rs2]; break;
            default:
                advance(cpu);
                return;
        }
    }  
    advance(cpu);
    return;
}

void execute_I(RV_sys *cpu, Decoded instr)
{
    WORD *regs = cpu->reg_x;
    uint32_t shamt = (uint32_t)instr.imm & 0x1f;

    if (instr.rd == 0) { advance(cpu); return; }

    if (instr.opcode == OP_LOAD) {
        switch (instr.funct3) {
            case 0: //load byte
                regs[instr.rd] = (uint32_t)(int32_t)read_byte(regs[instr.rs1], instr.imm, cpu->memory); break;
            case 1: //load half
                regs[instr.rd] = (uint32_t)(int32_t)read_half(regs[instr.rs1], instr.imm, cpu->memory); break;
            case 2: //load word
                regs[instr.rd] = (uint32_t)read_word(regs[instr.rs1], instr.imm, cpu->memory); break;
            case 4: //load byte unsiged
                regs[instr.rd] = (uint8_t)read_byte(regs[instr.rs1], instr.imm, cpu->memory); break;
            case 5: //load half unsigned
                regs[instr.rd] = (uint16_t)read_half(regs[instr.rs1], instr.imm, cpu->memory); break;
            default:
                advance(cpu);
                return;
        }
    } else if (instr.opcode == OP_IMM) {
        switch (instr.funct3) {
            case 0: //addi
                regs[instr.rd] = regs[instr.rs1] + instr.imm; break;
            case 1: //slli
                regs[instr.rd] = regs[instr.rs1] << shamt; break;
            case 2: //slti
                regs[instr.rd] = (int32_t)regs[instr.rs1] < (int32_t)instr.imm; break;
            case 3: //sltiu
                regs[instr.rd] = regs[instr.rs1] < (uint32_t)instr.imm; break;
            case 4: //xori
                regs[instr.rd] = regs[instr.rs1] ^ instr.imm; break;
            case 5: //srai / srli 
                regs[instr.rd] = (instr.funct7 == 32)? (uint32_t)((int32_t)regs[instr.rs1] >> shamt) : regs[instr.rs1] >> shamt; break;
            case 6: //ori
                regs[instr.rd] = regs[instr.rs1] | instr.imm; break;
            case 7: //andi
                regs[instr.rd] = regs[instr.rs1] & instr.imm; break;
            default:
                advance(cpu);
                return;
        }
    } 
    
    else if (instr.opcode == OP_JALR) //jump and link register (jalr)
    {
        regs[instr.rd] = cpu->PC + 4;
        cpu->PC = (regs[instr.rs1] + (WORD)instr.imm) & ~1u;

        return;
    } 
    else {return;} 
    advance(cpu);
    return;
}

void execute_S(RV_sys *cpu, Decoded instr)
{
    switch (instr.funct3) {
        case 0://sb 
            write_byte(cpu->reg_x[instr.rs1], instr.imm, cpu->memory, cpu->reg_x[instr.rs2]); break;
        case 1://sh 
            write_half(cpu->reg_x[instr.rs1], instr.imm, cpu->memory, cpu->reg_x[instr.rs2]); break;
        case 2://sw 
            write_word(cpu->reg_x[instr.rs1], instr.imm, cpu->memory, cpu->reg_x[instr.rs2]); break;
        default:
            advance(cpu);
            return;
    }
    advance(cpu);
}

void execute_U(RV_sys *cpu, Decoded instr)
{
    uint8_t opcode = instr.opcode;
    if (opcode == OP_AUIPC)
    {
        cpu->reg_x[instr.rd] = cpu->PC + (WORD)instr.imm;
    }
    else if(opcode == OP_LUI)
    {
       cpu->reg_x[instr.rd] = (WORD)instr.imm; 
    }
    advance(cpu);
    return;
}

void execute_B(RV_sys *cpu, Decoded instr)
{
    int32_t rs1 = (int32_t)cpu->reg_x[instr.rs1];
    int32_t rs2 = (int32_t)cpu->reg_x[instr.rs2];

    switch(instr.funct3)
    {
        case 0: //beq
            cpu->PC = (rs1 == rs2)? cpu->PC + instr.imm : cpu->PC + 4; break; 
        case 1: //bne
            cpu->PC = (rs1 != rs2)? cpu->PC + instr.imm : cpu->PC + 4; break; 
        case 4: //blt
            cpu->PC = (rs1 < rs2)? cpu->PC + instr.imm : cpu->PC + 4; break; 
        case 5: //bge
            cpu->PC = (rs1 >= rs2)? cpu->PC + instr.imm : cpu->PC + 4; break; 
        case 6: //bltu
            cpu->PC = ((uint32_t)rs1 <  (uint32_t)rs2)? cpu->PC + instr.imm : cpu->PC + 4; break; 
        case 7: //bgeu
            cpu->PC = ((uint32_t)rs1 >= (uint32_t)rs2)? cpu->PC + instr.imm : cpu->PC + 4; break; 
        default:
            advance(cpu);
            return;    
    }
}

void execute_J(RV_sys *cpu, Decoded instr)
{
    if (instr.rd == 0) { advance(cpu); return; }

    cpu->reg_x[instr.rd] = cpu->PC + 4;
    cpu->PC = cpu->PC + instr.imm; //PC = JTA
    return;
}
