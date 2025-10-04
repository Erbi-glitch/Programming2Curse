#include <stdio.h>
#include <stdlib.h>

typedef int STYPE;
typedef unsigned int UTYPE;


// Функция для вывода массива в двоичном виде
void print_char_array_binary(const char *array, int max_len) {
    for (int i = 0; i < max_len; i++) {
        for (int j = 7; j >= 0; j--) {
            printf("%d", (array[i] >> j) & 1);
        }
        printf(" ");
    }
    printf("\n");
}


// Задача 1: Поиск наиболее подходящей свободной области
int find_best_free_region(const char *array, int max_len, int n, int *region_length) {
    for (int i = 0; i <= max_len * 8 - n; i++) {
        int j;
        for (j = 0; j < n; j++) {
            int byte_index = (i + j) / 8;
            int bit_in_byte = 7 - ((i + j) % 8);
            if (((array[byte_index] >> bit_in_byte) & 1) != 0){
                break;
            }
        }
        if (j == n) {
            *region_length = n;
            return i;
        }
    }
    *region_length = 0;
    return -1;
}

// Функция для вывода числа в двоичном виде
void print_binary(STYPE x) {
    UTYPE ux = (UTYPE)x;
    int bits = sizeof(STYPE) * 8;
    for (int i = bits - 1; i >= 0; i--) {
        printf("%d", (ux >> i) & 1);
        if (i % 8 == 0) printf(" ");
    }
    printf("\n");
}

// Задача 2
void invert_odd_bits_if_latin(STYPE *x, int n) {
    if (n < 1 || n > sizeof(STYPE)) return;

    UTYPE ux = (UTYPE)*x;
    int shift = (n - 1) * 8;
    unsigned char byte = (ux >> shift) & 0xFF;

    if ((byte >= 'A' && byte <= 'Z') || (byte >= 'a' && byte <= 'z')) {
        UTYPE mask = 0;
        for (int i = 0; i < sizeof(STYPE) * 8; i++) {
            if (i % 2 == 1) {
                mask |= (1ULL << i);
            }
        }
        *x = (STYPE)(ux ^ mask);
    }
}

// Задача 3
void fill_spiral(int **matrix, int M, int N) {
    int top = 0, bottom = M - 1, left = 0, right = N - 1;
    int num = 1;

    while (top <= bottom && left <= right) {
        for (int col = left; col <= right; col++)
            matrix[top][col] = num++;
        top++;

        for (int row = top; row <= bottom; row++)
            matrix[row][right] = num++;
        right--;

        if (top <= bottom) {
            for (int col = right; col >= left; col--)
                matrix[bottom][col] = num++;
            bottom--;
        }

        if (left <= right) {
            for (int row = bottom; row >= top; row--)
                matrix[row][left] = num++;
            left++;
        }
    }
}

int main() {
    printf("=== Задача 1 ===\n");
    char arr[] = {0xFF, 0x00, 0xFF, 0x00};
    int max_len = 4;
    int n = 8;
    int region_length;

    printf("Array: ");
    print_char_array_binary(arr, max_len);

    int start_bit = find_best_free_region(arr, max_len, n, &region_length);
    if (start_bit != -1) {
        printf("Found region: start bit=%d, length=%d\n", start_bit, region_length);
    } else {
        printf("Region not found\n");
    }

    printf("\n=== Задача 2 ===\n");
    STYPE x;
    int byte_num;
    printf("Enter number and byte number: ");
    scanf("%d %d", &x, &byte_num);

    printf("Before: ");
    print_binary(x);
    invert_odd_bits_if_latin(&x, byte_num);
    printf("After:  ");
    print_binary(x);

    printf("\n=== Задача 3 ===\n");
    int M, N;
    printf("Enter M and N: ");
    scanf("%d %d", &M, &N);

    int **matrix = (int **)malloc(M * sizeof(int *));
    for (int i = 0; i < M; i++) {
        matrix[i] = (int *)malloc(N * sizeof(int));
    }

    fill_spiral(matrix, M, N);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < M; i++){
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}