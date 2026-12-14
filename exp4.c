#include <stdio.h>
#define MAX 5

int id[MAX], item[MAX];
int front = 0, count = 0;

void placeOrder(int orderId, int itemCode) {
    int rear;
    if (count == MAX) {
        printf("Queue is full. Cannot place order.\n");
        return;
    }
    rear = (front + count) % MAX;
    id[rear] = orderId;
    item[rear] = itemCode;
    count++;
    printf("Order placed: orderId=%d, itemCode=%d\n", orderId, itemCode);
}

void serveNext() {
    if (count == 0) {
        printf("Queue is empty. No orders to serve.\n");
        return;
    }
    printf("Served order: orderId=%d, itemCode=%d\n", id[front], item[front]);
    front = (front + 1) % MAX;
    count--;
}

int queueLength() {
    return count;
}

void peekNext() {
    if (count == 0)
        printf("Queue is empty.\n");
    else
        printf("Next order: orderId=%d, itemCode=%d\n", id[front], item[front]);
}

int main() {
    int ch, o, c;
    printf("1.Place 2.Serve 3.Length 4.Peek 5.Exit\n");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1 || ch == 5)
            break;
        switch (ch) {
        case 1:
            printf("Enter orderId and itemCode: ");
            scanf("%d %d", &o, &c);
            placeOrder(o, c);
            break;
        case 2: serveNext(); break;
        case 3: printf("Pending orders: %d\n", queueLength()); break;
        case 4: peekNext(); break;
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
