#include "../lib/instruction.h"
#include "../lib/exec.h"

uint8_t am_IMP(cpu6502_t *cpu) {
    (void)cpu;
    return 0;
}

uint8_t am_IMM(cpu6502_t *cpu) {
    cpu->addr_abs = cpu->pc++;
    return 0;
}

uint8_t am_ZPG(cpu6502_t *cpu) {
    uint8_t zp = cpu_fetch_byte(cpu);
    cpu->addr_abs = (uint16_t)zp;
    return 0;
}

uint8_t am_ZPX(cpu6502_t *cpu) {
    uint8_t zp = cpu_fetch_byte(cpu);
    cpu->addr_abs = (uint16_t)((zp + cpu->x) & 0xFF);
    return 0;
}

uint8_t am_ZPY(cpu6502_t *cpu) {
    uint8_t zp = cpu_fetch_byte(cpu);
    cpu->addr_abs = (uint16_t)((zp + cpu->y) & 0xFF);
    return 0;
}

uint8_t am_REL(cpu6502_t *cpu) {
    cpu->addr_rel = cpu_fetch_byte(cpu);
    return 0;
}

uint8_t am_ABS(cpu6502_t *cpu) {
    uint8_t lo = cpu_fetch_byte(cpu);
    uint8_t hi = cpu_fetch_byte(cpu);
    cpu->addr_abs = (uint16_t)((hi << 8) | lo);
    return 0;
}

uint8_t am_ABX(cpu6502_t *cpu) {
    uint8_t lo = cpu_fetch_byte(cpu);
    uint8_t hi = cpu_fetch_byte(cpu);
    uint16_t base = (uint16_t)((hi << 8) | lo);
    cpu->addr_abs = (uint16_t)(base + cpu->x);
    cpu->page_crossed = ((cpu->addr_abs & 0xFF00) != (base & 0xFF00));
    return 1;
}

uint8_t am_ABY(cpu6502_t *cpu) {
    uint8_t lo = cpu_fetch_byte(cpu);
    uint8_t hi = cpu_fetch_byte(cpu);
    uint16_t base = (uint16_t)((hi << 8) | lo);
    cpu->addr_abs = (uint16_t)(base + cpu->y);
    cpu->page_crossed = ((cpu->addr_abs & 0xFF00) != (base & 0xFF00));
    return 1;
}

uint8_t am_IND(cpu6502_t *cpu) {
    uint8_t ptr_lo = cpu_fetch_byte(cpu);
    uint8_t ptr_hi = cpu_fetch_byte(cpu);
    uint16_t ptr = (uint16_t)((ptr_hi << 8) | ptr_lo);
    uint8_t lo = cpu_read(cpu, ptr);
    uint8_t hi = (ptr_lo == 0xFF)
        ? cpu_read(cpu, (uint16_t)(ptr & 0xFF00))
        : cpu_read(cpu, (uint16_t)(ptr + 1));

    cpu->addr_abs = (uint16_t)((hi << 8)  | lo);

    return 0;
}


uint8_t am_IDX(cpu6502_t *cpu) {
    uint8_t zp = cpu_fetch_byte(cpu);
    uint8_t ptr = (uint8_t)(zp + cpu->x);
    uint8_t lo = cpu_read(cpu, (uint16_t)ptr);
    uint8_t hi = cpu_read(cpu, (uint16_t)(ptr + 1) & 0xFF);
    cpu->addr_abs = (uint16_t)((hi << 8) | lo);
    return 0;
}
uint8_t am_IDY(cpu6502_t *cpu) {
    uint8_t zp = cpu_fetch_byte(cpu);
    uint8_t ptr = (uint8_t)(zp + cpu->y);
    uint8_t lo = cpu_read(cpu, (uint16_t)ptr);
    uint8_t hi = cpu_read(cpu, (uint16_t)(ptr + 1) & 0xFF);
    cpu->addr_abs = (uint16_t)((hi << 8) | lo);
    return 1;
}

uint8_t in_LDA(cpu6502_t *cpu) {
    cpu->a = cpu_read(cpu, cpu->addr_abs);
    cpu_set_zn(cpu, cpu->a);
    return 1; // 1 is a load, so it can take the page-cross cycle.
}

uint8_t in_LDX(cpu6502_t *cpu) {
    cpu->x = cpu_read(cpu, cpu->addr_abs);
    cpu_set_zn(cpu, cpu->x);
    return 1;
}

