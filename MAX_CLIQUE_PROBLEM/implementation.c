#include <stdio.h>

#define MAXN 500

int n;
int adj[MAXN][MAXN];
int order[MAXN];
int degree[MAXN];
int c[MAXN];
int max_clique = 0;
int found = 0;

// Check adjacency after ordering
int is_adj(int u, int v) {
    return adj[order[u]][order[v]];
}

// Build U ∩ N(v)
int build_intersection(int* U, int usize, int v, int* newU) {
    int k = 0;
    for (int i = 0; i < usize; i++) {
        if (is_adj(U[i], v))
            newU[k++] = U[i];
    }
    return k;
}

void clique(int* U, int usize, int size) {
    if (usize == 0) {
        if (size > max_clique) {
            max_clique = size;
            found = 1;
        }
        return;
    }

    while (usize > 0) {

        if (size + usize <= max_clique)   // old pruning
            return;

        int v = U[0];                      // smallest index

        if (size + c[v] <= max_clique)     // new pruning
            return;

        // Remove v from U
        for (int i = 0; i < usize - 1; i++)
            U[i] = U[i + 1];
        usize--;

        int newU[MAXN];
        int newSize = build_intersection(U, usize, v, newU);

        clique(newU, newSize, size + 1);

        if (found) return;
    }
}

// Sort vertices by degree
void order_vertices() {
    for (int i = 0; i < n; i++)
        order[i] = i;

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (degree[order[j]] < degree[order[i]]) {
                int t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
}

void run_algorithm() {
    order_vertices();

    max_clique = 0;

    for (int i = n - 1; i >= 0; i--) {
        found = 0;

        int U[MAXN];
        int usize = 0;

        for (int j = i + 1; j < n; j++)
            if (adj[order[i]][order[j]])
                U[usize++] = j;

        clique(U, usize, 1);

        c[i] = max_clique;
    }
}

int main() {
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    // Initialize adjacency matrix
    for (int i = 0; i < n; i++) {
        degree[i] = 0;
        for (int j = 0; j < n; j++)
            adj[i][j] = 0;
    }

    int m, u, v;
    printf("Enter number of edges: ");
    scanf("%d", &m);

    printf("Enter edges (u v):\n");
    for (int i = 0; i < m; i++) {
        scanf("%d %d", &u, &v);

        adj[u][v] = 1;
        adj[v][u] = 1;

        degree[u]++;
        degree[v]++;
    }

    run_algorithm();

    printf("Maximum Clique Size = %d\n", max_clique);

    return 0;
}
