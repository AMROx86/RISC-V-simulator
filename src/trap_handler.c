
#include <inttypes.h>
#include "trap_handler.h"
#include "cpu.h"


void handle_ecall(RV_sys *cpu, SyscallID id)
{
    switch (id)
    {
        case  ECALL_PRINT_INT: 
            console_printf(&cpu->console, "%" PRId32, (int32_t)cpu->reg_x[10]);
            break;
        
        case ECALL_PRINT_STRING:
            for (uint32_t address = cpu->reg_x[10]; address < MEMORY_SIZE; ++address)
            {
                uint8_t character = cpu->memory[address];
                if (character == '\0') break;
                console_putc(&cpu->console, (char)character);
            }
            break;

        // case ECALL_READ_INT:
        //     //TODO: put character read at a0    
        //     break;
        
        case  ECALL_EXIT: 
            cpu->is_halted = 1;
            break;
        
        case  ECALL_PRINT_CHAR: 
            console_putc(&cpu->console, (char)cpu->reg_x[10]);
            break;

        // case ECALL_READ_CHAR:
        //     //TODO: put character read at a0    
        //     break;

        case ECALL_PRINT_INT_HEX:
            console_printf(&cpu->console, "%" PRIX32, (int32_t)cpu->reg_x[10]);
            break;

        case  ECALL_EXIT_CODE: 
            //Todo arg a0: exit status code display a0 on UI
            cpu->is_halted = 1;
            break;  
            
        default:
            cpu->is_halted = 1;
            return;    
    }
}



