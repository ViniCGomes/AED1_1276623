/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1194>>
Data        : 30/11/2026
Objetivo    : Logica do dfs(impressao pos fixa) em uma arvore binaria
Dificuldade : <<< >>>
Uso de IA   : <<<Sim, implementacao e tratamento de dados do beecrowd>>>
-----------------------------------------------------------------------------------------------------------------*/
#include <stdio.h>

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
    int total_casos;
    scanf("%d", &total_casos);

    for (int caso = 0; caso < total_casos; caso++) {
        int termos;
        char prefixa[60];
        char infixa[60];

        scanf("%d", &termos);
        scanf("%s", prefixa);
        scanf("%s", infixa);

        int indice_pre = 0;

        dfs_posfixa(prefixa, infixa, 0, termos - 1, &indice_pre);
        printf("\n");
    }

    return 0;
}