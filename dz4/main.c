#include <stdio.h>
#include <stdlib.h>

#define HASH_SIZE 1009

typedef struct Node {
    int i, j, value;
    struct Node* next;
} Node;

typedef struct {
    int rows, cols;
    Node** hashTable
} SparseArray;

SparseArray* createArray(int rows, int cols) {
    SparseArray* arr = (SparseArray*)malloc(sizeof(SparseArray));
    arr->rows = rows;
    arr->cols = cols;
    arr->hashTable = (Node**)calloc(HASH_SIZE, sizeof(Node*));
    return arr;
}


void deleteArray(SparseArray* arr) {
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* current = arr->hashTable[i];
        while (current) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(arr->hashTable);
    free(arr);
}

int hash(int i, int j) {
    return (i * 31 + j) % HASH_SIZE;
}

int getElement(SparseArray* arr, int i, int j) {
    if (i < 0 || i >= arr->rows || j < 0 || j >= arr->cols) return 0;
    int idx = hash(i, j);
    Node* current = arr->hashTable[idx];
    while (current) {
        if (current->i == i && current->j == j) return current->value;
        current = current->next;
    }
    return 0;
}

void setElement(SparseArray* arr, int i, int j, int value) {
    if (i < 0 || i >= arr->rows || j < 0 || j >= arr->cols) return;
    int idx = hash(i, j);
    Node** current = &arr->hashTable[idx];
    while (*current) {
        if ((*current)->i == i && (*current)->j == j) {
            if (value != 0) {
                (*current)->value = value;
            } else {
                Node* temp = *current;
                *current = (*current)->next;
                free(temp);
            }
            return;
        }
        current = &(*current)->next;
    }
    if (value != 0) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->i = i;
        newNode->j = j;
        newNode->value = value;
        newNode->next = NULL;
        *current = newNode;
    }
}

SparseArray* sumArrays(SparseArray* a, SparseArray* b) {
    if (a->rows != b->rows || a->cols != b->cols) return NULL;
    SparseArray* result = createArray(a->rows, a->cols);
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* current = a->hashTable[i];
        while (current) {
            int sum = current->value + getElement(b, current->i, current->j);
            if (sum != 0) setElement(result, current->i, current->j, sum);
            current = current->next;
        }
    }
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* current = b->hashTable[i];
        while (current) {
            if (getElement(a, current->i, current->j) == 0 && current->value != 0) {
                setElement(result, current->i, current->j, current->value);
            }
            current = current->next;
        }
    }
    return result;
}

void printArray(SparseArray* arr) {
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* current = arr->hashTable[i];
        while (current) {
            printf("(%d, %d) = %d\n", current->i, current->j, current->value);
            current = current->next;
        }
    }
}

int main() {
    SparseArray* arr1 = createArray(1000, 1000);
    SparseArray* arr2 = createArray(1000, 1000);

    setElement(arr1, 1, 2, 5);
    setElement(arr1, 3, 4, 7);
    setElement(arr2, 1, 2, 3);
    setElement(arr2, 5, 6, 9);

    printf("Array 1:\n");
    printArray(arr1);
    printf("\nArray 2:\n");
    printArray(arr2);

    SparseArray* sum = sumArrays(arr1, arr2);
    printf("\nSum:\n");
    printArray(sum);

    deleteArray(arr1);
    deleteArray(arr2);
    deleteArray(sum);
    return 0;
}