/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1123>>
Data        : 07/11/2026
Objetivo    : Pilha
Dificuldade : <<< >>>
Uso de IA   : <<<Logica e saida beecrowd>>>
------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    char simbolo;
    struct no *prox;
} No;

No* empilha(No *topo, char c) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo != NULL) {
        novo->simbolo = c;
        novo->prox = topo;
        return novo;
    }
    return topo;
}

No* desempilha(No *topo) {
    if (topo == NULL) {
        return NULL;
    }
    No *temp = topo;
    topo = topo->prox;
    free(temp);
    return topo;
}

void libera_pilha(No *topo) {
    while (topo != NULL) {
        topo = desempilha(topo);
    }
}

int main() {
    int n;
    char mina[1005];

    if (scanf("%d", &n) != 1) {
        return 1;
    }

    while (n--) {
        scanf("%s", mina);
        No *topo = NULL;
        int diamantes = 0;

        for (int i = 0; mina[i] != '\0'; i++) {
            if (mina[i] == '<') {
                topo = empilha(topo, '<');
            } else if (mina[i] == '>') {
                if (topo != NULL) {
                    topo = desempilha(topo);
                    diamantes++;
                }
            }
        }

        printf("%d\n", diamantes);
        libera_pilha(topo);
    }

    return 0;
}