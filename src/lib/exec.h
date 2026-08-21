#ifndef EXEC_H
#define EXEC_H

#include "dt.h"
#include "instruction.h"

/**
 * @brief This will set the given value at the specified address.
 *
 * @param mem A reference to a MEM structure.
 * @param address The address of which to set the value.
 * @param value The value.
 */
void mem_write(MEM *mem, WORD address, BYTE value);

/**
 * @brief This will read the value at the specified address.
 *
 * @param mem A reference to a MEM structure.
 * @param address The address of which to read the value from.
 * @return BYTE The value at the given address.
 */
BYTE mem_read(MEM *mem, WORD address);

/**
 * @brief Fetches an instruction from memory and increments the Program Counter.
 * @param cpu A reference to a CPU structure.
 * @param mem A reference to a MEM structure.
 */
BYTE fetch(CPU *cpu, MEM *mem);

/**
 * @brief Executes the given instruction set in memory at the location offset by the program counter.
 *
 * @param cpu A reference to a CPU structure.
 * @param mem A reference to a MEM structure.
 * @param cycles The number of cycles the instruction will take.
 */
void execute(CPU *cpu, MEM *mem, u32 cycles);


#endif