#ifndef DEFINES_H
#define DEFINES_H

#define SETBIT(WORD, BITPOS)        ((WORD) |= (1U << (BITPOS)))
#define CLRBIT(WORD, BITPOS)        ((WORD) &= ~(1U << (BITPOS)))
#define CPLBIT(WORD, BITPOS)        ((WORD) ^= (1U << (BITPOS)))
#define READBIT(WORD, BITPOS)       (((WORD) >> (BITPOS)) & 1U)

#define WRITEBYTE(WORD, BYTE, POS)  ((WORD) = ((WORD) & ~(0xFFU << (POS))) | ((u32)(BYTE) << (POS)))

#endif
