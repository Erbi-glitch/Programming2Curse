#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

void print_exit_status(int status, const char *prog_name) {
    if (WIFEXITED(status)) {
        printf("Программа %s завершилась нормально с кодом: %d\n", 
               prog_name, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Программа %s завершена по сигналу: %d\n", 
               prog_name, WTERMSIG(status));
    } else if (WIFSTOPPED(status)) {
        printf("Программа %s остановлена сигналом: %d\n", 
               prog_name, WSTOPSIG(status));
    } else {
        printf("Программа %s завершилась непонятным образом\n", prog_name);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 6) {
        fprintf(stderr, "Использование: %s <prog1> <N1> <prog2> <N2> <p|s>\n", argv[0]);
        fprintf(stderr, "  p - параллельное выполнение\n");
        fprintf(stderr, "  s - последовательное выполнение\n");
        return 1;
    }
    
    char *prog1 = argv[1];
    char *N1_str = argv[2];
    char *prog2 = argv[3];
    char *N2_str = argv[4];
    char mode = argv[5][0];
    
    if (mode != 'p' && mode != 's') {
        fprintf(stderr, "Режим должен быть 'p' или 's'\n");
        return 1;
    }
    
    pid_t pid1, pid2;
    int status1, status2;
    
    if (mode == 'p') {
        printf("=== Параллельный запуск ===\n");
        
        pid1 = fork();
        if (pid1 == 0) {
            // Дочерний процесс 1
            execl(prog1, prog1, N1_str, NULL);
            perror("execl");
            exit(1);
        } else if (pid1 < 0) {
            perror("fork");
            exit(1);
        }
        
        pid2 = fork();
        if (pid2 == 0) {
            // Дочерний процесс 2
            execl(prog2, prog2, N2_str, NULL);
            perror("execl");
            exit(1);
        } else if (pid2 < 0) {
            perror("fork");
            exit(1);
        }

        waitpid(pid1, &status1, 0);
        waitpid(pid2, &status2, 0);
        
    } else {

        printf("=== Последовательный запуск ===\n");
        
        pid1 = fork();
        if (pid1 == 0) {
            // Дочерний процесс 1
            execl(prog1, prog1, N1_str, NULL);
            perror("execl");
            exit(1);
        } else if (pid1 < 0) {
            perror("fork");
            exit(1);
        }
        
        waitpid(pid1, &status1, 0);
        
        pid2 = fork();
        if (pid2 == 0) {
            // Дочерний процесс 2
            execl(prog2, prog2, N2_str, NULL);
            perror("execl");
            exit(1);
        } else if (pid2 < 0) {
            perror("fork");
            exit(1);
        }
        
        // Ждем завершения второго процесса
        waitpid(pid2, &status2, 0);
    }
    
    printf("\n=== Результаты выполнения ===\n");
    print_exit_status(status1, prog1);
    print_exit_status(status2, prog2);
    
    return 0;
}