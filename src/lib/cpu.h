#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stdbool.h>

// Status Flags
#define FLAG_C (1 << 0) // Carry Flag
#define FLAG_Z (1 << 1) // Zero Flag
#define FLAG_I (1 << 2) // Interrupt Disable
#define FLAG_D (1 << 3) // Decimal Mode
#define FLAG_B (1 << 4) // Command Break
#define FLAG_U (1 << 5) // Unused. Should always be 1
#define FLAG_V (1 << 6) // Overflow Flag
#define FLAG_N (1 << 7) // Negative Flag

/*
    Bus Interface
    These are the function pointers so instruction.c and exec.c never
    care what's actually backing memory. This makes it trivial to
    swap in a fake bus for unit testing.
*/
typedef uint8_t (*bus_read_fn)(void *ctx, uint16_t addr);
typedef void (*bus_write_fn)(void *ctx, uint16_t addr, uint8_t data);

typedef struct {
    uint8_t a;
    uint8_t x;
    uint8_t y;
    uint8_t sp;
    uint16_t pc;
    uint8_t status;

    // Bus
    void *bus_ctx;
    bus_read_fn read;
    bus_write_fn write;

    // Scratch state produced by the current instruction's addressing mode
    uint16_t addr_abs;
    uint8_t addr_rel;
    bool page_crossed;
    bool use_accumulator;

    // Set by BRK (and later, illegal-opcode handing) thus stopping the CPU.
    bool halted;

} cpu6502_t;


static inline uint8_t cpu_read(cpu6502_t *cpu, uint16_t addr) {
    return cpu->read(cpu->bus_ctx, addr);
}

static inline void cpu_write(cpu6502_t *cpu, uint16_t addr, uint8_t data) {
    cpu->write(cpu->bus_ctx, addr, data);
}

static inline uint8_t cpu_fetch_byte(cpu6502_t *cpu) {
    return cpu_read(cpu, cpu->pc++);
}

static inline void cpu_set_zn(cpu6502_t *cpu, uint8_t value) {
    if (value == 0) {
        cpu->status |= FLAG_Z;
    } else {
        cpu->status &= ~FLAG_Z;
    }
    if (value == 0x80) {
        cpu->status |= FLAG_N;
    } else {
        cpu->status &= ~FLAG_N;
    }
}


static inline void cpu_push(cpu6502_t *cpu, uint8_t value) {
    cpu_write(cpu, (uint16_t)(0x100 + cpu->sp), value);
    cpu->sp--;
}

static inline uint8_t cpu_pop(cpu6502_t *cpu) {
    cpu->sp++;
    return cpu_read(cpu, (uint16_t)(0x100 + cpu->sp));
}

static inline void cpu_push16(cpu6502_t *cpu, uint16_t value) {
    cpu_push(cpu, (uint8_t)((value >> 8) & 0xFF)); // HI
    cpu_push(cpu, (uint8_t)(value & 0xFF)); // LO
}

static inline uint16_t cpu_pop16(cpu6502_t *cpu) {
    uint8_t lo = cpu_pop(cpu);
    uint8_t hi = cpu_pop(cpu);
    return (uint16_t)((hi << 8) | lo);
}

#endif