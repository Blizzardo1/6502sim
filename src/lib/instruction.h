#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "cpu.h"

/**
 * @brief Every addressing mode function
 * @remarks This consumes the correct number of operand bytes from cpu->pc, sets the cpu->addr_abs
 * to the effective address, sets spu->page_crossed when it's relevant, and return 1 if this mode is one
 * of the page_crossed modes else 0.
 * @returns uint8_t 1 if page_crossed; else 0.
 */
typedef uint8_t (*addr_mode_fn)(cpu6502_t *cpu);

/**
 * @brief Every instruction function.
 * @remarks This performs its operation using cpu->addr_abs. This returns 1 if it's an instruction that's
 * allowed to take the page-cross bonus cycle, or 0 if not.
 * @returns uint8_t 1 if instruction is allowed to cross the page; else 0.
 */
typedef uint8_t (*instr_fn)(cpu6502_t *cpu);

typedef struct {
    const char *name;
    instr_fn instr;
    addr_mode_fn mode;
    uint8_t cycles;
} opcode_t;

extern opcode_t opcode_table[256];
void opcode_table_init(void);

// Addressing Modes
uint8_t am_IMP(cpu6502_t *cpu); /* Implied / Accumulator */
uint8_t am_IMM(cpu6502_t *cpu); /* Immediate    #$nn      */
uint8_t am_ZPG(cpu6502_t *cpu); /* Zero Page    $nn       */
uint8_t am_ZPX(cpu6502_t *cpu); /* Zero Page,X  $nn,X     */
uint8_t am_ZPY(cpu6502_t *cpu); /* Zero Page,Y  $nn,Y     */
uint8_t am_REL(cpu6502_t *cpu); /* Relative     $nn       */
uint8_t am_ABS(cpu6502_t *cpu); /* Absolute     $nnnn     */
uint8_t am_ABX(cpu6502_t *cpu); /* Absolute,X   $nnnn,X   */
uint8_t am_ABY(cpu6502_t *cpu); /* Absolute,Y   $nnnn,Y   */
uint8_t am_IND(cpu6502_t *cpu); /* Indirect     ($nnnn)   */
uint8_t am_IDX(cpu6502_t *cpu); /* (Indirect,X) ($nn,X)   */
uint8_t am_IDY(cpu6502_t *cpu); /* (Indirect),Y ($nn),Y   */

/* Instructions implemented so far
 * More get added here (and to opcode_table_init) as the emulator grows.
 */
uint8_t in_LDA(cpu6502_t *cpu);
uint8_t in_LDX(cpu6502_t *cpu);
uint8_t in_LDY(cpu6502_t *cpu);
uint8_t in_STA(cpu6502_t *cpu);
uint8_t in_STX(cpu6502_t *cpu);
uint8_t in_STY(cpu6502_t *cpu);


// Transfers
uint8_t in_TAX(cpu6502_t *cpu);
uint8_t in_TAY(cpu6502_t *cpu);
uint8_t in_TXA(cpu6502_t *cpu);
uint8_t in_TYA(cpu6502_t *cpu);
uint8_t in_TSX(cpu6502_t *cpu);
uint8_t in_TXS(cpu6502_t *cpu);

// Stack
uint8_t in_PHA(cpu6502_t *cpu);
uint8_t in_PHP(cpu6502_t *cpu);
uint8_t in_PLA(cpu6502_t *cpu);
uint8_t in_PLP(cpu6502_t *cpu);

// Logical / arithmetic
uint8_t in_AND(cpu6502_t *cpu);
uint8_t in_EOR(cpu6502_t *cpu);
uint8_t in_ORA(cpu6502_t *cpu);
uint8_t in_BIT(cpu6502_t *cpu);
uint8_t in_ADC(cpu6502_t *cpu);
uint8_t in_SBC(cpu6502_t *cpu);
uint8_t in_CMP(cpu6502_t *cpu);
uint8_t in_CPX(cpu6502_t *cpu);
uint8_t in_CPY(cpu6502_t *cpu);

// Increments / decrements
uint8_t in_INC(cpu6502_t *cpu);
uint8_t in_INX(cpu6502_t *cpu);
uint8_t in_INY(cpu6502_t *cpu);
uint8_t in_DEC(cpu6502_t *cpu);
uint8_t in_DEX(cpu6502_t *cpu);
uint8_t in_DEY(cpu6502_t *cpu);

// Shifts / rotates
uint8_t in_ASL(cpu6502_t *cpu);
uint8_t in_LSR(cpu6502_t *cpu);
uint8_t in_ROL(cpu6502_t *cpu);
uint8_t in_ROR(cpu6502_t *cpu);

// Jumps / calls
uint8_t in_JMP(cpu6502_t *cpu);
uint8_t in_JSR(cpu6502_t *cpu);
uint8_t in_RTS(cpu6502_t *cpu);
uint8_t in_RTI(cpu6502_t *cpu);

// Branches
uint8_t in_BCC(cpu6502_t *cpu);
uint8_t in_BCS(cpu6502_t *cpu);
uint8_t in_BEQ(cpu6502_t *cpu);
uint8_t in_BNE(cpu6502_t *cpu);
uint8_t in_BMI(cpu6502_t *cpu);
uint8_t in_BPL(cpu6502_t *cpu);
uint8_t in_BVC(cpu6502_t *cpu);
uint8_t in_BVS(cpu6502_t *cpu);

// Status flag changes
uint8_t in_CLC(cpu6502_t *cpu);
uint8_t in_SEC(cpu6502_t *cpu);
uint8_t in_CLD(cpu6502_t *cpu);
uint8_t in_SED(cpu6502_t *cpu);
uint8_t in_CLI(cpu6502_t *cpu);
uint8_t in_SEI(cpu6502_t *cpu);
uint8_t in_CLV(cpu6502_t *cpu);


// System
uint8_t in_NOP(cpu6502_t *cpu);
uint8_t in_BRK(cpu6502_t *cpu);
uint8_t in_XXX(cpu6502_t *cpu); /* catches unimplemented/illegal opcodes */

static void do_compare(cpu6502_t *cpu, uint8_t reg, uint8_t value);
static uint8_t do_branch(cpu6502_t *cpu, bool condition);
#endif