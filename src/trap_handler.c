
#include <ncurses.h>
#include "trap_handler.h"
#include "cpu.h"


void handle_ecall(RV_sys *cpu, SyscallID id)
{
    switch (id)
    {
        case  ECALL_PRINT_INT: 
            //Todo arg a0 integer to print, return none
            break;
        
        case  ECALL_PRINT_STRING: 
            //Todo arg a0 memory address of string , return none
            break;

        case ECALL_READ_INT:
            //Todo return a0 integer read    
        
        case  ECALL_EXIT: 
            //Todo halt execution return none
            cpu->is_halted = true;
            break;
        
        case  ECALL_PRINT_CHAR: 
            //Todo arg a0 char to print return none
            break;

        case ECALL_READ_CHAR:
            //todo return a0 char read    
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



