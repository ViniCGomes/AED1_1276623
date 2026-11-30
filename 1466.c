/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1466>>
Data        : 26/11/2026
Objetivo    : Usar bfs, ou seja uma fila com marcadores inicio e fim, dentro de uma arvore
Dificuldade : <<<Compreensao de como o bfs funciona na arvore binaria>>>
Uso de IA   : <<<Sim, implementacao da logica e sugestao da resolucao do bfs>>>
-----------------------------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int chave;
    struct cel *esq;
    struct cel *dir;
} no;

typedef no *arvore;

no* cria_novo(int chave) {
    no* novo = (no*) malloc(sizeof(no));
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

arvore insere (arvore r, no *novo) {
    if (r == NULL)
        return novo;
    
    if (r->chave > novo->chave) 
        r->esq = insere (r->esq, novo);
    if (r->chave < novo->chave)
        r->dir = insere (r->dir, novo);
    if (r->chave == novo->chave)
        free (novo);
    
    return r;
}

arvore deleta_r (arvore r) {
    if (r == NULL)
        return NULL;
    no *a, *b;
    if (r->esq == NULL)
        b = r->dir;
    else {
        a = r;
        b = r->esq;

        while (b->dir != NULL) {
            a = b;
            b = b->dir;
        }
        if (a != r) {
            a->dir = b->esq;
            b->esq = r->esq;
        }
        b->dir = r->dir;
    }

    free(r);
    return b;
}

int main() {
    
    int C;
    
    scanf("%d", &C);

    for (int a = 1; a <= C; a++ ) {
        arvore r = NULL;
        int N;
        scanf ("%d", &N);

        for (int b = 0; b < N; b++) {
            int in;
            scanf("%d", &in);
            r = insere (r, cria_novo(in));
        }

        no* fila[600];
        int inicio = 0, fim = 0;

        if (r != NULL) {
            fila[fim++] = r;
        }

        printf("Case %d:\n", a);

        int primeiro = 1; 

        while (inicio < fim) {
            no* atual = fila[inicio++];

            if (!primeiro) {
                printf(" ");
            }
            printf("%d", atual->chave);
            primeiro = 0;

            if (atual->esq != NULL) {
                fila[fim++] = atual->esq;
            }
            if (atual->dir != NULL) {
                fila[fim++] = atual->dir;
            }
        }

        printf("\n\n");

        while (r !=NULL)
            r = deleta_r(r);
    }
    
    return 0;
}