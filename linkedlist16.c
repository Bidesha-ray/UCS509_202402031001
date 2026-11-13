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
    if (root == NULL) return createNode(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

struct Node* findMax(struct Node* root) {
    struct Node* current = root;
    while (current != NULL && current->right != NULL) {
        current = current->right;
    }
    return current;
}

struct Node* search(struct Node* root, int key) {
    if (root == NULL || root->data == key) return root;
    if (key < root->data) return search(root->left, key);
    return search(root->right, key);
}

struct Node* findPredecessor(struct Node* root, int key) {
    struct Node* target = search(root, key);
    if (target == NULL) {
        printf("Node %d not found in the BST.\n", key);
        return NULL;
    }

    struct Node* predecessor = NULL;

    if (target->left != NULL) {
        return findMax(target->left);
    }

    struct Node* current = root;
    while (current != NULL) {
        if (key > current->data) {
            predecessor = current; 
            current = current->right;
        } else if (key < current->data) {
            current = current->left;
        } else {
            break;
        }
    }

    return predecessor;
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

    // Tree Structure:
    //        50
    //       /  \
    //      30   70
    //     / \   / \
    //    20  40 60 80
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder Traversal (Sorted): ");
    inorderTraversal(root);
    printf("\n\n");

    int key = 50;
    struct Node* pred = findPredecessor(root, key);
    if (pred != NULL) {
        printf("Inorder Predecessor of %d is: %d\n", key, pred->data);
    } else {
        printf("Inorder Predecessor of %d does not exist (it is the smallest element).\n", key);
    }

    key = 40;
    pred = findPredecessor(root, key);
    if (pred != NULL) {
        printf("Inorder Predecessor of %d is: %d\n", key, pred->data);
    } else {
        printf("Inorder Predecessor of %d does not exist.\n", key);
    }

    return 0;
}