#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void findMinMaxDoubly(struct Node* head) {
    if (head == NULL) {
        printf("The doubly linked list is empty.\n");
        return;
    }

    int min = head->data;
    int max = head->data;
    struct Node* temp = head->next;

    while (temp != NULL) {
        if (temp->data > max) {
            max = temp->data;
        }
        if (temp->data < min) {
            min = temp->data;
        }
        temp = temp->next;
    }

    printf("Minimum element: %d\n", min);
    printf("Maximum element: %d\n", max);
}

void displayList(struct Node* head) {
    struct Node* temp = head;
    printf("Doubly Linked List: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = createNode(15);
    struct Node* second = createNode(12);
    struct Node* third = createNode(72);
    struct Node* fourth = createNode(22);
    struct Node* fifth = createNode(52);

    head->next = second;
    second->prev = head;

    second->next = third;
    third->prev = second;

    third->next = fourth;
    fourth->prev = third;

    fourth->next = fifth;
    fifth->prev = fourth;

    displayList(head);
    findMinMaxDoubly(head);

    return 0;
}