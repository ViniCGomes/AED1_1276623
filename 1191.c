/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1191>>
Data        : 30/11/2026
Objetivo    : Logica do dfs(impressao pos fixa) em uma arvore binaria
Dificuldade : <<< >>>
Uso de IA   : <<<Sim, implementacao e tratamento de dados do beecrowd>>>
-----------------------------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>

int buscar_na_infixa(char *infixa, int inicio, int fim, char letra) {
    for (int i = inicio; i <= fim; i++) {
        if (infixa[i] == letra) {
            return i;
        }
    }
    return -1;
}

void dfs_posfixa(char *prefixa, char *infixa, int in_inicio, int in_fim, int *indice_pre) {
    if (in_inicio > in_fim) {
        return;
    }

    char o = prefixa[*indice_pre];
    *indice_pre = *indice_pre + 1;

    int pos = buscar_na_infixa(infixa, in_inicio, in_fim, o);

    dfs_posfixa(prefixa, infixa, in_inicio, pos - 1, indice_pre);
    dfs_posfixa(prefixa, infixa, pos + 1, in_fim, indice_pre);

    printf("%c", o);
}

int main() {
    char prefixa[30];
    char infixa[30];

    while (1) {
        if (scanf("%s", prefixa) != 1) {
            break;
        }

        if (scanf("%s", infixa) != 1) {
            break;
        }

        int termos = strlen(prefixa);
        int indice_pre = 0;

        dfs_posfixa(prefixa, infixa, 0, termos - 1, &indice_pre);
        printf("\n");
    }

    return 0;
}