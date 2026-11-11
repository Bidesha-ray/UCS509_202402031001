#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = newNode;
    return newNode;
}

struct Node* insertAtBeginning(struct Node* head, int new_data) {
    struct Node* newNode = createNode(new_data);

    if (head == NULL) {
        printf("Inserted %d (list was empty).\n", new_data);
        return newNode;
    }

    struct Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    newNode->next = head;
    temp->next = newNode;
    printf("Inserted %d at the beginning.\n", new_data);
    return newNode;
}

struct Node* insertAtEnd(struct Node* head, int new_data) {
    struct Node* newNode = createNode(new_data);

    if (head == NULL) {
        printf("Inserted %d (list was empty).\n", new_data);
        return newNode;
    }

    struct Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;
    printf("Inserted %d at the end.\n", new_data);
    return head;
}

struct Node* deleteNode(struct Node* head, int key) {
    if (head == NULL) {
        printf("List is empty, cannot delete %d.\n", key);
        return NULL;
    }

    struct Node *curr = head, *prev = NULL;

    do {
        if (curr->data == key) {
            break;
        }
        prev = curr;
        curr = curr->next;
    } while (curr != head);

    if (curr->data != key) {
        printf("Element %d not found in the list.\n", key);
        return head;
    }

    if (curr->next == head && prev == NULL) {
        free(curr);
        printf("Deleted element %d. List is now empty.\n", key);
        return NULL;
    }

    if (curr == head) {
        struct Node* last = head;
        while (last->next != head) {
            last = last->next;
        }
        head = head->next;
        last->next = head;
        free(curr);
    } 
    else {
        prev->next = curr->next;
        free(curr);
    }

    printf("Deleted element %d from the list.\n", key);
    return head;
}

void displayList(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Circular List: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(head)\n");
}

int main() {
    struct Node* head = NULL;

    head = insertAtEnd(head, 10);
    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);
    displayList(head);

    head = insertAtBeginning(head, 5);
    displayList(head);

    head = deleteNode(head, 20);
    displayList(head);

    head = deleteNode(head, 5);
    displayList(head);

    head = deleteNode(head, 12);
    displayList(head);
    
    return 0;
}