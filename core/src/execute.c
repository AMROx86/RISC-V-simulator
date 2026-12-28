#include <stdint.h>
#include "execute.h"
#include "trap_handler.h"

static void advance(RV_sys *cpu) { cpu->PC += 4; }

static void write_reg(RV_sys *cpu, uint8_t reg_num, uint32_t value)
{
    if (reg_num == 0) return;   //x0 (zero) register hardwired to zero
    cpu->reg_x[reg_num] = value;
    return;
}

step_result execute_R(RV_sys *cpu, Decoded instr)
{
    if (instr.funct7 != 0 && instr.funct7 != 1 && instr.funct7 != 32)
        return STEP_ILLEGAL;

    uint32_t *regs = cpu->reg_x;
    uint32_t shamt = regs[instr.rs2] & 0x1f;
    
    if (instr.funct7 == 0) {
        switch (instr.funct3) {
            case 0: //add
                 write_reg(cpu, instr.rd, regs[instr.rs1] + regs[instr.rs2]); break;
            case 1: //sll
                 write_reg(cpu, instr.rd, regs[instr.rs1] << shamt); break;
            case 2: //slt 
                 write_reg(cpu, instr.rd, (int32_t)regs[instr.rs1] < (int32_t)regs[instr.rs2]); break;
            case 3: //sltu
                 write_reg(cpu, instr.rd, regs[instr.rs1] < regs[instr.rs2]); break;
            case 4: //xor
                 write_reg(cpu, instr.rd, regs[instr.rs1] ^ regs[instr.rs2]); break;
            case 5: //srl
                 write_reg(cpu, instr.rd, regs[instr.rs1] >> shamt); break;
            case 6: //or
                 write_reg(cpu, instr.rd, regs[instr.rs1] | regs[instr.rs2]); break;
            case 7: //and
                 write_reg(cpu, instr.rd, regs[instr.rs1] & regs[instr.rs2]); break;
            default:
                return STEP_ILLEGAL;
        }
    }   
    
    else if (instr.funct7 == 32)
    {
        switch(instr.funct3)
        {
            case 0: //sub
                write_reg(cpu, instr.rd, regs[instr.rs1] - regs[instr.rs2]); break;
            case 5: //sra
                write_reg(cpu, instr.rd, (int32_t)regs[instr.rs1] >> shamt); break;  
            default:
                return STEP_ILLEGAL;
        }
    }

    if (instr.funct7 == 1) //Multiply instrs (RVM)
    {
        int32_t left_signed = (int32_t)regs[instr.rs1];
        int32_t right_signed = (int32_t)regs[instr.rs2];

        switch (instr.funct3) {
            case 0: //mul
                write_reg(cpu, instr.rd, regs[instr.rs1] * regs[instr.rs2]); break;
            case 1: //mulh
                write_reg(cpu, instr.rd, (uint32_t)(((int64_t)left_signed * right_signed) >> 32)); break;
            case 2: //mulhsu
                write_reg(cpu, instr.rd, (uint32_t)(((int64_t)left_signed * (uint64_t)regs[instr.rs2]) >> 32)); break;
            case 3: //mulhu
                write_reg(cpu, instr.rd, (uint32_t)(((uint64_t)regs[instr.rs1] * regs[instr.rs2]) >> 32)); break;
            case 4: //div
                write_reg(cpu, instr.rd, (right_signed == 0)? UINT32_MAX 
                    : (left_signed == INT32_MIN && right_signed == -1 ? (uint32_t)INT32_MIN : (uint32_t)(left_signed / right_signed)));
                break;
            case 5: //divu
                write_reg(cpu, instr.rd, (regs[instr.rs2] == 0)? UINT32_MAX : regs[instr.rs1] / regs[instr.rs2]); break;
            case 6: //rem
                write_reg(cpu, instr.rd, right_signed == 0 ? (uint32_t)left_signed
                    : ((left_signed == INT32_MIN && right_signed == -1)? 0 : (uint32_t)(left_signed % right_signed)));
                break;
            case 7: //remu
                write_reg(cpu, instr.rd, (regs[instr.rs2] == 0)? regs[instr.rs1] : regs[instr.rs1] % regs[instr.rs2]); break;
            default:
                return STEP_ILLEGAL;
        }
    }  
    advance(cpu);
    return STEP_OK;
}

