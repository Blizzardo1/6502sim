#ifndef MAIN_H
#define MAIN_H

#include "../lib/dt.h"

/**
 * @brief This initializes the memory to zero.
 * @param mem The memory structure to reference. Cannot be null!
 */
void initialize_memory(MEM *mem);

/**
 * @brief Zeroes out the CPU and Memory.
 * @param cpu A reference to a CPU structure.
 * @param mem A reference to a MEM structure.
 * @remarks When you start up a 6502 computer, there will be random garbage data in the registers.
 * By targeting the reset vector 0xFFFC, and setting all registers and flags to zero, we effectively
 * start completely fresh.
 */
void reboot(CPU *cpu, MEM *mem);

#endif