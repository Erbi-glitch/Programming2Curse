#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLEN 100

typedef struct Node{
    char *value;
    struct Node *left;
    struct Node *right;
} Node;

Node* CreateNode(const char *str){
    Node *NewNode = (Node*)malloc(sizeof(Node));
    NewNode->value=(char*)malloc(strlen(str)+1);
    strcpy(NewNode->value, str);
    NewNode->left = NULL;
    NewNode->right = NULL;
    return NewNode;
}

Node* Insert(Node* root, const char* str){
    if(root == NULL){
        return CreateNode(str);
    }
    int cmp = strcmp(str, root->value);
    if(cmp<0){
        root->left=Insert(root->left, str);
    } else if(cmp>0){
        root->right = Insert(root->right, str);
    }
    return root;
}

void PrintTree(Node *root){
    if(root != NULL){
        PrintTree(root->left);
        printf("%s\n", root->value);
        PrintTree(root->right);
    }
}

void FreeTree(Node* root){
    if(root != NULL){
        FreeTree(root->left);
        FreeTree(root->right);
        free(root->value);
        free(root);
    }
}

int CountLeaves(Node* root){
    if(root == NULL){
        return 0;
    }
    if(root->left == NULL && root -> right == NULL){
        printf("Leave: %s\n", root->value);
        return 1;
    }
    return CountLeaves(root->left) + CountLeaves(root->right);
}

int LongestBranch(Node* root){
    if(root == NULL){
        return -1;
    }
    int LenLeft = LongestBranch(root->left);
    int LenRight = LongestBranch(root->right);
    return (LenLeft > LenRight ? LenLeft : LenRight)+1;
}


Node* findMin(Node *root) {
    while (root->left != NULL) root = root->left;
    return root;
}


Node* deleteNode(Node *root, const char *str, int *deleted) {
    if (root == NULL) return NULL;
    int cmp = strcmp(str, root->value);
    if (cmp < 0) {
        root->left = deleteNode(root->left, str, deleted);
    } else if (cmp > 0) {
        root->right = deleteNode(root->right, str, deleted);
    } else {
        *deleted = 1;
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root->value);
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node *temp = root->left;
            free(root->value);
            free(root);
            return temp;
        }
        Node *temp = findMin(root->right);
        free(root->value);
        root->value = (char*)malloc(strlen(temp->value) + 1);
        strcpy(root->value, temp->value);
        root->right = deleteNode(root->right, temp->value, deleted);
    }
    return root;
}

int main(){
    Node* root = NULL;
    char data[MAXLEN];
    printf("-----1-----\n");
    printf("Input strings: \n");
    while(fgets(data, MAXLEN, stdin)!=NULL){
        data[strcspn(data, "\n")]=0; //для того чтобы \n убрать
        root = Insert(root, data);
    }
    printf("\nTree: \n");
    PrintTree(root);

    printf("-----2-----\n");
    int LeavesCount = CountLeaves(root);
    printf("Count of Leaves: %d\n", LeavesCount);

    printf("Longest Branch:\n");
    int Longest = LongestBranch(root);
    printf("%d\n", Longest);

    printf("-----3-----\n");

    // Удаление узла
    printf("\nВведите строку для удаления: ");
    if (fgets(data, MAXLEN, stdin) != NULL) {
        data[strcspn(data, "\n")] = 0;//для того чтобы \n убрать
        int deleted = 0;
        root = deleteNode(root, data, &deleted);
        if (deleted) {
            printf("Узел '%s' удален.\n", data);
        } else {
            printf("Узел '%s' не найден.\n", data);
        }
        printf("Дерево после удаления:\n");
        PrintTree(root);
    }



    FreeTree(root);
    return 0;
}