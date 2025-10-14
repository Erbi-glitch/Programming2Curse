#include <stdio.h>
#include <stdlib.h>

struct Node {
    int value;
    int count;
    struct Node * next; 
};

struct Node* CreateNode(int value){
    struct Node* newN = malloc(sizeof(struct Node));
    newN -> value = value;
    newN -> next = NULL;
    newN -> count = 1;
    return newN;
}

void PrintNode(struct Node* temp){
    struct Node* current = temp;
    while(current!=NULL){
        printf("value: %d count: %d\n",current->value, current->count);
        current = current -> next;
    }

}

void FreeNode(struct Node* temp){
    struct Node* current = temp;
    while(current!=NULL){
        struct Node* next = current -> next;
        free(current);
        current = next;
    }

}

struct Node* AddNum(struct Node* T, int value){
    struct Node* current = T;
    struct Node* prev = NULL;

    while (current != NULL){
        if (current -> value == value){
            current -> count++;
            return T;

        }
        prev = current;
        current = current -> next;
    }
    struct Node* newN = CreateNode(value);
    if(prev == NULL){
        newN -> next = T;
        return newN;

    }
    else{
        prev -> next = newN;
        return T;
    }


}

int MaxCount(struct Node* T){
    int maxcount = 0;
    struct Node* temp = T;
    while(temp != NULL){
        if(temp->count > maxcount){
            maxcount=temp->count;
        }
        temp = temp -> next;
   }
    return maxcount;    
}

void PrintMostFrequency(struct Node* T, int maxcount){
    struct Node* temp = T;
    while(temp!=NULL){
        if (temp->count == maxcount){
            printf("%d ", temp->value);
        }
        temp = temp->next;
    }
    printf("\n");
}

struct Node* ReverseNode(struct Node* T){
    struct Node* prev = NULL;
    struct Node* current = T;
    struct Node* next = NULL;

    while(current!=NULL){
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

struct Node* RemoveEven(struct Node* T){
    struct Node* current = T;
    struct Node* prev = NULL;
    struct Node* newN = T;

    while(current!=NULL){
        if(current->value%2 == 0){
            if (prev == NULL){
                newN = current->next;
                free(current);
                current = newN;
            }
            else{
                prev->next = current-> next;
                free(current);
                current = prev->next;
            }
        }
        else{
            prev = current;
            current = current->next;
        }
    }
    return newN;
}

int main(){
    struct Node* temp = NULL;  
    int x;
    while(scanf("%d",&x)>0){
        temp = AddNum(temp, x);
    }
    PrintNode(temp);

    int maxcount = MaxCount(temp);
    printf("numbers with max frequency: ");
    PrintMostFrequency(temp, maxcount);

    // temp = ReverseNode(temp);
    // printf("Reverse Node: \n");
    // PrintNode(temp);

    temp = RemoveEven(temp);
    printf("List after delete even elements: \n");
    PrintNode(temp);

    FreeNode(temp);    
    return 0;
}