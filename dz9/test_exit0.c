#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <N>\n", argv[0]);
        return 1;
    }
    
    int N = atoi(argv[1]);
    for (int i = 0; i < N; i++) {
        printf("PID: %d\n", getpid());
    }
    
    exit(0);
}