#ifndef PROGRAM_LOADER_H
#define PROGRAM_LOADER_H

#include <stdint.h>
#include "cpu.h"


int load_program(uint8_t memory[], const char *path);

#endif