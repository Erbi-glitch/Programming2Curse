#include <stdio.h>
#include <limits.h>

// Макрос для вывода числа в двоичном виде
#define BINPRINT(x) do { \
    if ((x) == 0) { \
        printf("Zero!\n"); \
    } else { \
        unsigned long long value = (unsigned long long)(x); \
        int bits = sizeof(x) * CHAR_BIT; \
        int started = 0; \
        for (int i = bits - 1; i >= 0; i--) { \
            if (value & (1ULL << i)) { \
                putchar('1'); \
                started = 1; \
            } else if (started || i == 0) { \
                putchar('0'); \
            } \
        } \
        putchar('\n'); \
    } \
} while(0)

int main() {
    printf("=== Testing BINPRINT macro ===\n");
    
    char c = -3;
    if (c) BINPRINT(c); else printf("Zero!\n");
    
    BINPRINT((short)7);
    
    long x = 15;
    if (x) BINPRINT(x); else printf("Zero!\n");
    
    BINPRINT((long long)x);
    
    // Дополнительные тесты
    printf("\nAdditional tests:\n");
    BINPRINT((unsigned char)255);
    BINPRINT(0);
    BINPRINT(-1);
    
    return 0;
}