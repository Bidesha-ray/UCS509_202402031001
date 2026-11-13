#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

int isEmpty(struct Node* top) {
    return (top == NULL);
}

struct Node* push(struct Node* top, int value) {
    struct Node* newNode = createNode(value);
    newNode->next = top;
    printf("Pushed %d onto stack.\n", value);
    return newNode;
}

struct Node* pop(struct Node* top, int* poppedValue) {
    if (isEmpty(top)) {
        printf("Stack Underflow! Stack is empty.\n");
        return NULL;
    }
    
    struct Node* temp = top;
    *poppedValue = temp->data;
    top = top->next;
    free(temp);
    
    return top;
}

int countElements(struct Node* top) {
    int count = 0;
    struct Node* temp = top;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

struct Node* reverseStack(struct Node* top) {
    if (isEmpty(top) || top->next == NULL) {
        return top;
    }

    struct Node* prev = NULL;
    struct Node* current = top;
    struct Node* next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

void displayStack(struct Node* top) {
    if (isEmpty(top)) {
        printf("Stack is empty.\n");
        return;
    }

    struct Node* temp = top;
    printf("Stack (Top to Bottom): ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* top = NULL;

    if (isEmpty(top)) {
        printf("Stack is initially empty.\n\n");
    }

    top = push(top, 13);
    top = push(top, 19);
    top = push(top, 88);
    top = push(top, 29);
    top = push(top, 59);

    displayStack(top);

    printf("Total elements in stack: %d\n\n", countElements(top));

    printf("Reversing the stack...\n");
    top = reverseStack(top);
    displayStack(top);

    int popped;
    top = pop(top, &popped);
    printf("Popped element: %d\n", popped);

    top = pop(top, &popped);
    printf("Popped element: %d\n", popped);
    
    displayStack(top);
    printf("Total elements after pop: %d\n", countElements(top));

    return 0;
}