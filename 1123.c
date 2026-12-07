/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1123>>
Data        : 30/11/2026
Objetivo    : Djikstra
Dificuldade : <<< Djikstra>>>
Uso de IA   : <<<Sim, implementacao e tratamento de dados do beecrowd>>>
------------------------------------------------------------------------------------------*/
#include <stdio.h>

#define MAX 255
#define INF 1000000000 // 10 a nona

int dijkstra(int n, int grafo[][MAX], int origem, int destino) {
    int dist[MAX];
    int visitado[MAX];
    int i, j;

    for (i = 0; i < n; i++) {
        dist[i] = INF;
        visitado[i] = 0;
    }

    dist[origem] = 0;

    for (i = 0; i < n; i++) {
        int u = -1;
        int menor = INF;

        for (j = 0; j < n; j++) {
            if (!visitado[j] && dist[j] < menor) {
                menor = dist[j];
                u = j;
            }
        }

        if (u == -1) {
            break;
        }

        visitado[u] = 1;

        for (j = 0; j < n; j++) {
            if (grafo[u][j] != INF) {
                if (dist[u] + grafo[u][j] < dist[j]) {
                    dist[j] = dist[u] + grafo[u][j];
                }
            }
        }
    }

    return dist[destino];
}

int main() {
    int grafo[MAX][MAX];
    int n, m, c, k;
    int i, j, u, v, p;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4 && (n != 0 || m != 0 || c != 0 || k != 0)) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                grafo[i][j] = INF;
            }
        }

        for (i = 0; i < m; i++) {
            scanf("%d %d %d", &u, &v, &p);

            if (u >= c && v >= c) {
                grafo[u][v] = p;
                grafo[v][u] = p;
            } else if (u >= c && v < c) {
                grafo[u][v] = p;
            } else if (v >= c && u < c) {
                grafo[v][u] = p;
            } else {
                if (v == u + 1) {
                    grafo[u][v] = p;
                } else if (u == v + 1) {
                    grafo[v][u] = p;
                }
            }
        }

        printf("%d\n", dijkstra(n, grafo, k, c - 1));
    }

    return 0;
}