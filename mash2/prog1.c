#include <stdio.h>

void print(int temp){
    for (int i = sizeof(temp)*8-1; i >= 0; i--) {
        int bit = (temp >> i) & 1;
        printf("%d", bit);
    }
}

int main(){
    int t;
    scanf("%d", &t);
    print(t);
    printf("\n");
}

