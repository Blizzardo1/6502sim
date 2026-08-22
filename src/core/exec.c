#include <string.h>
#include "../lib/exec.h"
#include "../lib/instruction.h"

void cpu_reset(cpu6502_t *cpu, void *bus_ctx, bus_read_fn read, bus_write_fn write) {
    memset(cpu, 0, sizeof(*cpu));
    cpu->bus_ctx = bus_ctx;
    cpu->read = read;
    cpu->write = write;
    cpu->sp = 0xFD;
    cpu->status = FLAG_U | FLAG_I;
}

uint32_t cpu_step(cpu6502_t *cpu) {
    if(cpu->halted) {
        return 0;
    }

    uint8_t opcode = cpu_fetch_byte(cpu);
    const opcode_t *op = &opcode_table[opcode];

    cpu->page_crossed = false;
    uint8_t mmac = op->mode(cpu);
    uint8_t imac = op->instr(cpu);
    uint32_t cycles = op->cycles;

    if(mmac && imac && cpu->page_crossed) {
        cycles++;
    }

    return cycles;
}

void cpu_run(cpu6502_t *cpu, uint32_t max_instructions) {
    for(uint32_t i = 0; i < max_instructions && !cpu->halted; i++) {
        cpu_step(cpu);
    }
}