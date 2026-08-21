#include <stdio.h>
#include "lib/cpu.h"
#include "lib/exec.h"
#include "lib/instruction.h"


// 64K RAM
static uint8_t ram[65536];

static uint8_t ram_read(void *ctx, uint16_t addr) {
    (void)ctx;
    return ram[addr];
}

static void ram_write(void *ctx, uint16_t addr, uint8_t data) {
    (void)ctx;
    ram[addr] = data;
}

int main(void) {
    opcode_table_init();

    cpu6502_t cpu;
    cpu_reset(&cpu, NULL, ram_read, ram_write);

    uint8_t prog[] = {
        0xA9, 0x69,
        0x85, 0x10,
        0xA2, 0x07,
        0x86, 0x11,
        0xA4, 0x10,
        0x00
    };

    for(size_t i = 0; i < sizeof(prog); i++) {
        ram[0x200 + i] = prog[i];
    }
    cpu.pc = 0x200;

    uint32_t total_cycles= 0;
    while(!cpu.halted) {
        total_cycles += cpu_step(&cpu);
    }

    printf("PC=$%02X A=$%02X X=$%02X Y=$%02X [$10]=$%02X [$11]=$%02X cycles=%u\n", cpu.pc, cpu.a, cpu.x, cpu.y, ram[0x10], ram[0x11], total_cycles);
    return 0;
}