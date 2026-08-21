#include <stdio.h>
#include "lib/instruction.h"
#include "lib/main.h"

void initialize_memory(MEM *mem) {
    for(u32 i = 0; i < MAX_DATA; i++) {
        mem->Data[i] = 0;
    }
    printf("Memory initialized: %d BYTES OK\n", MAX_DATA);
}

void reboot(CPU *cpu, MEM *mem) {
    printf("Resetting the CPU\n");
    cpu->PC = 0xFFFC;
    cpu->SP = 0xFF;

    cpu->A = 0;
    cpu->X = 0;
    cpu->Y = 0;

    cpu->CF = 0;
    cpu->ZF = 0;
    cpu->ID = 0;
    cpu->DM = 0;
    cpu->BC = 0;
    cpu->OF = 0;
    cpu->NF = 0;

    initialize_memory(mem);

}

void debug(CPU *cpu, MEM *mem) {
    printf("PC=0x%X ", cpu->PC);
    printf("A=0x%X ", cpu->A);
    printf("X=0x%X ", cpu->X);
    printf("Y=0x%X ", cpu->Y);
    printf("CF=0x%X ", cpu->CF);
    printf("ZF=0x%X ", cpu->ZF);
    printf("ID=0x%X ", cpu->ID);
    printf("DM=0x%X ", cpu->DM);
    printf("BC=0x%X ", cpu->BC);
    printf("OF=0x%X ", cpu->OF);
    printf("NF=0x%X\n", cpu->NF);
    printf("--------\n");
}

int main(void) {
    CPU cpu;
    MEM mem;
    reboot(&cpu, &mem);

    debug(&cpu, &mem);

    LDA_IM(&cpu, &mem, 0x69);
    debug(&cpu, &mem);

    LDA_IM(&cpu, &mem, 0x00);
    debug(&cpu, &mem);

    LDA_IM(&cpu, &mem, 0xFF);
    debug(&cpu, &mem);

    printf("Value is: 0x%X\n", cpu.A);

    return 0;
}