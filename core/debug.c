
#include "debug.h"

void printBinary(int n) {
    if (n == 0) {
        printf("0");
        return;
    }

    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        int bit = (n >> i) & 1;
        printf("%d", bit);
    }
}

void printBinaryUChar(uint8_t n) {
    if (n == 0) {
        printf("0");
        return;
    }

    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        int bit = (n >> i) & 1;
        printf("%d", bit);
    }
}
