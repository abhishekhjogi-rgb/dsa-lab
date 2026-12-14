#include <stdio.h>
#define MAX 10
#define BAR 20

int stack[MAX], top = -1;

void loadPlate(int weight) {
    if (top == MAX - 1) {
        printf("Bar full. Cannot load more plates.\n");
        return;
    }
    stack[++top] = weight;
    printf("Loaded plate: %d kg\n", weight);
}

void removePlate() {
    if (top == -1)
        printf("No plates on the bar.\n");
    else
        printf("Removed plate: %d kg\n", stack[top--]);
}

void topPlate() {
    if (top == -1)
        printf("Bar has no plates.\n");
    else
        printf("Outermost plate: %d kg\n", stack[top]);
}

int displayBarAndTotalWeight() {
    int i, total = BAR;
    if (top == -1) {
        printf("Bar has no plates.\n");
        return total;
    }
    printf("Bar (outermost first): [");
    for (i = top; i >= 0; i--) {
        printf(i > 0 ? "%d, " : "%d", stack[i]);
        total += stack[i];
    }
    printf("]\n");
    return total;
}

int main() {
    int ch, w;
    printf("1.Load 2.Remove 3.Top 4.Display 5.Exit\n");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1 || ch == 5)
            break;
        switch (ch) {
        case 1:
            printf("Enter weight: ");
            scanf("%d", &w);
            loadPlate(w);
            break;
        case 2: removePlate(); break;
        case 3: topPlate(); break;
        case 4:
            w = displayBarAndTotalWeight();
            printf("Total weight: %d kg\n", w);
            break;
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
