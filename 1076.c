#include <stdio.h>
#include <stdlib.h>

void dfs(int **grafo, int o, int visitado[], int termos, int *movimentos) {
    visitado[o] = 1;

    for (int i = 0; i < termos; i++) {
        if (grafo[o][i] == 1 && visitado[i] != 1) {
            *movimentos += 2;
            dfs(grafo, i, visitado, termos, movimentos);
        }
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    while (T--) {
        int inicio, V, A;
        scanf("%d", &inicio);
        scanf("%d %d", &V, &A);

        int **grafo = (int **)malloc(V * sizeof(int *));
        for (int i = 0; i < V; i++) {
            grafo[i] = (int *)calloc(V, sizeof(int));
        }

        for (int i = 0; i < A; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            grafo[u][v] = 1;
            grafo[v][u] = 1;
        }

        int *visitado = (int *)calloc(V, sizeof(int));
        int movimentos = 0;

        dfs(grafo, inicio, visitado, V, &movimentos);

        printf("%d\n", movimentos);

        for (int i = 0; i < V; i++) {
            free(grafo[i]);
        }
        free(grafo);
        free(visitado);
    }

    return 0;
}