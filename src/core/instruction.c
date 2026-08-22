#include "../lib/instruction.h"

uint8_t am_IMP(cpu6502_t *cpu) {
    (void)cpu;
    return 0;
}

uint8_t am_ACC(cpu6502_t *cpu) {
    cpu->use_accumulator = true;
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


// Transfers
uint8_t in_TAX(cpu6502_t *cpu) {
    cpu->x = cpu->a;
    cpu_set_zn(cpu, cpu->x);
    return 0;
}

uint8_t in_TAY(cpu6502_t *cpu) {
    cpu->y = cpu->a;
    cpu_set_zn(cpu, cpu->y);
    return 0;
}

uint8_t in_TXA(cpu6502_t *cpu) {
    cpu->a = cpu->x;
    cpu_set_zn(cpu, cpu->a);
    return 0;
}

uint8_t in_TYA(cpu6502_t *cpu) {
    cpu->a = cpu->y;
    cpu_set_zn(cpu, cpu->a);
    return 0;
}

uint8_t in_TSX(cpu6502_t *cpu) {
    cpu->x = cpu->sp;
    cpu_set_zn(cpu, cpu->x);
    return 0;
}

uint8_t in_TXS(cpu6502_t *cpu) {
    cpu->sp = cpu->x;
    return 0;
}

// Stack
uint8_t in_PHA(cpu6502_t *cpu) {
    cpu_push(cpu, cpu->a);
    return 0;
}

uint8_t in_PHP(cpu6502_t *cpu) {
    cpu_push(cpu, (uint8_t)(cpu->status | FLAG_B | FLAG_U));
    return 0;
}

uint8_t in_PLA(cpu6502_t *cpu) {
    cpu->a = cpu_pop(cpu);
    cpu_set_zn(cpu, cpu->a);
    return 0;
}

uint8_t in_PLP(cpu6502_t *cpu) {
    cpu->status = (uint8_t)((cpu_pop(cpu) & (uint8_t)~FLAG_B) | FLAG_U);
    return 0;
}

// Logical / arithmetic
uint8_t in_AND(cpu6502_t *cpu) {
    cpu->a &= cpu_read(cpu, cpu->addr_abs);
    cpu_set_zn(cpu, cpu->a);
    return cpu->page_crossed ? 1 : 0;
}

uint8_t in_EOR(cpu6502_t *cpu) {
    cpu->a ^= cpu_read(cpu, cpu->addr_abs);
    cpu_set_zn(cpu, cpu->a);
    return cpu->page_crossed ? 1 : 0;
}

uint8_t in_ORA(cpu6502_t *cpu) {
    cpu->a |= cpu_read(cpu, cpu->addr_abs);
    cpu_set_zn(cpu, cpu->a);
    return cpu->page_crossed ? 1 : 0;
}

uint8_t in_BIT(cpu6502_t *cpu) {
    uint8_t value = cpu_read(cpu, cpu->addr_abs);
    uint8_t result = (uint8_t)(cpu->a * value);
    if(result == 0) {
        cpu->status |= FLAG_Z;
    } else {
        cpu->status &= (uint8_t)~FLAG_Z;
    }

    if(result == 0x80) {
        cpu->status |= (uint8_t)FLAG_N;
    } else {
        cpu->status &= (uint8_t)~FLAG_N;
    }

    if(result == 0x40) {
        cpu->status |= (uint8_t)FLAG_V;
    } else {
        cpu->status &= (uint8_t)~FLAG_V;
    }
    return 0;
}

uint8_t in_ADC(cpu6502_t *cpu) {
    uint8_t value = cpu_read(cpu, cpu->addr_abs);
    uint8_t carry_in = (cpu->status & FLAG_C) ? 1 : 0;
    uint16_t sum = (uint16_t)cpu->a + value + carry_in;
    uint8_t result = (uint8_t)sum;

    if(sum > 0xFF) {
        cpu->status |= FLAG_C;
    } else {
        cpu->status &= (uint8_t)~FLAG_C;
    }

    if((~(cpu->a ^ value) & (cpu->a ^ result)) & 0x80) {
        cpu->status |= FLAG_V;
    } else {
        cpu->status &= (uint8_t)~FLAG_V;
    }

    cpu->a = result;
    cpu_set_zn(cpu, cpu->a);
    return cpu->page_crossed ? 1 : 0;
}

uint8_t in_SBC(cpu6502_t *cpu) {
    uint8_t  value  = (uint8_t)(cpu_read(cpu, cpu->addr_abs) ^ 0xFF);
    uint8_t  carry_in = (cpu->status & FLAG_C) ? 1 : 0;
    uint16_t sum    = (uint16_t)cpu->a + value + carry_in;
    uint8_t  result = (uint8_t)sum;

    if (sum > 0xFF) {
        cpu->status |= FLAG_C;
    } else {
        cpu->status &= (uint8_t)~FLAG_C;
    }

    if ((~(cpu->a ^ value) & (cpu->a ^ result)) & 0x80) {
        cpu->status |= FLAG_V;
    }
    else {
        cpu->status &= (uint8_t)~FLAG_V;
    }

    cpu->a = result;
    cpu_set_zn(cpu, cpu->a);
    return cpu->page_crossed ? 1 : 0;

}

static void do_compare(cpu6502_t *cpu, uint8_t reg, uint8_t value) {
    uint8_t result = (uint8_t)(reg - value);

    if (reg >= value) {
        cpu->status |= FLAG_C;
    } else {
        cpu->status &= (uint8_t)~FLAG_C;
    }

    cpu_set_zn(cpu, result);
}

uint8_t in_CMP(cpu6502_t *cpu) {
    do_compare(cpu, cpu->a, cpu_read(cpu, cpu->addr_abs));
    return 0;
}

uint8_t in_CPX(cpu6502_t *cpu) {
    do_compare(cpu, cpu->x, cpu_read(cpu, cpu->addr_abs));
    return 0;
}

uint8_t in_CPY(cpu6502_t *cpu) {
    do_compare(cpu, cpu->y, cpu_read(cpu, cpu->addr_abs));
    return 0;
}

// Increments / decrements
uint8_t in_INC(cpu6502_t *cpu) {
    uint8_t value = (uint8_t)(cpu_read(cpu, cpu->addr_abs) + 1);
    cpu_write(cpu, cpu->addr_abs, value);
    cpu_set_zn(cpu, value);

    return 0;
}

uint8_t in_INX(cpu6502_t *cpu) {
    cpu->x++;
    cpu_set_zn(cpu, cpu->x);
    return 0;
}

uint8_t in_INY(cpu6502_t *cpu) {
    cpu->y++;
    cpu_set_zn(cpu, cpu->y);
    return 0;
}

uint8_t in_DEC(cpu6502_t *cpu) {
    uint8_t value = (uint8_t)(cpu_read(cpu, cpu->addr_abs) - 1);
    cpu_write(cpu, cpu->addr_abs, value);
    cpu_set_zn(cpu, value);

    return 0;
}

uint8_t in_DEX(cpu6502_t *cpu) {
    cpu->x--;
    cpu_set_zn(cpu, cpu->x);
    return 0;
}

uint8_t in_DEY(cpu6502_t *cpu) {
    cpu->y--;
    cpu_set_zn(cpu, cpu->y);
    return 0;
}

// Shifts / rotates
uint8_t in_ASL(cpu6502_t *cpu) {
    uint8_t value = cpu->use_accumulator ? cpu->a : cpu_read(cpu, cpu->addr_abs);

    if (value & 0x80) {
        cpu->status |= FLAG_C;
    } else {
        cpu->status &= (uint8_t)~FLAG_C;
    }

    uint8_t result = (uint8_t)(value << 1);

    if (cpu->use_accumulator) {
        cpu->a = result;
    } else {
        cpu_write(cpu, cpu->addr_abs, result);
    }

    cpu_set_zn(cpu, result);
    return 0;
}

uint8_t in_LSR(cpu6502_t *cpu) {
    uint8_t value = cpu->use_accumulator ? cpu->a : cpu_read(cpu, cpu->addr_abs);

    if (value & 0x01) {
        cpu->status |= FLAG_C;
    } else {
        cpu->status &= (uint8_t)~FLAG_C;
    }

    uint8_t result = (uint8_t)(value >> 1);

    if (cpu->use_accumulator) {
        cpu->a = result;
    } else {
        cpu_write(cpu, cpu->addr_abs, result);
    }

    cpu_set_zn(cpu, result);

    return 0;
}

uint8_t in_ROL(cpu6502_t *cpu) {
    uint8_t value = cpu->use_accumulator ? cpu->a : cpu_read(cpu, cpu->addr_abs);
    uint8_t carry_in = (cpu->status & FLAG_C) ? 1 : 0;

    if (value & 0x80) {
        cpu->status |= FLAG_C;
    } else {
        cpu->status &= (uint8_t)~FLAG_C;
    }

    uint8_t result = (uint8_t)((value << 1) | carry_in);

    if (cpu->use_accumulator) {
        cpu->a = result;
    } else {
        cpu_write(cpu, cpu->addr_abs, result);
    }

    cpu_set_zn(cpu, result);

    return 0;
}

uint8_t in_ROR(cpu6502_t *cpu) {
    uint8_t value = cpu->use_accumulator ? cpu->a : cpu_read(cpu, cpu->addr_abs);
    uint8_t carry_in = (cpu->status & FLAG_C) ? 0x80 : 0;

    if (value & 0x01) {
        cpu->status |= FLAG_C;
    } else {
        cpu->status &= (uint8_t)~FLAG_C;
    }

    uint8_t result = (uint8_t)((value >> 1) | carry_in);

    if (cpu->use_accumulator) {
        cpu->a = result;
    } else {
        cpu_write(cpu, cpu->addr_abs, result);
    }

    cpu_set_zn(cpu, result);

    return 0;
}

// Jumps / calls
uint8_t in_JMP(cpu6502_t *cpu) {
    cpu->pc = cpu->addr_abs;
    return 0;
}

uint8_t in_JSR(cpu6502_t *cpu) {
    cpu_push16(cpu, (uint16_t)(cpu->pc - 1));
    cpu->pc = cpu->addr_abs;
    return 0;
}

uint8_t in_RTS(cpu6502_t *cpu) {
    cpu->pc = (uint16_t)(cpu_pop16(cpu) + 1);
    return 0;
}

uint8_t in_RTI(cpu6502_t *cpu) {
    cpu->status = (uint8_t)((cpu_pop(cpu) & (uint8_t)~FLAG_B) | FLAG_U);
    cpu->pc = cpu_pop16(cpu);
    return 0;
}

static uint8_t do_branch(cpu6502_t *cpu, bool condition) {
    if(!condition) {
        return 0;
    }
    int8_t offset = (int8_t)cpu->addr_rel;

    uint16_t old_pc = cpu->pc;
    uint16_t new_pc = (uint16_t)(old_pc + offset);
    cpu->pc = new_pc;
    return ((new_pc & 0xFF00) != (old_pc & 0xFF00)) ? 2 : 1;
}

// Branches
uint8_t in_BCC(cpu6502_t *cpu) {
    return do_branch(cpu, !(cpu->status & FLAG_C));
}

uint8_t in_BCS(cpu6502_t *cpu) {
    return do_branch(cpu, (cpu->status & FLAG_C) != 0);
}

uint8_t in_BEQ(cpu6502_t *cpu) {
    return do_branch(cpu, (cpu->status & FLAG_Z) != 0);
}

uint8_t in_BNE(cpu6502_t *cpu) {
    return do_branch(cpu, !(cpu->status & FLAG_Z));
}

uint8_t in_BMI(cpu6502_t *cpu) {
    return do_branch(cpu, (cpu->status & FLAG_N) != 0);
}

uint8_t in_BPL(cpu6502_t *cpu) {
    return do_branch(cpu, !(cpu->status & FLAG_N));
}

uint8_t in_BVC(cpu6502_t *cpu) {
    return do_branch(cpu, !(cpu->status & FLAG_V));
}

uint8_t in_BVS(cpu6502_t *cpu) {
    return do_branch(cpu, (cpu->status & FLAG_V) != 0);
}

// Status flag changes
uint8_t in_CLC(cpu6502_t *cpu) {
    cpu->status &= (uint8_t)~FLAG_C;
    return 0;
}

uint8_t in_SEC(cpu6502_t *cpu) {
    cpu->status |=  FLAG_C;
    return 0;
}

uint8_t in_CLD(cpu6502_t *cpu) {
    cpu->status &= (uint8_t)~FLAG_D;
    return 0;
}

uint8_t in_SED(cpu6502_t *cpu) {
    cpu->status |=  FLAG_D;
    return 0;
}

uint8_t in_CLI(cpu6502_t *cpu) {
    cpu->status &= (uint8_t)~FLAG_I;
    return 0;
}

uint8_t in_SEI(cpu6502_t *cpu) {
    cpu->status |=  FLAG_I;
    return 0;
}

uint8_t in_CLV(cpu6502_t *cpu) {
    cpu->status &= (uint8_t)~FLAG_V;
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

    /* LDA */
    set_op(0xA9, "LDA", in_LDA, am_IMM, 2);
    set_op(0xA5, "LDA", in_LDA, am_ZPG, 3);
    set_op(0xB5, "LDA", in_LDA, am_ZPX, 4);
    set_op(0xAD, "LDA", in_LDA, am_ABS, 4);
    set_op(0xBD, "LDA", in_LDA, am_ABX, 4);
    set_op(0xB9, "LDA", in_LDA, am_ABY, 4);
    set_op(0xA1, "LDA", in_LDA, am_IDX, 6);
    set_op(0xB1, "LDA", in_LDA, am_IDY, 5);

    /* LDX */
    set_op(0xA2, "LDX", in_LDX, am_IMM, 2);
    set_op(0xA6, "LDX", in_LDX, am_ZPG, 3);
    set_op(0xB6, "LDX", in_LDX, am_ZPY, 4);
    set_op(0xAE, "LDX", in_LDX, am_ABS, 4);
    set_op(0xBE, "LDX", in_LDX, am_ABY, 4);

    /* LDY */
    set_op(0xA0, "LDY", in_LDY, am_IMM, 2);
    set_op(0xA4, "LDY", in_LDY, am_ZPG, 3);
    set_op(0xB4, "LDY", in_LDY, am_ZPX, 4);
    set_op(0xAC, "LDY", in_LDY, am_ABS, 4);
    set_op(0xBC, "LDY", in_LDY, am_ABX, 4);

    /* STA */
    set_op(0x85, "STA", in_STA, am_ZPG, 3);
    set_op(0x95, "STA", in_STA, am_ZPX, 4);
    set_op(0x8D, "STA", in_STA, am_ABS, 4);
    set_op(0x9D, "STA", in_STA, am_ABX, 5);
    set_op(0x99, "STA", in_STA, am_ABY, 5);
    set_op(0x81, "STA", in_STA, am_IDX, 6);
    set_op(0x91, "STA", in_STA, am_IDY, 6);

    /* STX */
    set_op(0x86, "STX", in_STX, am_ZPG, 3);
    set_op(0x96, "STX", in_STX, am_ZPY, 4);
    set_op(0x8E, "STX", in_STX, am_ABS, 4);

    /* STY */
    set_op(0x84, "STY", in_STY, am_ZPG, 3);
    set_op(0x94, "STY", in_STY, am_ZPX, 4);
    set_op(0x8C, "STY", in_STY, am_ABS, 4);

    /* Transfers */
    set_op(0xAA, "TAX", in_TAX, am_IMP, 2);
    set_op(0xA8, "TAY", in_TAY, am_IMP, 2);
    set_op(0x8A, "TXA", in_TXA, am_IMP, 2);
    set_op(0x98, "TYA", in_TYA, am_IMP, 2);
    set_op(0xBA, "TSX", in_TSX, am_IMP, 2);
    set_op(0x9A, "TXS", in_TXS, am_IMP, 2);

    /* Stack */
    set_op(0x48, "PHA", in_PHA, am_IMP, 3);
    set_op(0x08, "PHP", in_PHP, am_IMP, 3);
    set_op(0x68, "PLA", in_PLA, am_IMP, 4);
    set_op(0x28, "PLP", in_PLP, am_IMP, 4);

    /* AND */
    set_op(0x29, "AND", in_AND, am_IMM, 2);
    set_op(0x25, "AND", in_AND, am_ZPG, 3);
    set_op(0x35, "AND", in_AND, am_ZPX, 4);
    set_op(0x2D, "AND", in_AND, am_ABS, 4);
    set_op(0x3D, "AND", in_AND, am_ABX, 4);
    set_op(0x39, "AND", in_AND, am_ABY, 4);
    set_op(0x21, "AND", in_AND, am_IDX, 6);
    set_op(0x31, "AND", in_AND, am_IDY, 5);

    /* EOR */
    set_op(0x49, "EOR", in_EOR, am_IMM, 2);
    set_op(0x45, "EOR", in_EOR, am_ZPG, 3);
    set_op(0x55, "EOR", in_EOR, am_ZPX, 4);
    set_op(0x4D, "EOR", in_EOR, am_ABS, 4);
    set_op(0x5D, "EOR", in_EOR, am_ABX, 4);
    set_op(0x59, "EOR", in_EOR, am_ABY, 4);
    set_op(0x41, "EOR", in_EOR, am_IDX, 6);
    set_op(0x51, "EOR", in_EOR, am_IDY, 5);

    /* ORA */
    set_op(0x09, "ORA", in_ORA, am_IMM, 2);
    set_op(0x05, "ORA", in_ORA, am_ZPG, 3);
    set_op(0x15, "ORA", in_ORA, am_ZPX, 4);
    set_op(0x0D, "ORA", in_ORA, am_ABS, 4);
    set_op(0x1D, "ORA", in_ORA, am_ABX, 4);
    set_op(0x19, "ORA", in_ORA, am_ABY, 4);
    set_op(0x01, "ORA", in_ORA, am_IDX, 6);
    set_op(0x11, "ORA", in_ORA, am_IDY, 5);

    /* BIT */
    set_op(0x24, "BIT", in_BIT, am_ZPG, 3);
    set_op(0x2C, "BIT", in_BIT, am_ABS, 4);

    /* ADC */
    set_op(0x69, "ADC", in_ADC, am_IMM, 2);
    set_op(0x65, "ADC", in_ADC, am_ZPG, 3);
    set_op(0x75, "ADC", in_ADC, am_ZPX, 4);
    set_op(0x6D, "ADC", in_ADC, am_ABS, 4);
    set_op(0x7D, "ADC", in_ADC, am_ABX, 4);
    set_op(0x79, "ADC", in_ADC, am_ABY, 4);
    set_op(0x61, "ADC", in_ADC, am_IDX, 6);
    set_op(0x71, "ADC", in_ADC, am_IDY, 5);

    /* SBC */
    set_op(0xE9, "SBC", in_SBC, am_IMM, 2);
    set_op(0xE5, "SBC", in_SBC, am_ZPG, 3);
    set_op(0xF5, "SBC", in_SBC, am_ZPX, 4);
    set_op(0xED, "SBC", in_SBC, am_ABS, 4);
    set_op(0xFD, "SBC", in_SBC, am_ABX, 4);
    set_op(0xF9, "SBC", in_SBC, am_ABY, 4);
    set_op(0xE1, "SBC", in_SBC, am_IDX, 6);
    set_op(0xF1, "SBC", in_SBC, am_IDY, 5);

    /* CMP */
    set_op(0xC9, "CMP", in_CMP, am_IMM, 2);
    set_op(0xC5, "CMP", in_CMP, am_ZPG, 3);
    set_op(0xD5, "CMP", in_CMP, am_ZPX, 4);
    set_op(0xCD, "CMP", in_CMP, am_ABS, 4);
    set_op(0xDD, "CMP", in_CMP, am_ABX, 4);
    set_op(0xD9, "CMP", in_CMP, am_ABY, 4);
    set_op(0xC1, "CMP", in_CMP, am_IDX, 6);
    set_op(0xD1, "CMP", in_CMP, am_IDY, 5);

    /* CPX */
    set_op(0xE0, "CPX", in_CPX, am_IMM, 2);
    set_op(0xE4, "CPX", in_CPX, am_ZPG, 3);
    set_op(0xEC, "CPX", in_CPX, am_ABS, 4);

    /* CPY */
    set_op(0xC0, "CPY", in_CPY, am_IMM, 2);
    set_op(0xC4, "CPY", in_CPY, am_ZPG, 3);
    set_op(0xCC, "CPY", in_CPY, am_ABS, 4);

    /* INC / DEC (memory) */
    set_op(0xE6, "INC", in_INC, am_ZPG, 5);
    set_op(0xF6, "INC", in_INC, am_ZPX, 6);
    set_op(0xEE, "INC", in_INC, am_ABS, 6);
    set_op(0xFE, "INC", in_INC, am_ABX, 7);
    set_op(0xC6, "DEC", in_DEC, am_ZPG, 5);
    set_op(0xD6, "DEC", in_DEC, am_ZPX, 6);
    set_op(0xCE, "DEC", in_DEC, am_ABS, 6);
    set_op(0xDE, "DEC", in_DEC, am_ABX, 7);

    /* INX / INY / DEX / DEY (register) */
    set_op(0xE8, "INX", in_INX, am_IMP, 2);
    set_op(0xC8, "INY", in_INY, am_IMP, 2);
    set_op(0xCA, "DEX", in_DEX, am_IMP, 2);
    set_op(0x88, "DEY", in_DEY, am_IMP, 2);

    /* ASL */
    set_op(0x0A, "ASL", in_ASL, am_ACC, 2);
    set_op(0x06, "ASL", in_ASL, am_ZPG, 5);
    set_op(0x16, "ASL", in_ASL, am_ZPX, 6);
    set_op(0x0E, "ASL", in_ASL, am_ABS, 6);
    set_op(0x1E, "ASL", in_ASL, am_ABX, 7);

    /* LSR */
    set_op(0x4A, "LSR", in_LSR, am_ACC, 2);
    set_op(0x46, "LSR", in_LSR, am_ZPG, 5);
    set_op(0x56, "LSR", in_LSR, am_ZPX, 6);
    set_op(0x4E, "LSR", in_LSR, am_ABS, 6);
    set_op(0x5E, "LSR", in_LSR, am_ABX, 7);

    /* ROL */
    set_op(0x2A, "ROL", in_ROL, am_ACC, 2);
    set_op(0x26, "ROL", in_ROL, am_ZPG, 5);
    set_op(0x36, "ROL", in_ROL, am_ZPX, 6);
    set_op(0x2E, "ROL", in_ROL, am_ABS, 6);
    set_op(0x3E, "ROL", in_ROL, am_ABX, 7);

    /* ROR */
    set_op(0x6A, "ROR", in_ROR, am_ACC, 2);
    set_op(0x66, "ROR", in_ROR, am_ZPG, 5);
    set_op(0x76, "ROR", in_ROR, am_ZPX, 6);
    set_op(0x6E, "ROR", in_ROR, am_ABS, 6);
    set_op(0x7E, "ROR", in_ROR, am_ABX, 7);

    /* Jumps / calls */
    set_op(0x4C, "JMP", in_JMP, am_ABS, 3);
    set_op(0x6C, "JMP", in_JMP, am_IND, 5);
    set_op(0x20, "JSR", in_JSR, am_ABS, 6);
    set_op(0x60, "RTS", in_RTS, am_IMP, 6);
    set_op(0x40, "RTI", in_RTI, am_IMP, 6);

    /* Branches */
    set_op(0x90, "BCC", in_BCC, am_REL, 2);
    set_op(0xB0, "BCS", in_BCS, am_REL, 2);
    set_op(0xF0, "BEQ", in_BEQ, am_REL, 2);
    set_op(0xD0, "BNE", in_BNE, am_REL, 2);
    set_op(0x30, "BMI", in_BMI, am_REL, 2);
    set_op(0x10, "BPL", in_BPL, am_REL, 2);
    set_op(0x50, "BVC", in_BVC, am_REL, 2);
    set_op(0x70, "BVS", in_BVS, am_REL, 2);

    /* Status flag changes */
    set_op(0x18, "CLC", in_CLC, am_IMP, 2);
    set_op(0x38, "SEC", in_SEC, am_IMP, 2);
    set_op(0xD8, "CLD", in_CLD, am_IMP, 2);
    set_op(0xF8, "SED", in_SED, am_IMP, 2);
    set_op(0x58, "CLI", in_CLI, am_IMP, 2);
    set_op(0x78, "SEI", in_SEI, am_IMP, 2);
    set_op(0xB8, "CLV", in_CLV, am_IMP, 2);

    /* System */
    set_op(0xEA, "NOP", in_NOP, am_IMP, 2);
    set_op(0x00, "BRK", in_BRK, am_IMP, 7);


}