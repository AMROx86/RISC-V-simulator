/*Resources used:
  Digital Design and Computer Architecture (RISC-V edition) Appendix B
*/

#include <stdio.h>
#include "system.h"
#include <stdint.h>
#include "memory.h"


void execute_R(RV_sys *cpu, WORD instruction)
{
    WORD *regs_x = cpu->reg_x;

    // Decode Instruction
    uint8_t rd     = (instruction >> 7)  & 0x1F;  // destination register (bits 7:11)
    uint8_t funct3 = (instruction >> 12) & 0x07;  // funct3 (bits 12:14)  
    uint8_t rs1    = (instruction >> 15) & 0x1F;  // first source register (bits 15:19) 
    uint8_t rs2    = (instruction >> 20) & 0x1F;  // second source register (bits 20:24)
    uint8_t funct7 = (instruction >> 25) & 0x7F;  // funct7 (bits 25:31)  
    uint8_t shamt =  regs_x[rs2] & 0x1F;          // shift amount (5 bits 0:4 of rs2) 

    if (rd == 0) return; // register 0x (zero) is hardwired to zero and cannot be overwritten
    
    // Eexcute
    switch(funct7)
    {
        case 0: // add, logical and shift logical instructions 
            switch(funct3)
            {
                case 0: //add 
                    regs_x[rd] = regs_x[rs1] + regs_x[rs2]; break;  
                case 1: //sll 
                    regs_x[rd] = regs_x[rs1] << shamt; break;
                case 2: //slt
                    regs_x[rd] = ((int32_t)regs_x[rs1] < (int32_t)regs_x[rs2]); break;
                case 3: //sltu  
                    regs_x[rd] = (regs_x[rs1] < regs_x[rs2]); break;
                case 4: //XOR 
                    regs_x[rd] = regs_x[rs1] ^ regs_x[rs2]; break;
                case 5: //srl 
                    regs_x[rd] = regs_x[rs1] >> shamt; break;
                case 6: //OR
                    regs_x[rd] = regs_x[rs1] | regs_x[rs2]; break;
                case 7: //AND 
                    regs_x[rd] = regs_x[rs1] & regs_x[rs2]; break;
                default: puts("Invalid Instruction");    
            }
            break;

        case 32: // sub and arithmetic shift
            switch(funct3)
            {
                case 0: //sub
                    regs_x[rd] = regs_x[rs1] - regs_x[rs2]; break; 
                case 5: //sra
                    regs_x[rd] = (int32_t)regs_x[rs1] >> shamt; break;
                default: puts("Invalid Instruction");       
            } 
            break;
            
        case 1: // multiply and divide instructions(RVM) 
            switch(funct3)
            {
                case 0: // mul
                    regs_x[rd] = regs_x[rs1] * regs_x[rs2]; break;
                case 1: // mulh
                    regs_x[rd] = ((int64_t)(int32_t)regs_x[rs1] * (int64_t)(int32_t)regs_x[rs2]) >> 32; break;
                case 2: // mulhsu
                    regs_x[rd] = ((int64_t)(int32_t)regs_x[rs1] * (int64_t)(uint32_t)regs_x[rs2]) >> 32; break;
                case 3: // mulhu
                    regs_x[rd] = ((uint64_t)regs_x[rs1] * (uint64_t)regs_x[rs2]) >> 32; break;
                case 4: // div
                    regs_x[rd] = (int32_t)regs_x[rs1] / (int32_t)regs_x[rs2]; break;
                case 5: // divu
                    regs_x[rd] = regs_x[rs1] / regs_x[rs2]; break;
                case 6: // rem
                    regs_x[rd] = (int32_t)regs_x[rs1] % (int32_t)regs_x[rs2]; break;
                case 7: // remu
                    regs_x[rd] = regs_x[rs1] % regs_x[rs2]; break;
                default: puts("Invalid Instruction");    
            }    
    }
}

void execute_I(RV_sys *cpu, WORD instruction)
{
    WORD *regs_x = cpu->reg_x;

    // Decode Instruction
    uint8_t opcode = instruction & 0x7F;
    uint8_t rd     = (instruction >> 7)  & 0x1F;   // destination register (bits 7:11)
    uint8_t funct3 = (instruction >> 12) & 0x07;   // funct3 (bits 12:14)  
    uint8_t rs1    = (instruction >> 15) & 0x1F;   // first source register (bits 15:19) 
    uint8_t funct7 = (instruction >> 25) & 0x7F;   // funct7 (bits 25:31)
    int32_t imm   =  (int32_t)instruction >> 20;   // sign extended immediate (of imm0:11 at bits 20:31) 
    uint8_t shamt  =  imm & 0x1F;                  // shift amount (5-bit unsigned {0:4 of imm}) 

    // Execute
    switch(opcode)
    {
        case 3: // Load operation
            switch(funct3)
            {
                case 0: //load byte
                    regs_x[rd] = (uint32_t)read_byte(regs_x[rs1], imm, cpu->memory); break;
                case 1: //load half
                    regs_x[rd] = (uint32_t)read_half(regs_x[rs1], imm, cpu->memory); break;
                case 2: //load word
                    regs_x[rd] = (uint32_t)read_word(regs_x[rs1], imm, cpu->memory); break;
                case 4: //load byte unsigned
                    regs_x[rd] = (uint32_t)(uint8_t)read_byte(regs_x[rs1], imm, cpu->memory); break;
                case 5: //load half unsigned
                    regs_x[rd] = (uint32_t)(uint8_t)read_half(regs_x[rs1], imm, cpu->memory); break;    
            }
            break;
        
        case 19: // immediate logical and arithmetic operations  
            switch(funct3)
            {
                case 0: //addi
                     regs_x[rd] = regs_x[rs1] + imm; break; 
                case 1: //slli
                     regs_x[rd] = regs_x[rs1] << shamt; break;
                case 2: //slti
                     regs_x[rd] = (int32_t)regs_x[rs1] < (int32_t)imm; break;
                case 3: //sltiu
                     regs_x[rd] = (uint32_t)regs_x[rs1] < (uint32_t)imm; break;
                case 4: //xori
                     regs_x[rd] = regs_x[rs1] ^ imm; break;
                case 5: //shift right
                    switch(funct7)
                    {
                        case 0:  //srli
                             regs_x[rd] = (uint32_t)regs_x[rs1] >> shamt; break;
                        case 32: //srai
                             regs_x[rd] = (int32_t)regs_x[rs1] >> shamt; break;
                    } 
                    break;
                case 6: //ori
                    regs_x[rd] = regs_x[rs1] | imm; break;
                case 7: //andi
                    regs_x[rd] = regs_x[rs1] & imm; break;
                
                default: puts("Invalid Instruction");    
            } 
            break; 
        
        default: puts("Invalid instruction");    
    }
}

