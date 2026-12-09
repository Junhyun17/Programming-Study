#include <stdio.h>
#pragma warning(disable:4996)

#define MAX 100
#define INF 30000

typedef struct Edge {
    int u, v, weight;
} Edge;

void BellmanFordShortestPaths(int n, int m, Edge edges[], int s, int d[MAX]) {
    for (int i = 0; i < n; i++) {
        d[i] = INF;
    }
    d[s] = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int weight = edges[j].weight;
            if (d[u] != INF && d[u] + weight < d[v]) {
                d[v] = d[u] + weight;
            }
        }
    }
}

int main() {
    int n, m, s;
    Edge edges[MAX * MAX];
    int d[MAX];

    scanf("%d %d %d", &n, &m, &s);
    s--;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        u--;
        v--;
        edges[i].u = u;
        edges[i].v = v;
        edges[i].weight = w;
    }

    BellmanFordShortestPaths(n, m, edges, s, d);

    for (int i = 0; i < n; i++) {
        if (i != s && d[i] != INF) {
            printf("%d %d\n", i + 1, d[i]);
        }
    }

    return 0;
}
