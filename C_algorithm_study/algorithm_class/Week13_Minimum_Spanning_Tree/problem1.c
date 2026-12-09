#include <stdio.h>
#include <stdlib.h>
#pragma warning(disable:4996)

#define MAX_NODES 100
#define INF 1000000000

int graph[MAX_NODES][MAX_NODES];
int visited[MAX_NODES];
int order[MAX_NODES];
int n, m;

void prim(int start) {
    int minWeight[MAX_NODES];
    int totalWeight = 0;
    int orderIndex = 0;

    for (int i = 0; i < n; i++) {
        minWeight[i] = INF;
        visited[i] = 0;
    }

    minWeight[start] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && (u == -1 || minWeight[j] < minWeight[u])) {
                u = j;
            }
        }

        visited[u] = 1;
        totalWeight += minWeight[u];
        order[orderIndex++] = u + 1;

        for (int v = 0; v < n; v++) {
            if (graph[u][v] && !visited[v] && graph[u][v] < minWeight[v]) {
                minWeight[v] = graph[u][v];
            }
        }
    }

    for (int i = 0; i < orderIndex; i++) {
        printf(" %d", order[i]);
    }
    printf("\n%d\n", totalWeight);
}

int main() {
    scanf("%d %d", &n, &m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v, weight;
        scanf("%d %d %d", &u, &v, &weight);
        u--;
        v--;
        graph[u][v] = weight;
        graph[v][u] = weight;
    }

    prim(0);

    return 0;
}
