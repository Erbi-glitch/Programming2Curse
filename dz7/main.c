#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void uniq(const char *filename, ...) {
    va_list args;
    va_start(args, filename);
    
    int c_flag = 0, d_flag = 0, u_flag = 0, s_skip = 0;
    char *arg;
    
    while ((arg = va_arg(args, char *)) != NULL) {
        if (strcmp(arg, "-c") == 0) {
            c_flag = 1;
        } else if (strcmp(arg, "-d") == 0) {
            d_flag = 1;
        } else if (strcmp(arg, "-u") == 0) {
            u_flag = 1;
        } else if (strcmp(arg, "-s") == 0) {
            char *num_str = va_arg(args, char *);
            if (num_str == NULL) {
                fprintf(stderr, "Error: -s requires a number\n");
                return;
            }
            s_skip = atoi(num_str);
            if (s_skip < 0) {
                fprintf(stderr, "Error: skip count cannot be negative\n");
                return;
            }
        }
    }
    va_end(args);

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char prev_line[MAX_LINE_LENGTH] = "";
    char current_line[MAX_LINE_LENGTH];
    int count = 0;
    int first_line = 1;

    while (fgets(current_line, MAX_LINE_LENGTH, file)) {
        char *prev_compare = prev_line;
        char *curr_compare = current_line;
        
        for (int i = 0; i < s_skip; i++) {
            if (*prev_compare) prev_compare++;
            if (*curr_compare) curr_compare++;
        }

        if (first_line || strcmp(prev_compare, curr_compare) != 0) {
            if (!first_line) {
                if ((!d_flag && !u_flag) || 
                    (d_flag && count > 1) || 
                    (u_flag && count == 1)) {
                    if (c_flag) printf("%4d ", count);
                    printf("%s", prev_line);
                }
            }
            strcpy(prev_line, current_line);
            count = 1;
            first_line = 0;
        } else {
            count++;
        }
    }

    if (!first_line) {
        if ((!d_flag && !u_flag) || 
            (d_flag && count > 1) || 
            (u_flag && count == 1)) {
            if (c_flag) printf("%4d ", count);
            printf("%s", prev_line);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename [options]\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    
    if (argc == 2) {
        uniq(filename, NULL);
    } else if (argc == 3) {
        uniq(filename, argv[2], NULL);
    } else if (argc == 4) {
        uniq(filename, argv[2], argv[3], NULL);
    } else if (argc == 5) {
        uniq(filename, argv[2], argv[3], argv[4], NULL);
    } else if (argc == 6) {
        uniq(filename, argv[2], argv[3], argv[4], argv[5], NULL);
    } else {
        fprintf(stderr, "Too many arguments\n");
        return 1;
    }

    return 0;
}