#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char first_char;
    int length;
    long offset;
} LineInfo;

int compare_by_char(const void *a, const void *b) {
    const LineInfo *la = (const LineInfo *)a;
    const LineInfo *lb = (const LineInfo *)b;
    return la->first_char - lb->first_char;
}


int compare_by_length(const void *a, const void *b) {
    const LineInfo *la = (const LineInfo *)a;
    const LineInfo *lb = (const LineInfo *)b;
    return la->length - lb->length;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char* filename = argv[1];
    FILE* fp = fopen(filename, "r+");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // 1) 
    int count_str = 0;
    int last_char_newline = 1;
    int ch;
    

    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            count_str++;
            last_char_newline = 1;
        } else {
            last_char_newline = 0;
        }
    }
    
    if (!last_char_newline && ftell(fp) > 0) {
        fputc('\n', fp);
        count_str++;
    }
    
    printf("Number of lines: %d\n", count_str);
    fflush(stdout);
    
    if (count_str == 0) {
        fclose(fp);
        printf("File is empty\n");
        return 0;
    }
    
    // 2)
    LineInfo *lines = (LineInfo*)malloc(count_str * sizeof(LineInfo));
    if (lines == NULL) {
        printf("Memory allocation error\n");
        fclose(fp);
        return 1;
    }
    
    // Заполняем информацию о строках
    fseek(fp, 0, SEEK_SET);
    for (int i = 0; i < count_str; i++) {
        lines[i].offset = ftell(fp);
        
        int ch = fgetc(fp);
        lines[i].first_char = ch;
        
        int line_length = 1;
        while ((ch = fgetc(fp)) != EOF && ch != '\n') {
            line_length++;
        }
        lines[i].length = line_length;
        
        if (ch == EOF) break;
    }
    
    // 2a) 
    int string;
    printf("Enter line number (0 to exit): ");
    while (scanf("%d", &string) == 1 && string != 0) {
        if (string < 1 || string > count_str) {
            printf("Line %d doesn't exist\n", string);
        } else {
            int idx = string - 1;
            fseek(fp, lines[idx].offset, SEEK_SET);
            
            char *buffer = (char*)malloc(lines[idx].length + 2);
            if (buffer) {
                for (int i = 0; i < lines[idx].length; i++) {
                    buffer[i] = fgetc(fp);
                }
                buffer[lines[idx].length] = '\0';
                printf("%s\n", buffer);
                free(buffer);
            }
        }
        printf("Enter line number (0 to exit): ");
    }
    
    // 2b)
    FILE* fptr = fopen("sorted_output.txt", "w");
    if (fptr == NULL) {
        printf("Error creating output file\n");
        free(lines);
        fclose(fp);
        return 1;
    }
    
    LineInfo *lines_copy = (LineInfo*)malloc(count_str * sizeof(LineInfo));
    if (lines_copy == NULL) {
        printf("Memory allocation error\n");
        free(lines);
        fclose(fp);
        fclose(fptr);
        return 1;
    }
    memcpy(lines_copy, lines, count_str * sizeof(LineInfo));
    
    qsort(lines, count_str, sizeof(LineInfo), compare_by_char);
    fprintf(fptr, "=== Sorted by first character ===\n");
    for (int i = 0; i < count_str; i++) {
        fseek(fp, lines[i].offset, SEEK_SET);
        
        for (int j = 0; j < lines[i].length; j++) {
            int ch = fgetc(fp);
            if (ch != EOF) {
                fputc(ch, fptr);
            }
        }
        fputc('\n', fptr);
    }
    
    qsort(lines_copy, count_str, sizeof(LineInfo), compare_by_length);
    fprintf(fptr, "\n=== Sorted by length ===\n");
    for (int i = 0; i < count_str; i++) {
        fseek(fp, lines_copy[i].offset, SEEK_SET);
        
        for (int j = 0; j < lines_copy[i].length; j++) {
            int ch = fgetc(fp);
            if (ch != EOF) {
                fputc(ch, fptr);
            }
        }
        fputc('\n', fptr);
    }
    
    fclose(fptr);
    free(lines_copy);
    free(lines);
    fclose(fp);
    
    printf("Sorted file created: sorted_output.txt\n");
    return 0;
}