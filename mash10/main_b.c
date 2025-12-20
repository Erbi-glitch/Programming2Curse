#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE 256

volatile sig_atomic_t child_ready = 0;
volatile sig_atomic_t parent_ready = 0;
volatile sig_atomic_t data_ready = 0;

void child_handler(int sig) {
    if (sig == SIGUSR1) {
        child_ready = 1;
    }
}

void parent_handler(int sig) {
    if (sig == SIGUSR2) {
        parent_ready = 1;
    }
}

void data_handler(int sig) {
    if (sig == SIGUSR1) {
        data_ready = 1;
    }
}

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

    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(1);
    }


    if (signal(SIGUSR1, child_handler) == SIG_ERR ||
        signal(SIGUSR2, parent_handler) == SIG_ERR) {
        perror("signal");
        exit(1);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        signal(SIGUSR1, data_handler);
        
        close(pipe_fd[1]);
        
    
        kill(getppid(), SIGUSR1);

        char buffer[MAX_LINE];
        ssize_t bytes_read;

        while (1) {
        
            while (!data_ready) {
                pause();
            }
            data_ready = 0;

            bytes_read = read(pipe_fd[0], buffer, MAX_LINE);
            if (bytes_read <= 0) {
                break;
            }
            buffer[bytes_read] = '\0';
            
            if (strcmp(buffer, "exit") == 0) {
            
                FILE *file = fopen(argv[1], "a");
                if (file == NULL) {
                    perror("fopen");
                    exit(1);
                }
                fprintf(file, "%s\n", buffer);
                fflush(file);
                fclose(file);
                
            
                kill(getppid(), SIGUSR2);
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


            kill(getppid(), SIGUSR2);
        }

        close(pipe_fd[0]);
        exit(0);
    } else {
        close(pipe_fd[0]);
        
    
        int wait_count = 0;
        while (!child_ready && wait_count < 10) {
            usleep(100000); 
            wait_count++;
        }
        
        if (!child_ready) {
            fprintf(stderr, "Child process not ready after 1 second\n");
            exit(1);
        }

        int fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd == -1) {
            perror("open");
            exit(1);
        }
        close(fd);

        char buffer[MAX_LINE];
        while (1) {
            printf("Enter a string: ");
            fflush(stdout); 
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

            write(pipe_fd[1], buffer, strlen(buffer) + 1);

        
            kill(pid, SIGUSR1);

    
            int wait_count = 0;
            while (!parent_ready && wait_count < 10) {
                usleep(100000);
                wait_count++;
            }
            
            if (!parent_ready) {
                fprintf(stderr, "Child processing timeout\n");
                break;
            }
            parent_ready = 0;

    
            if (strcmp(buffer, "exit") == 0) {
                break;
            }
        }

        close(pipe_fd[1]);
        

        int status;
        waitpid(pid, &status, 0);
    }

    return 0;
}