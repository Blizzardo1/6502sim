#include "../lib/exec.h"

void mem_write(MEM *mem, WORD address, BYTE value) {
    mem->Data[address] = value;
}

BYTE mem_read(MEM *mem, WORD address) {
    return mem->Data[address];
}

BYTE fetch(CPU *cpu, MEM *mem) {
    BYTE data = mem->Data[cpu->PC];
    cpu->PC++;
    return data;
}


void execute(CPU *cpu, MEM *mem, u32 cycles) {
    while(cycles > 0) {
        BYTE instruction = fetch(cpu, mem);
        cycles--;
        switch(instruction) {
            case INS_LDA_IM: {
                BYTE value = fetch(cpu,mem);
                cpu->A = value;
                cpu->ZF = (cpu->A == 0);
                cpu->NF = (cpu->A & 0b10000000) > 0;
                cycles--;
                break;
            }
            default:
                cycles = 0;
                break;
        }
    }
}