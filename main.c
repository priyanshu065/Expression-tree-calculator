
#include <stdio.h>
#include <stdlib.h>

// Node Structure
typedef struct Node {
    double data;
    char op;
    struct Node *left, *right;
} Node;

// Create Node
Node* create(double d, char op, Node *l, Node *r) {
    Node *n = malloc(sizeof(Node));

    if (!n) {
        printf("Memory allocation failed!");
        exit(1);
    }

    n->data = d;
    n->op = op;
    n->left = l;
    n->right = r;

    return n;
}

// Free Tree Memory
void freeTree(Node *n) {
    if (!n) return;

    freeTree(n->left);
    freeTree(n->right);
    free(n);
}

// Main Function
int main() {
    Node *root = NULL;
    int choice;
    double num;

    while (1) {
        printf("\n--- EXPRESSION TREE CALCULATOR ---\n");
        printf("1. Create Number Node\n");
        printf("2. Display Root\n");
        printf("3. Exit\n");
        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter Number: ");

                if (scanf("%lf", &num) != 1) {
                    printf("Invalid Number!\n");
                    break;
                }

                freeTree(root);
                root = create(num, 0, NULL, NULL);

                printf("Node Created Successfully!\n");
                break;

            case 2:
                if (root)
                    printf("Root Value: %g\n", root->data);
                else
                    printf("Create Node First!\n");
                break;

            case 3:
                freeTree(root);
                printf("Thank You!\n");
                return 0;

            default:
                printf("Invalid Choice!\n");
        }
    }

    freeTree(root);
    return 0;
}
