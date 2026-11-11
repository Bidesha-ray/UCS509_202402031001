#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

struct Node* insertAtBeginning(struct Node* head, int value) {
    struct Node* newNode = createNode(value);
    if (head == NULL) {
        newNode->next = newNode;
        return newNode;
    }

    struct Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }
    newNode->next = head;
    temp->next = newNode;
    return newNode;
}

struct Node* insertAtEnd(struct Node* head, int value) {
    struct Node* newNode = createNode(value);
    if (head == NULL) {
        newNode->next = newNode;
        return newNode;
    }

    struct Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->next = head;
    return head;
}

struct Node* insertAtPosition(struct Node* head, int value, int position) {
    if (position <= 1 || head == NULL) {
        return insertAtBeginning(head, value);
    }

    struct Node* temp = head;
    int currentPos = 1;

    while (temp->next != head && currentPos < position - 1) {
        temp = temp->next;
        currentPos++;
    }

    if (currentPos < position - 1) {
        printf("Position %d out of bounds. Appending to end.\n", position);
    }

    struct Node* newNode = createNode(value);
    newNode->next = temp->next;
    temp->next = newNode;

    return head;
}

void display(struct Node* head) {
    if (head == NULL) {
        printf("CLL is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("CLL: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(loops back to head: %d)\n", head->data);
}

void freeList(struct Node* head) {
    if (head == NULL) return;
    struct Node* temp = head;
    struct Node* nextNode;
    do {
        nextNode = temp->next;
        free(temp);
        temp = nextNode;
    } while (temp != head);
}

int main() {
    struct Node* head = NULL;
    int choice, value, position;

    while (1) {
        printf("\n=== Circular Linked List Operations ===\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Any Position\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert at beginning: ");
                scanf("%d", &value);
                head = insertAtBeginning(head, value);
                printf("Inserted %d at the beginning.\n", value);
                break;

            case 2:
                printf("Enter value to insert at end: ");
                scanf("%d", &value);
                head = insertAtEnd(head, value);
                printf("Inserted %d at the end.\n", value);
                break;

            case 3:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                printf("Enter position (1-based index): ");
                scanf("%d", &position);
                head = insertAtPosition(head, value, position);
                break;

            case 4:
                display(head);
                break;

            case 5:
                freeList(head);
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}