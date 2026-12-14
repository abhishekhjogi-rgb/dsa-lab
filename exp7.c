#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct emp {
    int empId;
    char name[30];
    struct emp *left, *right;       /* doubly linked node */
};
struct emp *root = NULL;

void insertEmployee(int empId, char name[]) {
    struct emp **p = &root;         /* link where the new node goes */
    while (*p != NULL) {
        if (empId == (*p)->empId) {
            printf("Employee ID already exists\n");
            return;
        }
        p = (empId < (*p)->empId) ? &(*p)->left : &(*p)->right;
    }
    *p = malloc(sizeof(struct emp));
    (*p)->empId = empId;
    strcpy((*p)->name, name);
    (*p)->left = (*p)->right = NULL;
    printf("Employee inserted\n");
}

void inorder(struct emp *t) {
    if (t == NULL) return;
    inorder(t->left);
    printf("{%d,%s} ", t->empId, t->name);
    inorder(t->right);
}

void preorder(struct emp *t) {
    if (t == NULL) return;
    printf("{%d,%s} ", t->empId, t->name);
    preorder(t->left);
    preorder(t->right);
}

void postorder(struct emp *t) {
    if (t == NULL) return;
    postorder(t->left);
    postorder(t->right);
    printf("{%d,%s} ", t->empId, t->name);
}

void searchEmployee(int empId) {
    struct emp *t = root;
    while (t != NULL && t->empId != empId)
        t = (empId < t->empId) ? t->left : t->right;
    if (t == NULL)
        printf("Employee not found\n");
    else
        printf("Found: {empId:%d, name:%s}\n", t->empId, t->name);
}

int main() {
    int ch, id;
    char name[30];
    printf("1.Insert 2.Inorder 3.Preorder 4.Postorder 5.Search 6.Exit\n");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1 || ch == 6)
            break;
        if (ch >= 2 && ch <= 4 && root == NULL) {
            printf("No employees found\n");
            continue;
        }
        switch (ch) {
        case 1:
            printf("Enter empId and name: ");
            scanf("%d %29[^\n]", &id, name);
            insertEmployee(id, name);
            break;
        case 2: inorder(root); printf("\n"); break;
        case 3: preorder(root); printf("\n"); break;
        case 4: postorder(root); printf("\n"); break;
        case 5:
            printf("Enter empId: ");
            scanf("%d", &id);
            searchEmployee(id);
            break;
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
