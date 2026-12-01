#include <stdio.h>

int adj[20][20], visited[20], queue[20];
int n, front = -1, rear = -1;

void bfs(int start) {
    int i, curr;
    visited[start] = 1;
    queue[++rear] = start;

    printf("BFS Traversal: ");
    while (front != rear) {
        curr = queue[++front];
        printf("%d ", curr);

        for (i = 0; i < n; i++) {
            if (adj[curr][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
    printf("\n");
}

int main() {
    int i, j, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (%dx%d):\n", n, n);
    for (i = 0; i < n; i++) {
        visited[i] = 0;
        for (j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("Enter starting vertex (0 to %d): ", n - 1);
    scanf("%d", &start);

    bfs(start);

    return 0;
}

