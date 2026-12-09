#include <stdio.h>
#pragma warning(disable:4996)

#define MAX 100
#define INF 30000

typedef struct Node {
    int vertex;
    int distance;
} Node;

typedef struct Queue {
    Node heap[MAX * MAX];
    int size;
} Queue;

void initQueue(Queue* Q) {
    Q->size = 0;
}

void insertQueue(Queue* Q, int vertex, int distance) {
    Q->heap[Q->size].vertex = vertex;
    Q->heap[Q->size].distance = distance;
    int current = Q->size++;

    while (current > 0 && Q->heap[current].distance < Q->heap[(current - 1) / 2].distance) {
        Node temp = Q->heap[current];
        Q->heap[current] = Q->heap[(current - 1) / 2];
        Q->heap[(current - 1) / 2] = temp;
        current = (current - 1) / 2;
    }
}

Node removeMin(Queue* Q) {
    Node min = Q->heap[0];
    Q->heap[0] = Q->heap[--Q->size];
    int current = 0;

    while (current * 2 + 1 < Q->size) {
        int child = current * 2 + 1;
        if (child + 1 < Q->size && Q->heap[child + 1].distance < Q->heap[child].distance) {
            child++;
        }
        if (Q->heap[current].distance <= Q->heap[child].distance) {
            break;
        }
        Node temp = Q->heap[current];
        Q->heap[current] = Q->heap[child];
        Q->heap[child] = temp;
        current = child;
    }
    return min;
}

void DijkstraShortestPaths(int G[MAX][MAX], int n, int s, int d[MAX]) {
    Queue Q;
    initQueue(&Q);

    for (int i = 0; i < n; i++) {
        d[i] = INF;
    }
    d[s] = 0;
    insertQueue(&Q, s, 0);

    while (Q.size > 0) {
        Node u = removeMin(&Q);

        for (int v = 0; v < n; v++) {
            if (G[u.vertex][v] > 0) {
                int weight = G[u.vertex][v];
                if (d[u.vertex] + weight < d[v]) {
                    d[v] = d[u.vertex] + weight;
                    insertQueue(&Q, v, d[v]);
                }
            }
        }
    }
}

int main() {
    int n, m, s;
    int G[MAX][MAX] = { 0 };
    int d[MAX];

    scanf("%d %d %d", &n, &m, &s);
    s--;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        u--;
        v--;
        G[u][v] = w;
        G[v][u] = w;
    }

    DijkstraShortestPaths(G, n, s, d);

    for (int i = 0; i < n; i++) {
        if (i != s && d[i] != INF) {
            printf("%d %d\n", i + 1, d[i]);
        }
    }

    return 0;
}