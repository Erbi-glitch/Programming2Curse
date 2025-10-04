#include <stdio.h>
#include <stdlib.h>

char* input_string_dynamic() {
    int capacity = 16; 
    int size = 0;      
    char *str = (char*)malloc(capacity * sizeof(char));
    
    if (str == NULL) {
        printf("Ошибка выделения памяти\n");
        return NULL;
    }
    
    char c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // Увеличиваем емкость при необходимости
        if (size >= capacity - 1) {
            capacity *= 2;
            char *temp = (char*)realloc(str, capacity * sizeof(char));
            if (temp == NULL) {
                printf("Ошибка перевыделения памяти \n");
                free(str);
                return NULL;
            }
            str = temp;
        }
        str[size++] = c;
    }
    str[size] = '\0';
    
    return str;
}

// Функция поиска первого вхождения подстроки
const char* find_substring(const char *str, const char *substr) {
    if (*substr == '\0') return str;
    
    const char *ptr_str;
    const char *ptr_sub;
    const char *start = str;
    
    while (*start) {
        ptr_str = start;
        ptr_sub = substr;
        
        while (*ptr_str && *ptr_sub && *ptr_str == *ptr_sub) {
            ptr_str++;
            ptr_sub++;
        }
        
        if (*ptr_sub == '\0') {
            return start;
        }
        start++;
    }
    
    return NULL;
}


// Функция удаления всех вхождений подстроки
char* remove_all_occurrences_dynamic(const char *str, const char *substr) {
    if (*substr == '\0') {
        char *result = (char*)malloc(1);
        if (result) *result = '\0';
        return result;
    }
    
    size_t sub_len = 0;
    while (substr[sub_len]) sub_len++;
    
    size_t str_len = 0;
    while (str[str_len]) str_len++;
    
    char *result = (char*)malloc((str_len + 1) * sizeof(char));
    if (result == NULL) {
        printf("Ошибка выделения памяти!\n");
        return NULL;
    }
    
    const char *src = str;
    char *dst = result;
    const char *ptr_sub;
    
    while (*src) {
        ptr_sub = substr;
        const char *temp_src = src;

        while (*ptr_sub && *temp_src == *ptr_sub) {
            temp_src++;
            ptr_sub++;
        }
        
        if (*ptr_sub == '\0') {
            src = temp_src;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = '\0';
    

    size_t result_len = dst - result;
    char *final_result = (char*)realloc(result, (result_len + 1) * sizeof(char));
    if (final_result != NULL) {
        return final_result;
    } else {
        return result; 
    }
}


int main() {
    char *s1 = NULL;
    char *s2 = NULL;
    
    printf("Введите строку S1: ");
    s1 = input_string_dynamic();
    if (s1 == NULL) {
        printf("Ошибка при вводе строки S1!\n");
        return 1;
    }
    
    printf("Введите подстроку S2: ");
    s2 = input_string_dynamic();
    if (s2 == NULL) {
        printf("Ошибка при вводе строки S2!\n");
        free(s1);
        return 1;
    }
    
    printf("\nРезультаты поиска:\n");
    const char *pos = s1;
    int count = 0;
    
    while ((pos = find_substring(pos, s2)) != NULL) {
        printf("Вхождение %d: %s\n", ++count, pos);
        pos++;
    }
    
    if (count == 0) {
        printf("Вхождений не найдено.\n");
    }
    
    char *result = remove_all_occurrences_dynamic(s1, s2);
    if (result != NULL) {
        printf("\nРезультат удаления: %s\n", result);
        free(result);
    } else {
        printf("Ошибка при удалении подстроки!\n");
    }
    
    free(s1);
    free(s2);
    
    return 0;
}