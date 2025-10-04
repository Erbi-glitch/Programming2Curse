#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define n 4

void* function(){
    char p;
    size_t cap = n;
    void* ad = malloc(sizeof(char) * n);
    char* res = ad;
    size_t len = 0;
    p = getchar();
    while(p!='\n' && p!=EOF){

        if (len+1 >= cap){
            cap += n;
            char* temp = (char*)malloc(sizeof(char)*cap);
            if(temp == NULL){
                free(res);
                return NULL;
            }
            memcpy(temp, res, len);
            free(res);
            res = temp;
        }
        res[len++] = (char)p;
        p = getchar();
    }
    res[len] = '\0';
    return res;
}


void swap_ij(char* str, int i, int j){
    int count = 0;
    char* words[100];
    char* temp_str = strdup(str);
    
    char* token = strtok(temp_str, " ");
    while (token != NULL){
        words[count++] = token;
        token = strtok(NULL, " ");
    }

    char* temp = words[i - 1];
    words[i - 1] = words[j - 1];
    words[j - 1] = temp;

    char* ptr = str;
    for (int k = 0; k < count; k++) {
        size_t word_len = strlen(words[k]);
        memcpy(ptr, words[k], word_len);
        ptr += word_len;
        
        if (k < count - 1) {
            *ptr++ = ' ';
        }
    }
    *ptr = '\0';
    
    free(temp_str);
}


int main(){
    int i, j;
    printf("Input: ");
    // char* str = (char*) function();
    char* re = function();
    printf("input i,j: ");
    scanf("%d %d", &i, &j);
    getchar();
    swap_ij(re, i ,j);
    printf("Output: %s\n", re);
    free(re);

    // free(str);
    return 0;
}