#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#define BUFFER 100

int compare(const void *a, const void *b) {
    return (*(char*)a - *(char*)b);
}

int main(int argc, char* argv[]){
    char buf;
    int string;
    char* s = argv[1];
    int count_str = 1;
    int F = 0;
    // struct stat st;
    // stat(s, &st);
    FILE* fp = fopen(s, "r+");
    buf = fgetc(fp);
    // int count = fread(buf, sizeof(char), BUFFER, fp);
    while(buf != EOF){

        // printf("%c", buf);
        // printf("%d", buf[1]);
        if (buf == '\n'){
            count_str++;
            F = 1;
        }
        else{        
            F = 0;
        }
        buf = getc(fp);
    }
    if(!F){
        fprintf(fp, "\n");
    }
    else{ 
        count_str--;
    }
    // printf("%d\n", count_str);
    fseek(fp, 0, SEEK_SET);
    int mass[count_str];
    for(int i=0; i< count_str; i++){
        char res;
        int co = 0;
        res = fgetc(fp);
        while(res!='\n'){
            co++;
            // printf("%c", res);
            res = getc(fp);
        }
        mass[i] = co;
    }
    fseek(fp, 0, SEEK_SET);
    scanf("%d", &string);
    while(string != 0){

        int offset = 0;
        // printf("%d", string);
        for(int i = 0; i < string-1; i++){
            offset += mass[i]+1;
        }
        // offset++;
        fseek(fp, offset, SEEK_SET);
        char buffer[mass[string-1]];
        fgets(buffer, mass[string-1]+1, fp);
        for(int i=0; i<mass[string-1]+1; i++){
            printf("%c", buffer[i]);
        }
        scanf("%d", &string);
        fseek(fp, 0, SEEK_SET);
    }
    // FILE* fptr = fopen("temp.txt", "w");
    char so[count_str];
    fseek(fp, 0, SEEK_SET);
    for(int i=0; i<count_str; i++){
        so[i] = fgetc(fp);
        fseek(fp, mass[i]-1, SEEK_SET);
    }
    qsort(so, count_str, sizeof(char), compare);
    for(int i=0; i<count_str;i++){
        printf("%c", so[i]);
    }


}
