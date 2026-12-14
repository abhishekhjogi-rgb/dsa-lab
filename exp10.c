#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TABLE_SIZE 13

struct book {
    long long isbn;
    char title[50], genre[20];
    struct book *next;
};
struct book *table[TABLE_SIZE];     /* all NULL at start */
int collisions = 0;

void addBook(long long isbn, char title[], char genre[]) {
    int h = isbn % TABLE_SIZE;
    struct book *t;
    for (t = table[h]; t != NULL; t = t->next)
        if (t->isbn == isbn) {
            printf("Duplicate ISBN - book already exists in catalog\n");
            return;
        }
    if (table[h] != NULL)
        collisions++;
    t = malloc(sizeof(struct book));
    t->isbn = isbn;
    strcpy(t->title, title);
    strcpy(t->genre, genre);
    t->next = table[h];             /* insert at front of chain */
    table[h] = t;
    printf("Inserted at bucket %d\n", h);
}

void getBook(long long isbn) {
    struct book *t;
    for (t = table[isbn % TABLE_SIZE]; t != NULL; t = t->next)
        if (t->isbn == isbn) {
            printf("{Title: %s, Genre: %s}\n", t->title, t->genre);
            return;
        }
    printf("Book not found\n");
}

int getCollisionCount() {
    return collisions;
}

int main() {
    int ch;
    long long isbn;
    char title[50], genre[20];
    printf("1.Add 2.Get 3.Collisions 4.Exit\n");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1 || ch == 4)
            break;
        switch (ch) {
        case 1:
            printf("Enter ISBN: ");
            scanf("%lld", &isbn);
            printf("Enter title: ");
            scanf(" %49[^\n]", title);
            printf("Enter genre: ");
            scanf(" %19[^\n]", genre);
            addBook(isbn, title, genre);
            break;
        case 2:
            printf("Enter ISBN: ");
            scanf("%lld", &isbn);
            getBook(isbn);
            break;
        case 3: printf("Collisions: %d\n", getCollisionCount()); break;
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
