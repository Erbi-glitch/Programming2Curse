#include <stdio.h>

void print(int temp){
    for (int i = sizeof(temp)*8-1; i >= 0; i--) {
        int bit = (temp >> i) & 1;
        printf("%d", bit);
        if (i%8==0){
            printf(" ");
        }
    }
}

int function(int temp){
    int res = 0;
    for (int i = 3; i >= 0; i--){
        int mask = 0;
        mask = (temp >> (i*8)) & 0xFF;
        // printf("mask: %d\n", mask);
        res = res | (mask << ((3-i)*8));
       
    }
    // printf("%d", res);
    return res;
}
int main (){
    int t;
    scanf("%d", &t);
    print(t);
    printf("\n");
    print(function(t));
}