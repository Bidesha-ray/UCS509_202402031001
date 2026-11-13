#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* insert(struct Node* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    }

    return root;
}

struct Node* search(struct Node* root, int key) {
    if (root == NULL || root->data == key) {
        return root;
    }

    if (key < root->data) {
        return search(root->left, key);
    }

    return search(root->right, key);
}

struct Node* findMin(struct Node* root) {
    struct Node* current = root;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

struct Node* findMax(struct Node* root) {
    struct Node* current = root;
    while (current != NULL && current->right != NULL) {
        current = current->right;
    }
    return current;
}

struct Node* deleteNode(struct Node* root, int key) {
    if (root == NULL) return root;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    else {

        if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        }

        struct Node* temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

void inorderTraversal(struct Node* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("%d ", root->data);
        inorderTraversal(root->right);
    }
}

int main() {
    struct Node* root = NULL;

    printf("--- Inserting Elements ---\n");
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 70);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder Traversal (Sorted BST): ");
    inorderTraversal(root);
    printf("\n\n");

    int searchKey = 40;
    struct Node* found = search(root, searchKey);
    if (found != NULL) {
        printf("Element %d found in the BST!\n\n", searchKey);
    } else {
        printf("Element %d not found in the BST.\n\n", searchKey);
    }

    struct Node* minNode = findMin(root);
    struct Node* maxNode = findMax(root);
    if (minNode != NULL) printf("Smallest element: %d\n", minNode->data);
    if (maxNode != NULL) printf("Largest element: %d\n\n", maxNode->data);

    printf("--- Deleting Element 20 (Node with no children) ---\n");
    root = deleteNode(root, 20);
    printf("Inorder Traversal after deleting 20: ");
    inorderTraversal(root);
    printf("\n\n");

    printf("--- Deleting Element 50 (Node with two children) ---\n");
    root = deleteNode(root, 50);
    printf("Inorder Traversal after deleting 50: ");
    inorderTraversal(root);
    printf("\n");

    return 0;
}