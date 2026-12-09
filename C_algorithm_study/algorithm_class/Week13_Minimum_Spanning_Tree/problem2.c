#include <stdio.h>
#include <stdlib.h>
#pragma warning(disable:4996)

#define MAX_EDGES 1000
#define MAX_NODES 100

typedef struct {
    int u, v, weight;
} Edge;

Edge edges[MAX_EDGES];
int parent[MAX_NODES], rank[MAX_NODES];
int n, m;

int compareEdges(const void* a, const void* b) {
    Edge* edge1 = (Edge*)a;
    Edge* edge2 = (Edge*)b;
    return edge1->weight - edge2->weight;
}

void makeSet(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }
}

int findSet(int u) {
    if (u != parent[u]) {
        parent[u] = findSet(parent[u]);
    }
    return parent[u];
}

void unionSets(int u, int v) {
    int rootU = findSet(u);
    int rootV = findSet(v);

    if (rootU != rootV) {
        if (rank[rootU] > rank[rootV]) {
            parent[rootV] = rootU;
        }
        else if (rank[rootU] < rank[rootV]) {
            parent[rootU] = rootV;
        }
        else {
            parent[rootV] = rootU;
            rank[rootU]++;
        }
    }
}

void kruskal() {
    int totalWeight = 0;
    int edgeCount = 0;

    qsort(edges, m, sizeof(Edge), compareEdges);
    makeSet(n);

    for (int i = 0; i < m && edgeCount < n - 1; i++) {
        Edge edge = edges[i];

        int uSet = findSet(edge.u);
        int vSet = findSet(edge.v);

        if (uSet != vSet) {
            printf(" %d", edge.weight);
            totalWeight += edge.weight;
            edgeCount++;
            unionSets(uSet, vSet);
        }
    }

    printf("\n%d\n", totalWeight);
}

int main() {
    scanf("%d %d", &n, &m);

    for (int i = 0; i < m; i++) {
        int u, v, weight;
        scanf("%d %d %d", &u, &v, &weight);
        edges[i].u = u - 1;
        edges[i].v = v - 1;
        edges[i].weight = weight;
    }

    kruskal();

    return 0;
}