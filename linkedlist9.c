#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Queue {
    struct Node *front, *rear;
};

struct Queue* createQueue() {
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = q->rear = NULL;
    return q;
}

int isEmpty(struct Queue* q) {
    return (q->front == NULL);
}

void enqueue(struct Queue* q, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        printf("Enqueued %d\n", value);
        return;
    }

    q->rear->next = newNode;
    q->rear = newNode;
    printf("Enqueued %d\n", value);
}

int dequeue(struct Queue* q) {
    if (isEmpty(q)) {
        printf("Queue Underflow! Queue is empty.\n");
        return -1;
    }

    struct Node* temp = q->front;
    int poppedData = temp->data;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    return poppedData;
}

int countElements(struct Queue* q) {
    int count = 0;
    struct Node* temp = q->front;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

void reverseQueue(struct Queue* q) {
    if (isEmpty(q) || q->front == q->rear) {
        return;
    }

    struct Node* prev = NULL;
    struct Node* current = q->front;
    struct Node* next = NULL;

    q->rear = q->front;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    q->front = prev;
}

void displayQueue(struct Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }

    struct Node* temp = q->front;
    printf("Queue (Front to Rear): ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Queue* q = createQueue();

    if (isEmpty(q)) {
        printf("Queue is initially empty.\n\n");
    }


    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    enqueue(q, 40);
    
    displayQueue(q);

    printf("Total elements in queue: %d\n\n", countElements(q));

    printf("Reversing the queue...\n");
    reverseQueue(q);
    displayQueue(q);

    printf("Dequeued: %d\n", dequeue(q));
    displayQueue(q);
    printf("Total elements after dequeue: %d\n", countElements(q));

    return 0;
}