#include <stdio.h>

int main(){
        int a, b, n;
        scanf("%d%d%d",&a,&b,&n);
        printf("%*c",n+1,' ');
        printf("%*d",n,a);
        for (int i = a+1; i < b; i++){
                printf("%*d",n+1,i);
        }
        printf("\n");
        for (int i = a; i < b; i++){
                printf("%*d",n,i);
                for (int j = a; j < b; j ++){
                        printf("%*lld",n+1,(long long)(i)*(long long)(j));
                }
                printf("\n");
        }
        return 0;
}
