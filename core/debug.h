
#ifndef DEBUG_H_
#define DEBUG_H_

#include <stdio.h>

#define IGNORE_PRINTF 0

#if IGNORE_PRINTF == 1
    #define printf(fmt, ...) {}
#endif




void printBinary(int n);


#endif /* DEBUG_H_ */
