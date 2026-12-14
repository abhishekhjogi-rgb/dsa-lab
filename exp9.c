#include <stdio.h>
#include <string.h>
#define MAX 20

int a[MAX][MAX], visited[MAX], n;

void dfs(int src) {
    int i;
    visited[src] = 1;
    printf("%d\n", src);
    for (i = 0; i < n; i++)
        if (a[src][i] == 1 && !visited[i])
            dfs(i);
}

void bfs(int src) {
    int queue[MAX], front = 0, rear = 0, i, v;
    visited[src] = 1;
    printf("%d\n", src);
    queue[rear++] = src;
    while (front < rear) {
        v = queue[front++];
        for (i = 0; i < n; i++)
            if (a[v][i] == 1 && !visited[i]) {
                visited[i] = 1;
                printf("%d\n", i);
                queue[rear++] = i;
            }
    }
}

int main() {
    int i, j, s;
    char method[5];

    printf("Enter number of cities: ");
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Invalid number of cities\n");
        return 0;
    }
    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%1d", &a[i][j]);      /* reads 0101 or 0 1 0 1 */
    printf("Enter method (BFS/DFS): ");
    scanf("%4s", method);
    printf("Enter source city: ");
    scanf("%d", &s);
    if (s < 0 || s >= n) {
        printf("Invalid source city\n");
        return 0;
    }

    if (strcmp(method, "DFS") == 0)
        dfs(s);
    else if (strcmp(method, "BFS") == 0)
        bfs(s);
    else
        printf("Invalid method\n");
    return 0;
}
