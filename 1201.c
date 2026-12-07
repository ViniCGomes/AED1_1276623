/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1201>>
Data        : 07/12/2026
Objetivo    : Implementacao de algoritmo de caminho em arvore binaria, com algoritmo de apagar
no especifico.
Dificuldade : <<<Tratamento de dados de saida do beecrowd>>>
Uso de IA   : <<<Sim, implementacao e tratamento de dados do beecrowd>>>
------------------------------------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no {
    int chave;
    struct no *esq;
    struct no *dir;
} no;

typedef no* arvore;

arvore aloca_no(int chave) {
    arvore novo = (arvore) malloc(sizeof(no));
    if (novo != NULL) {
        novo->chave = chave;
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

arvore insere(arvore r, int chave) {
    if (r == NULL) {
        return aloca_no(chave);
    }
    if (chave < r->chave) {
        r->esq = insere(r->esq, chave);
    } else if (chave > r->chave) {
        r->dir = insere(r->dir, chave);
    }
    return r;
}

int busca(arvore r, int chave) {
    if (r == NULL) {
        return 0;
    }
    if (chave == r->chave) {
        return 1;
    }
    if (chave < r->chave) {
        return busca(r->esq, chave);
    }
    return busca(r->dir, chave);
}

arvore remove_raiz(arvore r) {
    if (r == NULL) {
        return NULL;
    }

    no *a, *b;
    if (r->esq == NULL) {
        b = r->dir;
    } else {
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

arvore remove_no(arvore r, int chave) {
    if (r == NULL) {
        return NULL;
    }
    if (chave < r->chave) {
        r->esq = remove_no(r->esq, chave);
    } else if (chave > r->chave) {
        r->dir = remove_no(r->dir, chave);
    } else {
        return remove_raiz(r);
    }
    return r;
}

void infixa(arvore r, int *primeiro) {
    if (r != NULL) {
        infixa(r->esq, primeiro);
        if (!(*primeiro)) {
            printf(" ");
        }
        printf("%d", r->chave);
        *primeiro = 0;
        infixa(r->dir, primeiro);
    }
}

void prefixa(arvore r, int *primeiro) {
    if (r != NULL) {
        if (!(*primeiro)) {
            printf(" ");
        }
        printf("%d", r->chave);
        *primeiro = 0;
        prefixa(r->esq, primeiro);
        prefixa(r->dir, primeiro);
    }
}

void posfixa(arvore r, int *primeiro) {
    if (r != NULL) {
        posfixa(r->esq, primeiro);
        posfixa(r->dir, primeiro);
        if (!(*primeiro)) {
            printf(" ");
        }
        printf("%d", r->chave);
        *primeiro = 0;
    }
}

void libera_arvore(arvore r) {
    if (r != NULL) {
        libera_arvore(r->esq);
        libera_arvore(r->dir);
        free(r);
    }
}

int main() {
    arvore t = NULL;
    char comando[15];
    int valor;

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            scanf("%d", &valor);
            t = insere(t, valor);
        } else if (strcmp(comando, "P") == 0) {
            scanf("%d", &valor);
            if (busca(t, valor)) {
                printf("%d existe\n", valor);
            } else {
                printf("%d nao existe\n", valor);
            }
        } else if (strcmp(comando, "R") == 0) {
            scanf("%d", &valor);
            t = remove_no(t, valor);
        } else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            infixa(t, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            prefixa(t, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixa(t, &primeiro);
            printf("\n");
        }
    }

    libera_arvore(t);
    return 0;
}