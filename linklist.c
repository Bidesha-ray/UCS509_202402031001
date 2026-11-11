#include <stdio.h>
#include <stdbool.h>
#define MAX_SIZE 100
int stack[MAX_SIZE];

int top = -1;
int capacity = 0;
void create(int cap) {
    if (cap > MAX_SIZE) {
        printf("Error: Max allowed static size is %d.\n", MAX_SIZE);
        capacity = MAX_SIZE;
    } else {
        capacity = cap;
    }
    top = -1; 
    printf("Stack created with capacity: %d\n", capacity);
}

bool isEmpty() {
    return top == -1;
}

bool isFull() {
    return top == capacity - 1;
}

void push(int value) {
    if (isFull()) {
        printf("Stack Overflow! Cannot push %d.\n", value);
        return;
    }
    top++;
    stack[top] = value;
    printf("Successfully pushed: %d\n", value);
}

int pop() {
    if (isEmpty()) {
        printf("Stack Underflow! Cannot pop from empty stack.\n");
        return -1;
    }
    int poppedValue = stack[top];
    top--;
    printf("Popped: %d\n", poppedValue);
    return poppedValue;
}

int main() {
    int userCapacity, choice, value;

    printf("Enter the capacity of the stack: ");
    scanf("%d", &userCapacity);
    create(userCapacity);

    while (1) {
        printf("\n--- STACK MENU ---\n");
        printf("1. Push (Enter a number)\n");
        printf("2. Pop\n");
        printf("3. Check if Empty\n");
        printf("4. Check if Full\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number to push: ");
                scanf("%d", &value);
                push(value);
                break;

            case 2:
                pop();
                break;

            case 3:
                printf("Is Empty? %s\n", isEmpty() ? "Yes" : "No");
                break;

            case 4:
                printf("Is Full? %s\n", isFull() ? "Yes" : "No");
                break;

            case 5:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n");
        }
    }

    return 0;
}