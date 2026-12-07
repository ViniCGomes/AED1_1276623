/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1157>>
Data        : 07/12/2026
Objetivo    : Sintaxe ponteiros
Dificuldade : <<<>>>
Uso de IA   : <<<Logica ,utlizacao de op bitwise e saida do beecrowd>>>
-----------------------------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>

int **aloca_matriz(int n) {
    int **m = (int **) malloc(n * sizeof(int *));
    if (m == NULL) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        m[i] = (int *) malloc(n * sizeof(int));
        if (m[i] == NULL) {
            for (int k = 0; k < i; k++) {
                free(m[k]);
            }
            free(m);
            return NULL;
        }
    }
    return m;
}

void libera_matriz(int **m, int n) {
    if (m != NULL) {
        for (int i = 0; i < n; i++) {
            free(m[i]);
        }
        free(m);
    }
}

int conta_digitos(int valor) {
    int digitos = 1;
    while (valor >= 10) {
        valor /= 10;
        digitos++;
    }
    return digitos;
}

int main() {
    int n;

    while (scanf("%d", &n) == 1 && n != 0) {
        int **m = aloca_matriz(n);
        if (m == NULL) {
            return 1;
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                m[i][j] = 1 << (i + j);
            }
        }

        int largura = conta_digitos(m[n - 1][n - 1]);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j > 0) {
                    printf(" ");
                }
                printf("%*d", largura, m[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        libera_matriz(m, n);
    }

    return 0;
}