
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct Node {
    double data;
    char op;
    struct Node *left, *right;
} Node;

char *s;

// Function Declarations
Node *expression(void), *term(void), *factor(void);
void freeTree(Node *n);

// Create Node
Node* create(double d, char op, Node *l, Node *r) {
    Node *n = malloc(sizeof(Node));

    if (!n) exit(1);

    n->data = d;
    n->op = op;
    n->left = l;
    n->right = r;

    return n;
}

// Free Memory
void freeTree(Node *n) {
    if (!n) return;

    freeTree(n->left);
    freeTree(n->right);
    free(n);
}

// Ignore Spaces
void space() {
    while (isspace((unsigned char)*s))
        s++;
}

// Factor: Numbers and Parentheses
Node* factor(void) {
    space();

    if (*s == '(') {
        s++;

        Node *n = expression();
        space();

        if (*s != ')') {
            freeTree(n);
            return NULL;
        }

        s++;
        return n;
    }

    if (*s == '-') {
        s++;

        Node *r = factor();
        if (!r) return NULL;

        return create(0, '-',
                      create(0, 0, NULL, NULL), r);
    }

    char *end;
    double d = strtod(s, &end);

    if (end == s) return NULL;

    s = end;
    return create(d, 0, NULL, NULL);
}

// Term: Multiplication and Division
Node* term(void) {
    Node *n = factor();

    while (n) {
        space();

        if (*s != '*' && *s != '/')
            break;

        char op = *s++;
        Node *r = factor();

        if (!r) {
            freeTree(n);
            return NULL;
        }

        n = create(0, op, n, r);
    }

    return n;
}

// Expression: Addition and Subtraction
Node* expression(void) {
    Node *n = term();

    while (n) {
        space();

        if (*s != '+' && *s != '-')
            break;

        char op = *s++;
        Node *r = term();

        if (!r) {
            freeTree(n);
            return NULL;
        }

        n = create(0, op, n, r);
    }

    return n;
}

// Main Function
int main() {
    Node *root = NULL;
    char str[200];
    int choice;

    while (1) {
        printf("\n--- EXPRESSION TREE CALCULATOR ---\n");
        printf("1. Enter Expression\n");
        printf("2. Exit\n");
        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        getchar();

        switch (choice) {
            case 1: {
                printf("Enter Expression: ");

                if (!fgets(str, sizeof(str), stdin))
                    break;

                s = str;

                Node *temp = expression();
                space();

                if (!temp || (*s != '\0' && *s != '\n')) {
                    printf("Invalid Expression!\n");
                    freeTree(temp);
                } else {
                    freeTree(root);
                    root = temp;

                    printf("Expression Tree Created Successfully!\n");
                }

                break;
            }

            case 2:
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
