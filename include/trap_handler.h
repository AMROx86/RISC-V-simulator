#ifndef TRAP_HANDLER_H
#define TRAP_HANDLER_H

#include "cpu.h"

typedef enum {
    ECALL_PRINT_INT     = 1,
    ECALL_PRINT_STRING  = 4,
    ECALL_READ_INT      = 5,
    ECALL_EXIT          = 10,
    ECALL_PRINT_CHAR    = 11,
    ECALL_READ_CHAR     = 12,
    ECALL_PRINT_INT_HEX = 34,
    ECALL_EXIT_CODE     = 93
} SyscallID;

void handle_ecall(RV_sys *cpu, SyscallID id);
void trigger_illegal_instruction();

#endif