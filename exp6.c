#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct song {
    char name[50];
    struct song *next, *prev;
};
struct song *head = NULL, *current = NULL;

void addSong(char name[]) {
    struct song *n = malloc(sizeof(struct song)), *t;
    strcpy(n->name, name);
    if (head == NULL) {
        n->next = n->prev = n;
        head = current = n;
    } else {
        n->prev = head->prev;
        n->next = head;
        head->prev->next = n;
        head->prev = n;
    }
    printf("Playlist: ");
    t = head;
    do {
        printf("%s -> ", t->name);
        t = t->next;
    } while (t != head);
    printf("(back to %s)\n", head->name);
}

struct song *find(char name[]) {
    struct song *t = head;
    if (head == NULL)
        return NULL;
    do {
        if (strcmp(t->name, name) == 0)
            return t;
        t = t->next;
    } while (t != head);
    return NULL;
}

void removeSong(char name[]) {
    struct song *t = find(name);
    if (t == NULL) {
        printf("Song not found\n");
        return;
    }
    if (t->next == t) {             /* only one song */
        head = current = NULL;
    } else {
        if (t == current)
            current = t->next;
        if (t == head)
            head = t->next;
        t->prev->next = t->next;
        t->next->prev = t->prev;
    }
    free(t);
    printf("Removed.\n");
}

void next() {
    if (current == NULL) {
        printf("Playlist is empty\n");
        return;
    }
    current = current->next;
    printf("Current: %s\n", current->name);
}

void previous() {
    if (current == NULL) {
        printf("Playlist is empty\n");
        return;
    }
    current = current->prev;
    printf("Current: %s\n", current->name);
}

void searchAndPlay(char name[]) {
    struct song *t = find(name);
    if (t == NULL) {
        printf("Song not found\n");
        return;
    }
    current = t;
    printf("Now Playing: %s\n", current->name);
}

int main() {
    int ch;
    char name[50];
    printf("1.Add 2.Remove 3.Next 4.Previous 5.Play 6.Exit\n");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1 || ch == 6)
            break;
        if (ch == 1 || ch == 2 || ch == 5) {
            printf("Enter song name: ");
            scanf(" %49[^\n]", name);
        }
        switch (ch) {
        case 1: addSong(name); break;
        case 2: removeSong(name); break;
        case 3: next(); break;
        case 4: previous(); break;
        case 5: searchAndPlay(name); break;
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
