#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAXLEN 256

// Прототипы функций
void f1(const char* filename, int n);
void f2(const char* filename, int n);
void f3(const char* filename, int n);
void process_file(const char* filename, int n, void (**funcs)(const char*, int), int count, int *indices);
void multi_process(const char* filename, int n, ...);

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Использование: %s <filename> <n> <func1> [func2] ...\n", argv[0]);
        printf("Номера функций: 1 - удаление длинных строк, 2 - перенос первых строк, 3 - перенос последних строк\n");
        return 1;
    }

    const char* filename = argv[1];
    int n = atoi(argv[2]);
    
    void (*functions[])(const char*, int) = {f1, f2, f3};
    int num_funcs = argc - 3;
    int *func_indices = malloc(num_funcs * sizeof(int));
    
    for (int i = 0; i < num_funcs; i++) {
        func_indices[i] = atoi(argv[3 + i]) - 1;
        if (func_indices[i] < 0 || func_indices[i] > 2) {
            printf("Ошибка: неверный номер функции %d\n", func_indices[i] + 1);
            free(func_indices);
            return 1;
        }
    }

    process_file(filename, n, functions, num_funcs, func_indices);
    
    free(func_indices);

    printf("\nПримеры вызова multi_process:\n");
    
    printf("\nС одной функцией:\n");
    multi_process(filename, n, f1, NULL);
    
    printf("\nС двумя функциями:\n");
    multi_process(filename, n, f1, f2, NULL);
    
    printf("\nС тремя функциями:\n");
    multi_process(filename, n, f1, f2, f3, NULL);

    return 0;
}

void process_file(const char* filename, int n, void (**funcs)(const char*, int), int count, int *indices) {
    for (int i = 0; i < count; i++) {
        if (indices[i] >= 0 && indices[i] <= 2) {
            funcs[indices[i]](filename, n);
        }
    }
}

void multi_process(const char* filename, int n, ...) {
    va_list args;
    va_start(args, n);
    
    void (*func)(const char*, int);
    while ((func = va_arg(args, void (*)(const char*, int))) != NULL) {
        func(filename, n);
    }
    
    va_end(args);
}

// Вспомогательная функция для чтения количества строк
int count_lines(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return -1;
    
    int count = 0;
    char buffer[MAXLEN];
    while (fgets(buffer, MAXLEN, file)) {
        count++;
    }
    
    fclose(file);
    return count;
}

void f1(const char* filename, int n) {
    printf("Выполняется f1: удаление строк длиннее %d\n", n);
    
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка открытия файла\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        fclose(file);
        printf("Ошибка создания временного файла\n");
        return;
    }

    char buffer[MAXLEN];
    int removed = 0;

    while (fgets(buffer, MAXLEN, file)) {
        int len = strlen(buffer);
        // Учитываем символ новой строки
        if (len > 0 && buffer[len-1] == '\n') len--;
        
        if (len <= n) {
            fputs(buffer, temp);
        } else {
            removed++;
        }
    }

    fclose(file);
    fclose(temp);

    remove(filename);
    rename("temp.txt", filename);

    printf("Удалено строк: %d\n", removed);
}

void f2(const char* filename, int n) {
    printf("Выполняется f2: перенос %d первых строк в конец\n", n);
    
    int total_lines = count_lines(filename);
    if (total_lines <= n) {
        printf("Строк в файле <= n. Файл не изменен.\n");
        return;
    }

    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка открытия файла\n");
        return;
    }

    // Читаем n первых строк
    char **lines = malloc(n * sizeof(char*));
    for (int i = 0; i < n; i++) {
        lines[i] = malloc(MAXLEN * sizeof(char));
        if (!fgets(lines[i], MAXLEN, file)) {
            break;
        }
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        fclose(file);
        for (int i = 0; i < n; i++) free(lines[i]);
        free(lines);
        return;
    }

    char buffer[MAXLEN];
    while (fgets(buffer, MAXLEN, file)) {
        fputs(buffer, temp);
    }

    for (int i = 0; i < n; i++) {
        fputs(lines[i], temp);
        free(lines[i]);
    }

    free(lines);
    fclose(file);
    fclose(temp);

    remove(filename);
    rename("temp.txt", filename);
    printf("Первые %d строк перемещены в конец файла\n", n);
}

void f3(const char* filename, int n) {
    printf("Выполняется f3: перенос %d последних строк в начало\n", n);
    
    int total_lines = count_lines(filename);
    if (total_lines <= n) {
        printf("Строк в файле <= n. Файл не изменен.\n");
        return;
    }

    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка открытия файла\n");
        return;
    }

    char **last_lines = malloc(n * sizeof(char*));
    for (int i = 0; i < n; i++) {
        last_lines[i] = malloc(MAXLEN * sizeof(char));
    }

    char buffer[MAXLEN];
    int current_line = 0;

    while (fgets(buffer, MAXLEN, file)) {
        int index = current_line % n;
        strcpy(last_lines[index], buffer);
        current_line++;
    }

    fclose(file);

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        for (int i = 0; i < n; i++) free(last_lines[i]);
        free(last_lines);
        return;
    }

    int start_index = (current_line - n) % n;
    for (int i = 0; i < n; i++) {
        int index = (start_index + i) % n;
        fputs(last_lines[index], temp);
    }

    file = fopen(filename, "r");
    for (int i = 0; i < current_line - n; i++) {
        fgets(buffer, MAXLEN, file);
        fputs(buffer, temp);
    }

    for (int i = 0; i < n; i++) {
        free(last_lines[i]);
    }
    free(last_lines);
    
    fclose(file);
    fclose(temp);

    remove(filename);
    rename("temp.txt", filename);
    printf("Последние %d строк перемещены в начало файла\n", n);
}