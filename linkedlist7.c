#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = newNode;
    newNode->prev = newNode;
    return newNode;
}

struct Node* insertAtEnd(struct Node* head, int new_data) {
    struct Node* newNode = createNode(new_data);

    if (head == NULL) {
        printf("Inserted %d (list was empty).\n", new_data);
        return newNode;
    }

    struct Node* tail = head->prev;

    newNode->next = head;
    head->prev = newNode;
    newNode->prev = tail;
    tail->next = newNode;

    printf("Inserted %d at the end.\n", new_data);
    return head;
}

struct Node* insertAtBeginning(struct Node* head, int new_data) {
    struct Node* newNode = createNode(new_data);

    if (head == NULL) {
        printf("Inserted %d (list was empty).\n", new_data);
        return newNode;
    }

    struct Node* tail = head->prev;

    newNode->next = head;
    newNode->prev = tail;
    tail->next = newNode;
    head->prev = newNode;

    printf("Inserted %d at the beginning.\n", new_data);
    return newNode;
}

struct Node* deleteNode(struct Node* head, int key) {
    if (head == NULL) {
        printf("The list is empty, cannot delete %d.\n", key);
        return NULL;
    }

    struct Node* curr = head;

    do {
        if (curr->data == key) {
            break;
        }
        curr = curr->next;
    } while (curr != head);

    if (curr->data != key) {
        printf("Element %d not found in the list.\n", key);
        return head;
    }

    if (curr->next == head && curr->prev == head) {
        free(curr);
        printf("Deleted element %d. List is now empty.\n", key);
        return NULL;
    }

    struct Node* prevNode = curr->prev;
    struct Node* nextNode = curr->next;

    prevNode->next = nextNode;
    nextNode->prev = prevNode;

    if (curr == head) {
        head = nextNode;
    }

    free(curr);
    printf("Deleted element %d from the list.\n", key);
    return head;
}

void displayForward(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Forward: ");
    do {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(head)\n");
}

int main() {
    struct Node* head = NULL;

    head = insertAtEnd(head, 8);
    head = insertAtEnd(head, 9);
    head = insertAtEnd(head, 10);
    displayForward(head);

    head = insertAtBeginning(head, 7);
    displayForward(head);

    head = deleteNode(head, 9);
    displayForward(head);

    head = deleteNode(head, 7);
    displayForward(head);

    head = deleteNode(head, 12);
    displayForward(head);

    return 0;
}