step_result execute_I(RV_sys *cpu, Decoded instr)
{
    uint32_t *regs = cpu->reg_x;
    uint32_t shamt = (uint32_t)instr.imm & 0x1f;

    if (instr.opcode == OP_LOAD) {
        switch (instr.funct3) {
            case 0: //load byte
                write_reg(cpu, instr.rd, (uint32_t)(int32_t)read_byte(regs[instr.rs1], instr.imm, cpu->memory)); break;
            case 1: //load half
                write_reg(cpu, instr.rd, (uint32_t)(int32_t)read_half(regs[instr.rs1], instr.imm, cpu->memory)); break;
            case 2: //load word
                write_reg(cpu, instr.rd, (uint32_t)read_word(regs[instr.rs1], instr.imm, cpu->memory)); break;
            case 4: //load byte unsigned
                write_reg(cpu, instr.rd, (uint8_t)read_byte(regs[instr.rs1], instr.imm, cpu->memory)); break;
            case 5: //load half unsigned
                write_reg(cpu, instr.rd, (uint16_t)read_half(regs[instr.rs1], instr.imm, cpu->memory)); break;
            default:
                return STEP_ILLEGAL;
        }
    } else if (instr.opcode == OP_IMM) {
        switch (instr.funct3) {
            case 0: //addi
                write_reg(cpu, instr.rd, regs[instr.rs1] + instr.imm); break;
            case 1: //slli
                if (instr.funct7 != 0) return STEP_ILLEGAL;
                write_reg(cpu, instr.rd, regs[instr.rs1] << shamt); break;
            case 2: //slti
                write_reg(cpu, instr.rd, (int32_t)regs[instr.rs1] < (int32_t)instr.imm); break;
            case 3: //sltiu
                write_reg(cpu, instr.rd, regs[instr.rs1] < (uint32_t)instr.imm); break;
            case 4: //xori
                write_reg(cpu, instr.rd, regs[instr.rs1] ^ instr.imm); break;
            case 5: //srai / srli 
                if (instr.funct7 != 0 && instr.funct7 != 32) return STEP_ILLEGAL;
                write_reg(cpu, instr.rd, (instr.funct7 == 32)? (uint32_t)((int32_t)regs[instr.rs1] >> shamt) : regs[instr.rs1] >> shamt); break;
            case 6: //ori
                write_reg(cpu, instr.rd, regs[instr.rs1] | instr.imm); break;
            case 7: //andi
                write_reg(cpu, instr.rd, regs[instr.rs1] & instr.imm); break;
            default:
                return STEP_ILLEGAL;
        }
    } 
    
    else if (instr.opcode == OP_JALR) //jump and link register (jalr)
    {
        uint32_t target = (regs[instr.rs1] + (uint32_t)instr.imm) & ~1u;
        write_reg(cpu, instr.rd, cpu->PC + 4);
        cpu->PC = target;

        return STEP_OK;
    } 

    else if (instr.opcode == OP_SYSTEM && instr.funct3 == 0)
    {
        if (instr.imm == 0)
        {
            handle_ecall(cpu, (SyscallID) cpu->reg_x[17]);
        }
        else if (instr.imm == 1)
        {
            handle_ecall(cpu, ECALL_EXIT);
        }
        else
        {
            return STEP_ILLEGAL;
        }
    }
    else { return STEP_ILLEGAL; }
    
    advance(cpu);
    return STEP_OK;
}

step_result execute_S(RV_sys *cpu, Decoded instr)
{
    switch (instr.funct3) {
        case 0://sb 
            write_byte(cpu->reg_x[instr.rs1], instr.imm, cpu->memory, cpu->reg_x[instr.rs2]); break;
        case 1://sh 
            write_half(cpu->reg_x[instr.rs1], instr.imm, cpu->memory, cpu->reg_x[instr.rs2]); break;
        case 2://sw 
            write_word(cpu->reg_x[instr.rs1], instr.imm, cpu->memory, cpu->reg_x[instr.rs2]); break;
        default:
            return STEP_ILLEGAL;
    }
    advance(cpu);
    return STEP_OK;
}

step_result execute_U(RV_sys *cpu, Decoded instr)
{
    uint8_t opcode = instr.opcode;
    if (opcode == OP_AUIPC)
    {
        write_reg(cpu, instr.rd, cpu->PC + (uint32_t)instr.imm);
    }
    else if(opcode == OP_LUI)
    {
    write_reg(cpu, instr.rd, (uint32_t)instr.imm); 
    }
    advance(cpu);
    return STEP_OK;
}

step_result execute_B(RV_sys *cpu, Decoded instr)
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
            return STEP_ILLEGAL;
    }
    return STEP_OK;
}

step_result execute_J(RV_sys *cpu, Decoded instr)
{    
    write_reg(cpu, instr.rd, cpu->PC + 4);
    cpu->PC = cpu->PC + instr.imm; //PC = JTA
    return STEP_OK;
}
