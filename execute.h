#ifndef EXECUTE_H
#define EXECUTE_H

#include "system.h"

void execute_R(RV_sys *cpu, WORD instruction);
void execute_I(RV_sys *cpu, WORD instruction);

#endif