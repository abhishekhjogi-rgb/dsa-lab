#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct coach {
    int no;
    char type[20];
    struct coach *next;
};
struct coach *head = NULL;

void attachCoach(int coachNo, char type[]) {
    struct coach *n = malloc(sizeof(struct coach)), *t;
    n->no = coachNo;
    strcpy(n->type, type);
    n->next = NULL;
    if (head == NULL) {
        head = n;
    } else {
        for (t = head; t->next != NULL; t = t->next)
            ;
        t->next = n;
    }
    printf("Coach attached\n");
}

void detachCoach(int coachNo) {
    struct coach *t = head, *prev = NULL;
    while (t != NULL && t->no != coachNo) {
        prev = t;
        t = t->next;
    }
    if (t == NULL) {
        printf("Coach not found\n");
        return;
    }
    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;
    free(t);
    printf("Coach detached\n");
}

void insertCoachAfter(int afterCoachNo, int newCoachNo, char type[]) {
    struct coach *t = head, *n;
    while (t != NULL && t->no != afterCoachNo)
        t = t->next;
    if (t == NULL) {
        printf("Reference coach not found\n");
        return;
    }
    n = malloc(sizeof(struct coach));
    n->no = newCoachNo;
    strcpy(n->type, type);
    n->next = t->next;
    t->next = n;
    printf("Coach inserted\n");
}

void displayTrain() {
    struct coach *t;
    if (head == NULL) {
        printf("Train has no coaches\n");
        return;
    }
    printf("Engine");
    for (t = head; t != NULL; t = t->next)
        printf(" -> C%d(%s)", t->no, t->type);
    printf("\n");
}

int main() {
    int ch, no, after;
    char type[20];
    printf("1.Attach 2.Detach 3.InsertAfter 4.Display 5.Exit\n");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1 || ch == 5)
            break;
        switch (ch) {
        case 1:
            printf("Enter coach no and type: ");
            scanf("%d %19[^\n]", &no, type);
            attachCoach(no, type);
            break;
        case 2:
            printf("Enter coach no: ");
            scanf("%d", &no);
            detachCoach(no);
            break;
        case 3:
            printf("Enter after no, new no and type: ");
            scanf("%d %d %19[^\n]", &after, &no, type);
            insertCoachAfter(after, no, type);
            break;
        case 4: displayTrain(); break;
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
