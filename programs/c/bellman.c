#include <stdio.h>

void printPath(int parent[], int v) {
    if (v == -1) {
        return;
    }
    printPath(parent, parent[v]);
    printf("%d ", v);
}

int main() {
    int v, e, src;

    printf("Enter number of vertices: ");
    scanf("%d", &v);
    printf("Enter number of edges: ");
    scanf("%d", &e);

    int edge[e][3];

    printf("Enter source, destination and weight:\n");
    for (int i = 0; i < e; i++) {
        scanf("%d %d %d", &edge[i][0], &edge[i][1], &edge[i][2]);
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    int dist[v], parent[v];
    for (int i = 0; i < v; i++) {
        dist[i] = 9999;
        parent[i] = -1;
    }
    dist[src] = 0;

    // Relax all edges v-1 times
    for (int i = 1; i < v; i++) {
        for (int j = 0; j < e; j++) {
            int u = edge[j][0];
            int d = edge[j][1];
            int w = edge[j][2];
            if (dist[u] != 9999 && dist[u] + w < dist[d]) {
                dist[d] = dist[u] + w;
                parent[d] = u;
            }
        }
    }

    // Check for negative weight cycle
    for (int j = 0; j < e; j++) {
        int u = edge[j][0];
        int d = edge[j][1];
        int w = edge[j][2];
        if (dist[u] != 9999 && dist[u] + w < dist[d]) {
            printf("Negative weight cycle found\n");
            return 0;
        }
    }

    printf("\nVertex\tDistance\tPath\n");
    for (int i = 0; i < v; i++) {
        printf("%d\t%d\t\t", i, dist[i]);
        printPath(parent, i);
        printf("\n");
    }

    return 0;
}
