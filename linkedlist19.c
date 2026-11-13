#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
};

struct CircularDeque {
    struct Node* front;
    struct Node* rear;
};

struct CircularDeque* createDeque() {
    struct CircularDeque* dq = (struct CircularDeque*)malloc(sizeof(struct CircularDeque));
    dq->front = dq->rear = NULL;
    return dq;
}

bool isEmpty(struct CircularDeque* dq) {
    return (dq->front == NULL);
}

void insertFront(struct CircularDeque* dq, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;

    if (isEmpty(dq)) {
        dq->front = dq->rear = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
    } else {
        newNode->next = dq->front;
        newNode->prev = dq->rear;
        dq->front->prev = newNode;
        dq->rear->next = newNode;
        dq->front = newNode;
    }
    printf("Inserted %d at front.\n", value);
}

void insertRear(struct CircularDeque* dq, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;

    if (isEmpty(dq)) {
        dq->front = dq->rear = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
    } else {
        newNode->next = dq->front;
        newNode->prev = dq->rear;
        dq->front->prev = newNode;
        dq->rear->next = newNode;
        dq->rear = newNode;
    }
    printf("Inserted %d at rear.\n", value);
}

int deleteFront(struct CircularDeque* dq) {
    if (isEmpty(dq)) {
        printf("Deque Underflow! Cannot delete from front.\n");
        return -1;
    }

    struct Node* temp = dq->front;
    int val = temp->data;

    if (dq->front == dq->rear) {
        free(temp);
        dq->front = dq->rear = NULL;
    } else {
        dq->front = dq->front->next;
        dq->front->prev = dq->rear;
        dq->rear->next = dq->front;
        free(temp);
    }
    return val;
}

int deleteRear(struct CircularDeque* dq) {
    if (isEmpty(dq)) {
        printf("Deque Underflow! Cannot delete from rear.\n");
        return -1;
    }

    struct Node* temp = dq->rear;
    int val = temp->data;

    if (dq->front == dq->rear) {
        free(temp);
        dq->front = dq->rear = NULL;
    } else {
        dq->rear = dq->rear->prev;
        dq->rear->next = dq->front;
        dq->front->prev = dq->rear;
        free(temp);
    }
    return val;
}

void displayDeque(struct CircularDeque* dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty.\n");
        return;
    }

    struct Node* temp = dq->front;
    printf("Circular Deque (Front to Rear): ");
    do {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    } while (temp != dq->front);
    printf("(loops back to front)\n");
}

int main() {
    struct CircularDeque* dq = createDeque();

    insertRear(dq, 10);
    insertRear(dq, 20);
    insertFront(dq, 5);
    insertFront(dq, 15);
    displayDeque(dq);

    printf("Deleted from front: %d\n", deleteFront(dq));
    printf("Deleted from rear: %d\n", deleteRear(dq));
    
    displayDeque(dq);

    return 0;
}