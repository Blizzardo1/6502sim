// This is the Data Table. All Structures will live here.

#ifndef DT_H
#define DT_H

typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef unsigned int u32;

#define MAX_DATA 65536

/**
 * @brief 6502 CPU Structure.
 * @remarks This is the MOS 6502 Processor Architecture as laid out in https://6502.org/users/obelisk/6502/registers.html.
 */
typedef struct SCPU {
    /**
     * @brief Program Counter
     */
    WORD PC;
    /**
     * @brief Stack Pointer.
     */
    BYTE SP;

    /**
     * @brief Accumulator Register.
     */
    BYTE A;
    /**
     * @brief Index Register X.
     */
    BYTE X;
    /**
     * @brief Index Register Y.
     */
    BYTE Y;

    /**
     * @brief Carry Flag.
     */
    BYTE CF;
    /**
     * @brief Zero Flag.
     */
    BYTE ZF;
    /**
     * @brief Interrupt Disable Flag.
     */
    BYTE ID;
    /**
     * @brief Decimal Mode Flag.
     */
    BYTE DM;
    /**
     * @brief Break Command Flag.
     */
    BYTE BC;
    /**
     * @brief Overflow Flag.
     */
    BYTE OF;
    /**
     * @brief Negative Flag.
     */
    BYTE NF;
} CPU;


/**
 * @brief Memory Structure.
 * @remarks This by default holds 65,536 Bytes (64Kb) Memory. The value is controlled by MAX_DATA.
 */
typedef struct SMEM {
    /**
     * @brief The entire memory region
     */
    BYTE Data[MAX_DATA];

} MEM;


#endif