#include "../lib/instruction.h"
#include "../lib/exec.h"

void LDA_IM(CPU *cpu, MEM *mem, BYTE value) {
    mem_write(mem, cpu->PC, INS_LDA_IM);
    mem_write(mem, cpu->PC + 1, value);
    execute(cpu, mem, 2);
}