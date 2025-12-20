#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdint.h>
#include <string.h>

int is_same_file(const char *name1, const char *name2) {
    struct stat stat1, stat2;
    if (stat(name1, &stat1) == -1 || stat(name2, &stat2) == -1) {
        return 0;
    }
    return stat1.st_ino == stat2.st_ino && stat1.st_dev == stat2.st_dev;
}

void process_file(int fd_in, int fd_out) {
    off_t size = lseek(fd_in, 0, SEEK_END);
    if (size == -1 || size % sizeof(int32_t) != 0) {
        return;
    }
    lseek(fd_in, 0, SEEK_SET);

    int32_t buffer[5];
    ssize_t to_read = size / sizeof(int32_t);
    ssize_t read_pos = 0;
    ssize_t write_odd = 0;
    ssize_t write_zero = 0;
    ssize_t write_even = to_read - 1;

    while (read_pos < to_read) {
        ssize_t chunk = (to_read - read_pos) > 5 ? 5 : (to_read - read_pos);
        if (read(fd_in, buffer, chunk * sizeof(int32_t)) != chunk * sizeof(int32_t)) {
            break;
        }

        for (ssize_t i = 0; i < chunk; i++) {
            int32_t num = buffer[i];
            if (num % 2 != 0) {
                lseek(fd_in, write_odd * sizeof(int32_t), SEEK_SET);
                write(fd_in, &num, sizeof(num));
                write_odd++;
            } else if (num == 0) {
                write_zero++;
            }
        }
        read_pos += chunk;
    }

    write_zero += write_odd;
    lseek(fd_in, 0, SEEK_SET);
    read_pos = 0;

    while (read_pos < to_read) {
        ssize_t chunk = (to_read - read_pos) > 5 ? 5 : (to_read - read_pos);
        if (read(fd_in, buffer, chunk * sizeof(int32_t)) != chunk * sizeof(int32_t)) {
            break;
        }

        for (ssize_t i = 0; i < chunk; i++) {
            int32_t num = buffer[i];
            if (num % 2 == 0 && num != 0) {
                while (write_even >= write_zero) {
                    int32_t temp;
                    lseek(fd_in, write_even * sizeof(int32_t), SEEK_SET);
                    read(fd_in, &temp, sizeof(temp));
                    if (temp % 2 == 0 && temp != 0) {
                        write_even--;
                    } else {
                        break;
                    }
                }
                if (write_even >= write_zero) {
                    lseek(fd_in, write_even * sizeof(int32_t), SEEK_SET);
                    write(fd_in, &num, sizeof(num));
                    write_even--;
                }
            }
        }
        read_pos += chunk;
    }

    lseek(fd_in, 0, SEEK_SET);
    char num_str[20];
    for (ssize_t i = 0; i < to_read; i++) {
        int32_t num;
        read(fd_in, &num, sizeof(num));
        int len = snprintf(num_str, sizeof(num_str), "%d", num);
        if (i > 0) {
            write(fd_out, " ", 1);
        }
        write(fd_out, num_str, len);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    if (is_same_file(argv[1], argv[2])) {
        fprintf(stderr, "Input and output files are the same. Aborting.\n");
        return 1;
    }

    int fd_in = open(argv[1], O_RDWR);
    if (fd_in == -1) {
        perror("Failed to open input file");
        return 1;
    }

    int fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out == -1) {
        perror("Failed to create output file");
        close(fd_in);
        return 1;
    }

    process_file(fd_in, fd_out);

    close(fd_in);
    close(fd_out);
    return 0;
}