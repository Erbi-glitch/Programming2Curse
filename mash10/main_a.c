#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE 256

//программа для пункта А

void replace_spaces_with_stars(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') {
            str[i] = '*';
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int parent_to_child[2];
    int child_to_parent[2];
    if (pipe(parent_to_child) == -1 || pipe(child_to_parent) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        close(parent_to_child[1]);
        close(child_to_parent[0]);

        char buffer[MAX_LINE];
        ssize_t bytes_read;

        while ((bytes_read = read(parent_to_child[0], buffer, MAX_LINE)) > 0) {
            buffer[bytes_read] = '\0';
            
            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            replace_spaces_with_stars(buffer);

            FILE *file = fopen(argv[1], "a");
            if (file == NULL) {
                perror("fopen");
                exit(1);
            }
            fprintf(file, "%s\n", buffer);
            fflush(file);
            fclose(file);

            write(child_to_parent[1], "DONE", 4);
        }

        close(parent_to_child[0]);
        close(child_to_parent[1]);
        exit(0);
    } else {

        close(parent_to_child[0]);
        close(child_to_parent[1]);

        char buffer[MAX_LINE];
        int fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd == -1) {
            perror("open");
            exit(1);
        }
        close(fd);

        while (1) {
            printf("Enter a string: ");
            if (fgets(buffer, MAX_LINE, stdin) == NULL) {
                break;
            }

            buffer[strcspn(buffer, "\n")] = '\0';

            FILE *file = fopen(argv[1], "a");
            if (file == NULL) {
                perror("fopen");
                exit(1);
            }
            fprintf(file, "%s\n", buffer);
            fflush(file);
            fclose(file);

            write(parent_to_child[1], buffer, strlen(buffer) + 1);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            char ack[4];
            read(child_to_parent[0], ack, 4);
        }

        close(parent_to_child[1]);
        close(child_to_parent[0]);
        wait(NULL);
    }

    return 0;
}