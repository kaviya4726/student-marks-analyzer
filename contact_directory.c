#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[15];
    struct Contact *left, *right;
};

// Create new node
struct Contact* createNode(char name[], char phone[]) {
    struct Contact* newNode = (struct Contact*)malloc(sizeof(struct Contact));
    strcpy(newNode->name, name);
    strcpy(newNode->phone, phone);
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert
struct Contact* insert(struct Contact* root, char name[], char phone[]) {
    if (root == NULL)
        return createNode(name, phone);

    if (strcmp(name, root->name) < 0)
        root->left = insert(root->left, name, phone);
    else if (strcmp(name, root->name) > 0)
        root->right = insert(root->right, name, phone);

    return root;
}

// Search
struct Contact* search(struct Contact* root, char name[]) {
    if (root == NULL || strcmp(root->name, name) == 0)
        return root;

    if (strcmp(name, root->name) < 0)
        return search(root->left, name);

    return search(root->right, name);
}

// Find min node
struct Contact* minValueNode(struct Contact* node) {
    struct Contact* current = node;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

// Delete
struct Contact* deleteNode(struct Contact* root, char name[]) {
    if (root == NULL) return root;

    if (strcmp(name, root->name) < 0)
        root->left = deleteNode(root->left, name);

    else if (strcmp(name, root->name) > 0)
        root->right = deleteNode(root->right, name);

    else {
        if (root->left == NULL) {
            struct Contact* temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            struct Contact* temp = root->left;
            free(root);
            return temp;
        }

        struct Contact* temp = minValueNode(root->right);
        strcpy(root->name, temp->name);
        strcpy(root->phone, temp->phone);
        root->right = deleteNode(root->right, temp->name);
    }

    return root;
}

// Inorder display
void inorder(struct Contact* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("Name: %s | Phone: %s\n", root->name, root->phone);
        inorder(root->right);
    }
}

int main() {
    struct Contact* root = NULL;
    int choice;
    char name[50], phone[15];

    while (1) {
        printf("\n--- Contact Directory (BST) ---\n");
        printf("1. Insert Contact\n2. Search Contact\n3. Delete Contact\n4. Display All\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter name: ");
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = 0;

            printf("Enter phone: ");
            fgets(phone, 15, stdin);
            phone[strcspn(phone, "\n")] = 0;

            root = insert(root, name, phone);
        }
        else if (choice == 2) {
            printf("Enter name to search: ");
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = 0;

            struct Contact* res = search(root, name);
            if (res)
                printf("Found: %s | %s\n", res->name, res->phone);
            else
                printf("Contact not found\n");
        }
        else if (choice == 3) {
            printf("Enter name to delete: ");
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = 0;

            root = deleteNode(root, name);
            printf("Deleted (if existed)\n");
        }
        else if (choice == 4) {
            printf("\nContacts (Alphabetical Order):\n");
            inorder(root);
        }
        else {
            break;
        }
    }

    return 0;
}