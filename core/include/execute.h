#ifndef EXECUTE_H
#define EXECUTE_H

#include "cpu.h"
#include "decode.h"

step_result execute_R(RV_sys *cpu, Decoded instr);
step_result execute_I(RV_sys *cpu, Decoded instr);
step_result execute_S(RV_sys *cpu, Decoded instr);
step_result execute_U(RV_sys *cpu, Decoded instr);
step_result execute_B(RV_sys *cpu, Decoded instr);
step_result execute_J(RV_sys *cpu, Decoded instr);

#endif