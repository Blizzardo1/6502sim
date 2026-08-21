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
uint8_t in_NOP(cpu6502_t *cpu);
uint8_t in_BRK(cpu6502_t *cpu);
uint8_t in_XXX(cpu6502_t *cpu); /* catches unimplemented/illegal opcodes */


#endif