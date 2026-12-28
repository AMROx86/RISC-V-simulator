#ifndef EXECUTE_H
#define EXECUTE_H

#include "cpu.h"
#include "decode.h"

void execute_R(RV_sys *cpu, Decoded instr);
void execute_I(RV_sys *cpu, Decoded instr);
void execute_S(RV_sys *cpu, Decoded instr);
void execute_U(RV_sys *cpu, Decoded instr);
void execute_B(RV_sys *cpu, Decoded instr);
void execute_J(RV_sys *cpu, Decoded instr);

#endif