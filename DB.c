#include <stdio.h>

int a[20][20], visited[20], n, q[20];

// DFS using recursion
void dfs(int src) {
    int i;
    printf("%d ", src);
    visited[src] = 1;

    for (i = 0; i < n; i++) {
        if (a[src][i] == 1 && !visited[i])
            dfs(i);
    }
}

// BFS using queue
void bfs(int src) {
    int front = 0, rear = 0, i;

    q[rear++] = src;
    visited[src] = 1;

    while (front < rear) {
        src = q[front++];
        printf("%d ", src);

        for (i = 0; i < n; i++) {
            if (a[src][i] == 1 && !visited[i]) {
                q[rear++] = i;
                visited[i] = 1;
            }
        }
    }
}

int main() {
    int i, j, s;
    char ch[10];

    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    printf("Enter traversal method (BFS/DFS): ");
    scanf("%s", ch);

    printf("Enter source city (0 to %d): ", n - 1);
    scanf("%d", &s);

    if (s < 0 || s >= n) {
        printf("Invalid source city!");
        return 0;
    }

    if (ch[0] == 'D' || ch[0] == 'd') {
        printf("DFS Traversal: ");
        dfs(s);
    }
    else if (ch[0] == 'B' || ch[0] == 'b') {
        printf("BFS Traversal: ");
        bfs(s);
    }
    else {
        printf("Invalid traversal method!");
    }

    return 0;
}