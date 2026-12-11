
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

// Factor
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

// Inorder Traversal
void inorder(Node *n) {
    if (!n) return;

    if (n->op) printf("(");

    inorder(n->left);

    if (n->op)
        printf("%c", n->op);
    else
        printf("%g", n->data);

    inorder(n->right);

    if (n->op) printf(")");
}

// Preorder Traversal
void preorder(Node *n) {
    if (!n) return;

    if (n->op)
        printf("%c ", n->op);
    else
        printf("%g ", n->data);

    preorder(n->left);
    preorder(n->right);
}

// Postorder Traversal
void postorder(Node *n) {
    if (!n) return;

    postorder(n->left);
    postorder(n->right);

    if (n->op)
        printf("%c ", n->op);
    else
        printf("%g ", n->data);
}

// Evaluate Expression
double evaluate(Node *n, int *ok) {
    if (!n->op)
        return n->data;

    double a = evaluate(n->left, ok);
    double b = evaluate(n->right, ok);

    switch (n->op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;

        case '/':
            if (b == 0) {
                *ok = 0;
                return 0;
            }
            return a / b;
    }

    return 0;
}

// Main Function
int main() {
    Node *root = NULL;
    char str[200];
    int choice;

    while (1) {
        printf("\n\n--- EXPRESSION TREE CALCULATOR ---\n");
        printf("1. Enter Expression\n");
        printf("2. Inorder Traversal\n");
        printf("3. Preorder Traversal\n");
        printf("4. Postorder Traversal\n");
        printf("5. Evaluate Expression\n");
        printf("6. Exit\n");
        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input!\n");
            break;
        }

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
                    printf("Tree Created Successfully!\n");
                }

                break;
            }

            case 2:
                if (root) {
                    printf("Inorder: ");
                    inorder(root);
                } else {
                    printf("Enter Expression First!");
                }
                break;

            case 3:
                if (root) {
                    printf("Preorder: ");
                    preorder(root);
                } else {
                    printf("Enter Expression First!");
                }
                break;

            case 4:
                if (root) {
                    printf("Postorder: ");
                    postorder(root);
                } else {
                    printf("Enter Expression First!");
                }
                break;

            case 5:
                if (root) {
                    int ok = 1;
                    double result = evaluate(root, &ok);

                    if (ok)
                        printf("Result = %g", result);
                    else
                        printf("Error: Division by zero!");
                } else {
                    printf("Enter Expression First!");
                }
                break;

            case 6:
                freeTree(root);
                printf("Thank You!\n");
                return 0;

            default:
                printf("Invalid Choice!");
        }
    }

    freeTree(root);
    return 0;
}