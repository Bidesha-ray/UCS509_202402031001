#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100 
int queue[MAX_SIZE];
int front = -1;
int rear = -1;
int capacity = 0;

void create(int cap) {
    if (cap > MAX_SIZE) {
        printf("Error: Max allowed static size is %d.\n", MAX_SIZE);
        capacity = MAX_SIZE;
    } else {
        capacity = cap;
    }
    front = -1;
    rear = -1;
    printf("Queue created with capacity: %d\n", capacity);
}

bool isEmpty() {
    return front == -1;
}

bool isFull() {
    return rear == capacity - 1;
}

void enqueue(int value) {
    if (isFull()) {
        printf("Queue Overflow! Cannot enqueue %d.\n", value);
        return;
    }
    if (isEmpty()) {
        front = 0;
    }
    rear++;
    queue[rear] = value;
    printf("Successfully enqueued: %d\n", value);
}

int dequeue() {
    if (isEmpty()) {
        printf("Queue Underflow! Cannot dequeue from empty queue.\n");
        return -1;
    }
    int value = queue[front];
    
    if (front >= rear) {
        front = -1;
        rear = -1;
    } else {
        front++;
    }

    printf("Dequeued: %d\n", value);
    return value;
}

int peek() {
    if (isEmpty()) {
        printf("Queue is empty!\n");
        return -1;
    }
    return queue[front];
}

int main() {
    int userCapacity, choice, value;

    printf("Enter the capacity of the queue: ");
    scanf("%d", &userCapacity);
    create(userCapacity);

    while (1) {
        printf("\n--- QUEUE MENU ---\n");
        printf("1. Enqueue (Insert)\n");
        printf("2. Dequeue (Remove)\n");
        printf("3. Peek (Front Element)\n");
        printf("4. Check if Empty\n");
        printf("5. Check if Full\n");
        printf("6. Exit\n");
        printf("Enter your choice (1-6): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number to enqueue: ");
                scanf("%d", &value);
                enqueue(value);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                value = peek();
                if (value != -1) {
                    printf("Front element: %d\n", value);
                }
                break;

            case 4:
                printf("Is Empty? %s\n", isEmpty() ? "Yes" : "No");
                break;

            case 5:
                printf("Is Full? %s\n", isFull() ? "Yes" : "No");
                break;

            case 6:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice! Enter a number between 1 and 6.\n");
        }
    }

    return 0;
}