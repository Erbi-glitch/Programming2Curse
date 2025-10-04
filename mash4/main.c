#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Функция для удаления цифры из числа
double change_d(double d, char c) {
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "%.15g", d);
    
    char new_buffer[100];
    int j = 0;
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] != c) {
            new_buffer[j++] = buffer[i];
        }
    }
    new_buffer[j] = '\0';
    
    char* endptr;
    double result = strtod(new_buffer, &endptr);
    return (endptr == new_buffer) ? 0.0 : result;
}

// Функция для получения первой цифры числа
char get_first_digit(double d) {
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "%.15g", d);
    
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (isdigit(buffer[i])) {
            return buffer[i];
        }
    }
    return '0';
}

// Функции сравнения для сортировки
int compare_upper(const void* a, const void* b) {
    return (*(char*)a - *(char*)b);
}

int compare_lower(const void* a, const void* b) {
    return (*(char*)b - *(char*)a);
}

int main(int argc, char* argv[]) {
    // Подсчет общего количества чисел и длины результирующей строки
    int count_numbers = 0;
    int total_len = 0;
    
    for (int i = 1; i < argc; i++) {
        total_len += strlen(argv[i]);
        char* temp = argv[i];
        while (*temp) {
            char* end;
            strtod(temp, &end);
            if (end > temp) {
                count_numbers++;
                temp = end;
            } else {
                temp++;
            }
        }
    }

    // Выделение памяти для чисел и результирующей строки
    double* numbers = malloc(count_numbers * sizeof(double));
    char* result_str = malloc(total_len + 1);
    
    int num_index = 0;
    int str_index = 0;

    // Извлечение чисел и формирование строки
    for (int i = 1; i < argc; i++) {
        char* temp = argv[i];
        while (*temp) {
            char* end;
            double num = strtod(temp, &end);
            
            if (end > temp) {
                numbers[num_index++] = num;
                temp = end;
            } else {
                result_str[str_index++] = *temp;
                temp++;
            }
        }
    }
    result_str[str_index] = '\0';

    // Вывод исходных данных
    printf("Numbers: ");
    for (int i = 0; i < count_numbers; i++) {
        printf("%f ", numbers[i]);
    }
    printf("\n");
    printf("String: %s\n", result_str);

    // Задание 2: Удаление первой цифры из каждого числа
    printf("\nAfter removing first digit:\n");
    for (int i = 0; i < count_numbers; i++) {
        char first_digit = get_first_digit(numbers[i]);
        numbers[i] = change_d(numbers[i], first_digit);
        printf("%f ", numbers[i]);
    }
    printf("\n");

    // Задание 3: Сортировка строки
    int len = strlen(result_str);
    char* letters = malloc(len + 1);
    int letter_count = 0;
    
    // Извлекаем только буквы
    for (int i = 0; i < len; i++) {
        if (isalpha(result_str[i])) {
            letters[letter_count++] = result_str[i];
        }
    }
    letters[letter_count] = '\0';

    // Разделяем на заглавные и строчные
    int upper_count = 0, lower_count = 0;
    for (int i = 0; i < letter_count; i++) {
        if (isupper(letters[i])) upper_count++;
        else lower_count++;
    }

    char* upper = malloc(upper_count + 1);
    char* lower = malloc(lower_count + 1);
    
    int u_idx = 0, l_idx = 0;
    for (int i = 0; i < letter_count; i++) {
        if (isupper(letters[i])) {
            upper[u_idx++] = letters[i];
        } else {
            lower[l_idx++] = letters[i];
        }
    }
    upper[u_idx] = '\0';
    lower[l_idx] = '\0';

    qsort(upper, u_idx, sizeof(char), compare_upper);
    qsort(lower, l_idx, sizeof(char), compare_lower);

    // Собираем результирующую строку
    char* sorted_str = malloc(letter_count + 1);
    memcpy(sorted_str, upper, u_idx);
    memcpy(sorted_str + u_idx, lower, l_idx);
    sorted_str[letter_count] = '\0';

    printf("\nSorted string: %s\n", sorted_str);

    free(numbers);
    free(result_str);
    free(letters);
    free(upper);
    free(lower);
    free(sorted_str);

    return 0;
}