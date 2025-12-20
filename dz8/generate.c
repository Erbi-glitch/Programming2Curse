#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number_of_values>\n", argv[0]);
        return 1;
    }

    int count = atoi(argv[1]);
    if (count <= 0) {
        fprintf(stderr, "Invalid number of values\n");
        return 1;
    }

    srand(time(NULL));
    int fd = open("data.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Failed to create file");
        return 1;
    }

    for (int i = 0; i < count; i++) {
        int32_t num;
        if (rand() % 4 == 0) {
            num = 0;
        } else {
            num = rand();
            if (rand() % 2 == 0) {
                num = -num;
            }
        }
        if (write(fd, &num, sizeof(num)) != sizeof(num)) {
            perror("Write error");
            close(fd);
            return 1;
        }
    }

    close(fd);
    printf("Generated %d values in data.bin\n", count);
    return 0;
}