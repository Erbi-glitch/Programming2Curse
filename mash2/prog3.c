#include <stdio.h>  
#include <stdlib.h>  

// Функция для печати массива в случае a (биты в байте нумеруются справа налево, байты слева направо)
void print_a(char *array, int len) {
    for (int i = 0; i < len; i++) {
        unsigned char byte = array[i];
        for (int j = 7; j >= 0; j--) {
            printf("%d", (byte >> j) & 1);
        }
        printf(" ");
    }
    printf("\n"); 
}

// Функция для печати массива в случае b (сплошная нумерация битов от 0 до max_len)
void print_b(char *array, int len) {
    for (int i = 0; i <= len*8-1; i++) {
        int byte_index = i / 8;
        int bit_index = i % 8;
        printf("%d", (array[byte_index] >> bit_index) & 1);
    }
    printf("\n");
}

// Функция для обработки массива в случае a (биты в байте нумеруются справа налево)
void process_a(char *array, int len, int n) {
    int total_bits = len * 8;

    // Выделяем память для хранения каждого бита массива отдельно
    unsigned char *bits = (unsigned char *)malloc(total_bits * sizeof(unsigned char));
    if (bits == NULL) {
        return;
    }

    // Заполняем bits
    for (int i = 0; i < len; i++) {
        unsigned char byte = array[i];
        for (int j = 0; j < 8; j++) {
            // Извлекаем бит из байта 
            bits[i * 8 + j] = (byte >> (7 - j)) & 1;
        }
    }

    // Если n-ый бит равен 0
    if (bits[n] != 1) {
        free(bits);
        return;
    }

    int start = n;
    while (start >= 0 && bits[start] == 1){
        start--;
    }
    start++; // Возвращаемся к последней единице

    int end = n;
    while (end < total_bits && bits[end] == 1){
        end++;
    }
    end--; // Возвращаемся к последней единице

    // Обнуляем все биты
    for (int i = start; i <= end; i++)
        bits[i] = 0;

    // Преобразуем массив битов обратно в байты
    for (int i = 0; i < len; i++) {
        unsigned char byte = 0;
        for (int j = 0; j < 8; j++) {
            // Устанавливаем биты в байте
            byte = byte | (bits[i * 8 + j] << (7 - j));
        }
        array[i] = byte;
    }

    free(bits);
}

// Функция для обработки массива в случае b (сплошная нумерация битов)
void process_b(char *array, int byte_len, int n) {
    int total_bits = byte_len * 8;

    // Выделяем память
    unsigned char *bits = (unsigned char *)malloc(total_bits * sizeof(unsigned char));
    if (bits == NULL) {
        perror("malloc");
        return;
    }

    for (int i = 0; i < byte_len; i++) {
        unsigned char byte = array[i];
        for (int j = 0; j < 8; j++) {
            bits[i * 8 + j] = (byte >> j) & 1;
        }
    }

    if (bits[n] != 1) {
        free(bits);
        return;
    }

    int start = n;
    while (start >= 0 && bits[start] == 1){
        start--;
    }
    start++;

 
    int end = n;
    while (end < total_bits && bits[end] == 1)
        end++;
    end--;

    for (int i = start; i <= end; i++)
        bits[i] = 0;

    // Преобразуем массив битов обратно
    for (int i = 0; i < byte_len; i++) {
        unsigned char byte = 0;
        for (int j = 0; j < 8; j++) {
            byte |= (bits[i * 8 + j] << j);
        }
        array[i] = byte;
    }

    free(bits);
}


int main() {
    char array[2] = {0x1F, 0x34};
    int byte_len = 2;
    int n = 0;

    printf("a:\n");
    print_a(array, byte_len);
    printf("input n: \n");
    scanf("%d", &n);
    process_a(array, byte_len, n); 
    printf("After: ");
    print_a(array, byte_len);


    array[0] = 0x2F;
    array[1] = 0x7F;

    printf("b:\n");
    print_b(array, byte_len);
    process_b(array, byte_len, n); 
    printf("After: ");
    print_b(array, byte_len);

    return 0;
}