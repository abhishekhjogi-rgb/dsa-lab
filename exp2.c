#include <stdio.h>
#include <ctype.h>

int prec(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;                       /* for '(' */
}

int main() {
    char infix[100], postfix[100], stack[100], c;
    int i, j = 0, top = -1;
    int need = 1;                   /* 1 = operand expected next */

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];
        if (isupper(c) || isdigit(c)) {
            if (!need) {
                printf("Invalid Expression: missing operator\n");
                return 0;
            }
            postfix[j++] = c;
            need = 0;
        } else if (c == '(') {
            if (!need) {
                printf("Invalid Expression: missing operator\n");
                return 0;
            }
            stack[++top] = c;
        } else if (c == ')') {
            while (top >= 0 && stack[top] != '(')
                postfix[j++] = stack[top--];
            if (top == -1) {
                printf("Invalid Expression: unmatched ')'\n");
                return 0;
            }
            if (need) {
                printf("Invalid Expression: missing operand\n");
                return 0;
            }
            top--;                  /* remove '(' */
        } else if (prec(c) > 0) {
            if (need) {
                printf("Invalid Expression: missing operand\n");
                return 0;
            }
            need = 1;
            /* ^ is right associative, so equal ^ is not popped */
            while (top >= 0 && (prec(stack[top]) > prec(c) ||
                   (prec(stack[top]) == prec(c) && c != '^')))
                postfix[j++] = stack[top--];
            stack[++top] = c;
        } else {
            printf("Invalid Expression: contains invalid character '%c'\n", c);
            return 0;
        }
    }

    while (top >= 0) {
        if (stack[top] == '(') {
            printf("Invalid Expression: unmatched '('\n");
            return 0;
        }
        postfix[j++] = stack[top--];
    }
    if (need) {
        printf("Invalid Expression: missing operand\n");
        return 0;
    }
    postfix[j] = '\0';
    printf("Postfix Expression: %s\n", postfix);
    return 0;
}
