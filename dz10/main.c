#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

void reverse_string(char *str, int len) {
    int i = 0, j = len - 1;
    while (i < j) {
        char tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
        i++;
        j--;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int pipe_to_child[2], pipe_to_parent[2];
    if (pipe(pipe_to_child) == -1 || pipe(pipe_to_parent) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        close(pipe_to_child[1]);
        close(pipe_to_parent[0]);

        char buffer[1024];
        ssize_t nbytes;

        while ((nbytes = read(pipe_to_child[0], buffer, sizeof(buffer))) > 0) {
            int len = nbytes;
            if (len > 0 && buffer[len-1] == '\n') {
                reverse_string(buffer, len-1);
            } else {
                reverse_string(buffer, len);
            }
            write(pipe_to_parent[1], buffer, nbytes);
        }

        close(pipe_to_child[0]);
        close(pipe_to_parent[1]);
        exit(0);
    } else {
        close(pipe_to_child[0]);
        close(pipe_to_parent[1]);

        FILE *file = fopen(argv[1], "r+");
        if (!file) {
            perror("fopen");
            exit(1);
        }

        char line_buf[1024];
        char reversed_buf[1024];
        long current_pos;

        while (fgets(line_buf, sizeof(line_buf), file)) {
            current_pos = ftell(file) - strlen(line_buf);
            
            write(pipe_to_child[1], line_buf, strlen(line_buf));
            
            ssize_t nbytes = read(pipe_to_parent[0], reversed_buf, sizeof(reversed_buf));
            
            fseek(file, current_pos, SEEK_SET);
            fwrite(reversed_buf, 1, nbytes, file);
            fflush(file);
        }

        close(pipe_to_child[1]);
        close(pipe_to_parent[0]);
        wait(NULL);
        fclose(file);
    }

    return 0;
}