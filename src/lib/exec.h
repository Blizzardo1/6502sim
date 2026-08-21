#ifndef EXEC_H
#define EXEC_H

#include "cpu.h"

void cpu_reset(cpu6502_t *cpu, void *bus_ctx, bus_read_fn read, bus_write_fn write);

uint32_t cpu_step(cpu6502_t *cpu);

void cpu_run(cpu6502_t *cpu, uint32_t max_instructions);


#endif