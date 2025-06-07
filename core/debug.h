
#ifndef DEBUG_H_
#define DEBUG_H_

#include <stdio.h>
#include <stdint.h>

#define IGNORE_PRINTF 1

#if IGNORE_PRINTF == 1
    #define printf(fmt, ...) {}
#endif




void printBinary(int n);
void printBinaryUChar(uint8_t n);


#endif /* DEBUG_H_ */
