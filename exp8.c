#include <stdio.h>
#include <string.h>
#define MAX 100

struct patient {
    char name[30];
    int severity;
};
struct patient heap[MAX];
int n = 0;

void admitPatient(char name[], int severityScore) {
    struct patient p;
    int i;
    if (n == MAX) {
        printf("Waiting room full\n");
        return;
    }
    strcpy(p.name, name);
    p.severity = severityScore;

    /* heapify-up */
    i = n++;
    while (i > 0 && heap[(i - 1) / 2].severity < p.severity) {
        heap[i] = heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap[i] = p;
    printf("Admitted %s with severity %d\n", name, severityScore);
}

void treatNextPatient() {
    struct patient last;
    int i = 0, child;
    if (n == 0) {
        printf("No patients waiting\n");
        return;
    }
    printf("%s (severity %d) treated\n", heap[0].name, heap[0].severity);
    last = heap[--n];

    /* heapify-down */
    while (2 * i + 1 < n) {
        child = 2 * i + 1;
        if (child + 1 < n && heap[child + 1].severity > heap[child].severity)
            child++;
        if (last.severity >= heap[child].severity)
            break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
}

int main() {
    int ch, s;
    char name[30];
    printf("1.Admit 2.Treat 3.Exit\n");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1 || ch == 3)
            break;
        switch (ch) {
        case 1:
            printf("Enter name: ");
            scanf(" %29[^\n]", name);
            printf("Enter severity (1-10): ");
            scanf("%d", &s);
            if (s < 1 || s > 10)
                printf("Severity must be 1 to 10\n");
            else
                admitPatient(name, s);
            break;
        case 2: treatNextPatient(); break;
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
