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

uint32_t load(cpu6502_t *cpu, uint16_t base, uint8_t prog[], size_t prog_len) {
    cpu_reset(cpu, NULL, ram_read, ram_write);
    for(size_t i = 0; i < prog_len; i++) {
        ram[0x200 + i] = prog[i];
    }
    cpu->pc = 0x200;

    uint32_t total_cycles= 0;
    while(!cpu->halted) {
        total_cycles += cpu_step(cpu);
    }
    return total_cycles;
}

int main(void) {
    opcode_table_init();

    cpu6502_t cpu;
    cpu_reset(&cpu, NULL, ram_read, ram_write);

    uint8_t prog_a[] = {
        0xA9, 0x69,
        0x85, 0x10,
        0xA2, 0x07,
        0x86, 0x11,
        0xA4, 0x10,
        0x00
    };
    uint32_t res_prog_a = load(&cpu, 0x200, prog_a, sizeof(prog_a));
    printf("PC=$%02X A=$%02X X=$%02X Y=$%02X [$10]=$%02X [$11]=$%02X cycles=%u\n", cpu.pc, cpu.a, cpu.x, cpu.y, ram[0x10], ram[0x11], res_prog_a);


    uint8_t prog_b[] = {
            0xA2, 0x05,
            0xA9, 0x00,
            0x18,
            0x69, 0x01,
            0xCA,
            0xD0, 0xFA,
            0x85, 0x20,
            0x20, 0x10, 0x02,
            0x00,
            0xA0, 0x99,
            0x60,
    };

    uint32_t res_prog_b = load(&cpu, 0x200, prog_b, sizeof(prog_b));
    printf("PC=$%02X A=$%02X X=$%02X Y=$%02X [$20]=$%02X cycles=%u\n", cpu.pc, cpu.a, cpu.x, cpu.y, ram[0x20], res_prog_b);
    return 0;
}