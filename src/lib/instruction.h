#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "dt.h"

#define INS_LDA_IM 0xA9

void LDA_IM(CPU *cpu, MEM *mem, BYTE value);

#endif