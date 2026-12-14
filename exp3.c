#include <stdio.h>
#include <ctype.h>

void evaluatePostfix(char exp[]) {
    int stack[100], top = -1;
    int i, k, a, b, result;
    char c;

    for (i = 0; exp[i] != '\0'; i++) {
        c = exp[i];
        if (isdigit(c)) {
            stack[++top] = c - '0';
            printf("Push %c -> Stack updated\n", c);
            continue;
        }
        if (c != '+' && c != '-' && c != '*' && c != '/' && c != '^') {
            printf("Error: Invalid character '%c'\n", c);
            return;
        }
        if (top < 1) {
            printf("Error: Invalid expression - insufficient operands\n");
            return;
        }
        b = stack[top--];
        a = stack[top--];
        switch (c) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/':
            if (b == 0) {
                printf("Error: Division by zero\n");
                return;
            }
            result = a / b;
            break;
        default:                    /* ^ */
            result = 1;
            for (k = 0; k < b; k++)
                result *= a;
        }
        stack[++top] = result;
        printf("'%c' -> pop %d,%d -> %d -> Stack updated\n", c, b, a, result);
    }

    if (top == 0)
        printf("Final Result: %d\n", stack[top]);
    else
        printf("Error: Invalid expression - too many operands\n");
}

int main() {
    char exp[100];
    printf("Enter postfix expression: ");
    scanf("%99s", exp);
    evaluatePostfix(exp);
    return 0;
}
