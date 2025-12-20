#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} List;

List* createList() {
    List *list = (List*)malloc(sizeof(List));
    if (!list) return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void printListForward(List *list) {
    if (!list || list->size == 0) {
        printf("List is empty\n");
        return;
    }
    
    Node *current = list->head;
    printf("Forward: ");
    while (current) {
        printf("\"%s\" ", current->data);
        current = current->next;
    }
    printf("\n");
}

void printListBackward(List *list) {
    if (!list || list->size == 0) {
        printf("List is empty\n");
        return;
    }
    
    Node *current = list->tail;
    printf("Backward: ");
    while (current) {
        printf("\"%s\" ", current->data);
        current = current->prev;
    }
    printf("\n");
}

void deleteList(List *list) {
    if (!list) return;
    
    Node *current = list->head;
    while (current) {
        Node *next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    free(list);
}

int deleteAt(List *list, int position) {

    Node *toDelete;
    
    if (position == 1) { 
        toDelete = list->head;
        list->head = toDelete->next;
        if (list->head) {
            list->head->prev = NULL;
        } else {
            list->tail = NULL; 
        }
    } else if (position == list->size) { 
        toDelete = list->tail;
        list->tail = toDelete->prev;
        list->tail->next = NULL;
    } else {
        Node *current = list->head;
        for (int i = 1; i < position; i++) {
            current = current->next;
        }
        toDelete = current;
        toDelete->prev->next = toDelete->next;
        toDelete->next->prev = toDelete->prev;
    }
    
    free(toDelete->data);
    free(toDelete);
    list->size--;
    return 1;
}

int insertAfter(List *list, int position, const char *data) {
    if (!list || position < 0 || position > list->size) {
        return 0;
    }
    
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) return 0;
    
    newNode->data = strdup(data);
    if (!newNode->data) {
        free(newNode);
        return 0;
    }
    
    if (list->size == 0) {
        newNode->prev = NULL;
        newNode->next = NULL;
        list->head = newNode;
        list->tail = newNode;
    } else if (position == 0) { 
        newNode->prev = NULL;
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    } else if (position == list->size) {
        newNode->prev = list->tail;
        newNode->next = NULL;
        list->tail->next = newNode;
        list->tail = newNode;
    } else { 
        Node *current = list->head;
        for (int i = 1; i < position; i++) {
            current = current->next;
        }
        newNode->prev = current;
        newNode->next = current->next;
        current->next->prev = newNode;
        current->next = newNode;
    }
    
    list->size++;
    return 1;
}

List* createListFromInput() {
    List *list = createList();
    if (!list) return NULL;
    
    printf("Enter words\n");
    char buffer[256];
    
    while (fgets(buffer, sizeof(buffer), stdin)) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') {
            buffer[len-1] = '\0';
        }
        
        if (strlen(buffer) == 0) {
            break;
        }
        
        if (!insertAfter(list, list->size, buffer)) {
            printf("Error inserting element\n");
            deleteList(list);
            return NULL;
        }
    }
    
    return list;
}

int main() {
    printf("=== Testing Doubly Linked List ===\n");
    

    List *list = createListFromInput();
    if (!list) {
        printf("Failed to create list\n");
        return 1;
    }
    
    printf("\nCreated list:\n");
    printListForward(list);
    printListBackward(list);
    
    int choice;
    do {
        printf("\nMenu:\n");
        printf("1. Delete element by position\n");
        printf("2. Insert element after position\n");
        printf("3. Print list\n");
        printf("0. Exit\n");
        printf("Your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }
        
        switch (choice) {
            case 1: {
                int pos;
                printf("Enter position to delete (1-%d): ", list->size);
                if (scanf("%d", &pos) == 1) {
                    if (deleteAt(list, pos)) {
                        printf("Element at position %d deleted\n", pos);
                        printListForward(list);
                    } else {
                        printf("Invalid position\n");
                    }
                }
                break;
            }
            case 2: {
                int pos;
                char data[256];
                printf("Enter position to insert after (0-%d): ", list->size);
                if (scanf("%d", &pos) == 1) {
                    printf("Enter string to insert: ");
                    scanf("%255s", data);
                    if (insertAfter(list, pos, data)) {
                        printf("Element inserted after position %d\n", pos);
                        printListForward(list);
                    } else {
                        printf("Invalid position\n");
                    }
                }
                break;
            }
            case 3:
                printListForward(list);
                printListBackward(list);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 0);
    

    deleteList(list);
    
    printf("Memory freed successfully\n");
    return 0;
}