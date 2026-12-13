#include <stdio.h>

// Function to print path
void printParent(int parent[], int v) {
    if (v == -1)
        return;
    printParent(parent, parent[v]);
    printf("%d ", v);
}

int main() {
    int n, src;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    int graph[n][n];
    int dist[n], visited[n], parent[n];

    printf("Enter adjacency matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    // Initialize distances, visited and parent
    for (int i = 0; i < n; i++) {
        dist[i] = 999;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;

    // Dijkstra Algorithm
    for (int count = 0; count < n - 1; count++) {
        int min = 999, u = -1;

        // Find minimum distance vertex
        for (int i = 0; i < n; i++) {
            if (visited[i] == 0 && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        // Stop if the remaining vertices are unreachable
        if (u == -1)
            break;

        visited[u] = 1;

        // Update distances
        for (int v = 0; v < n; v++) {
            if (graph[u][v] != 0 && visited[v] == 0) {
                if (dist[v] > dist[u] + graph[u][v]) {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    // Output
    printf("\nVertex\tDistance\tPath\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t", i, dist[i]);
        printParent(parent, i);
        printf("\n");
    }

    return 0;
}
