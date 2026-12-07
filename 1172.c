/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1172>>
Data        : 07/12/2026
Objetivo    : Sintaxe ponteiros
Dificuldade : <<<>>>
Uso de IA   : <<<Nao>>>
-----------------------------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *X = (int *) malloc(10 * sizeof(int));
    if (X == NULL) {
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        scanf("%d", X + i);
        if (*(X + i) <= 0) {
            *(X + i) = 1;
        }
    }

    for (int i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(X + i));
    }

    free(X);
    return 0;
}