uint8_t in_LDY(cpu6502_t *cpu) {
    cpu->y = cpu_read(cpu, cpu->addr_abs);
    cpu_set_zn(cpu, cpu->y);
    return 1;
}

uint8_t in_STA(cpu6502_t *cpu) {
    cpu_write(cpu, cpu->addr_abs, cpu->a);
    return 0; // stores always pay their full listed cycle count
}

uint8_t in_STX(cpu6502_t *cpu) {
    cpu_write(cpu, cpu->addr_abs, cpu->x);
    return 0;
}

uint8_t in_STY(cpu6502_t *cpu) {
    cpu_write(cpu, cpu->addr_abs, cpu->y);
    return 0;
}

uint8_t in_NOP(cpu6502_t *cpu) {
    (void)cpu;
    return 0;
}


uint8_t in_BRK(cpu6502_t *cpu) {
    /* A full BRK instruction pushes the Program Counter by 2 and
    status to the stack and jumps through the $FFEE/$FFFF IRQ vector.
    * TODO: Stack and vector handling isn't wired up yet, so for now cpu_halt() will do
    */
    cpu->status |= FLAG_B;
    cpu->halted = true;
    return 0;
}

uint8_t in_XXX(cpu6502_t *cpu) {
    // Illegal OpCode
    cpu->halted = true;
    return 0;
}

opcode_t opcode_table[256];

static void set_op(uint8_t opcode, const char *name, instr_fn instr, addr_mode_fn mode, uint8_t cycles) {
    opcode_table[opcode].name = name;
    opcode_table[opcode].instr = instr;
    opcode_table[opcode].mode = mode;
    opcode_table[opcode].cycles = cycles;
}

void opcode_table_init(void) {
    for(int i = 0; i < 256; i++) {
        set_op((uint8_t)i, "???", in_XXX, am_IMP, 2);
    }

    /* LDA - Load Accumulator */
    set_op(0xA9, "LDA", in_LDA, am_IMM, 2);
    set_op(0xA5, "LDA", in_LDA, am_ZPG, 3);
    set_op(0xB5, "LDA", in_LDA, am_ZPX, 4);
    set_op(0xAD, "LDA", in_LDA, am_ABS, 4);
    set_op(0xBD, "LDA", in_LDA, am_ABX, 4);
    set_op(0xB9, "LDA", in_LDA, am_ABY, 4);
    set_op(0xA1, "LDA", in_LDA, am_IDX, 6);
    set_op(0xB1, "LDA", in_LDA, am_IDY, 5);

    /* LDX - Load X Register */
    set_op(0xA2, "LDX", in_LDX, am_IMM, 2);
    set_op(0xA6, "LDX", in_LDX, am_ZPG, 3);
    set_op(0xB6, "LDX", in_LDX, am_ZPY, 4);
    set_op(0xAE, "LDX", in_LDX, am_ABS, 4);
    set_op(0xBE, "LDX", in_LDX, am_ABY, 4);

    /* LDY - Load Y Register */
    set_op(0xA0, "LDY", in_LDY, am_IMM, 2);
    set_op(0xA4, "LDY", in_LDY, am_ZPG, 3);
    set_op(0xB4, "LDY", in_LDY, am_ZPX, 4);
    set_op(0xAC, "LDY", in_LDY, am_ABS, 4);
    set_op(0xBC, "LDY", in_LDY, am_ABX, 4);

    /* STA - Store Accumulator */
    set_op(0x85, "STA", in_STA, am_ZPG, 3);
    set_op(0x95, "STA", in_STA, am_ZPX, 4);
    set_op(0x8D, "STA", in_STA, am_ABS, 4);
    set_op(0x9D, "STA", in_STA, am_ABX, 5);
    set_op(0x99, "STA", in_STA, am_ABY, 5);
    set_op(0x81, "STA", in_STA, am_IDX, 6);
    set_op(0x91, "STA", in_STA, am_IDY, 6);

    /* STX - Store X Register */
    set_op(0x86, "STX", in_STX, am_ZPG, 3);
    set_op(0x96, "STX", in_STX, am_ZPY, 4);
    set_op(0x8E, "STX", in_STX, am_ABS, 4);

    /* STY - Store Y Register */
    set_op(0x84, "STY", in_STY, am_ZPG, 3);
    set_op(0x94, "STY", in_STY, am_ZPX, 4);
    set_op(0x8C, "STY", in_STY, am_ABS, 4);

    /* misc */
    set_op(0xEA, "NOP", in_NOP, am_IMP, 2);
    set_op(0x00, "BRK", in_BRK, am_IMP, 7);

}