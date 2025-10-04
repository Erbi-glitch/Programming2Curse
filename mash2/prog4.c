#include <stdio.h>

int column_equal(int rows, int cols, int array[rows][cols]){
    // int len_array = sizeof(array[0]) - sizeof(array[0][0]);
    int len_array = rows;
    int arr[2][len_array];
    short F = 0;
    for(int i=0; i<len_array;i++){
        arr[0][i]=0;
        arr[1][i]=0;
    }
    for(int i=0; i <len_array; i++){
        F=0;
        for(int j=0; j <= len_array; j++){
            if (array[0][i] == arr[0][j]){
                arr[1][j]+=1;
                F=1;
            }
        }
        if(F==0){
            arr[0][i] = array[0][i];
            arr[1][i] = 1;    
        }

    }
    int res_arr[2][len_array];
    for(int i=0; i<len_array;i++){
        res_arr[0][i] = arr[0][i];
        res_arr[1][i] = arr[1][i];
    }
    for(int i=0; i<rows;i++){
        for(int j=0; j<cols; j++){
            for(int t=0; t<len_array; t++){
                if(array[i][j] == res_arr[0][t]){
                    res_arr[1][t] -= 1;
                }
            }
        }
        // for(int i=0; i<len_array; i++){
        //     printf("%d, %d\n", res_arr[0][i], res_arr[1][i]);
        // }
        for(int a=0; a<len_array; a++){
            if(res_arr[1][a] != 0){
                
                printf("NO");
                return 1;
            }
        }
        for(int i=0; i<len_array;i++){
            res_arr[0][i] = arr[0][i];
            res_arr[1][i] = arr[1][i];
        }
    }

    printf("YES");
    return 0;
    // printf("%d\n", len_array);
    
}

int main(){
    int rows, cols;
    printf("input rows: \n");
    scanf("%d", &rows);
    printf("input cols: \n");
    scanf("%d", &cols);
    int matrix[rows][cols];
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            int re = 0;
            scanf("%d", &re);
            matrix[i][j] = re;
        }
    }
    // int matrix1[4][4] = {{12, 3, 4, 4}, 
    //                     {3,12,12,4},
    //                     {4,4,3,12}, 
    //                     {4,12,4,3}};
    column_equal(rows, cols, matrix);
}