/* ------------------------------------------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1200>>
Data        : 24/11/2026
Objetivo    : Implementação dos algoritmos de busca, "andar na arvore binaria" prefixa, infixa e pos fixa.
Dificuldade : <<<Tratamento de dados do beecrowd>>>
Uso de IA   : <<<Uso para uma soluçao para os espaços no output do programa. Foram dadas várias soluções, a que eu 
achei mais direta é o uso de um vetor aux, que apos algumas outras formas mais particulares de implementação, mas que
alteravam muito logicamente os algoritmos já reconhecidos.Esta foi a soluçao mais pratica e inteligivel.>>>
-----------------------------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cel {
    char chave;
    struct cel *esq;
    struct cel *dir;
} no;

typedef no *arvre;

no* cria_no (char chave) {
    no *novo = (no*) malloc (sizeof(no));
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

arvre insere (arvre r, no* novo) {
    if (r == NULL)
        return novo;
    
    no *seg, *ant_seg;
    seg = r;

    while (seg != NULL) {
        ant_seg = seg;
        if (seg->chave > novo->chave) {
            seg = seg->esq;
        } else {
            seg = seg->dir;
        }
    }
    if (ant_seg->chave > novo->chave) {
        ant_seg->esq = novo;
    } else {
        ant_seg->dir = novo;
    }
    return r;
}

arvre remove_raiz (arvre r) {
    if (r == NULL)
        return NULL;
    
    arvre p, q;
    if (r->esq == NULL) {
        q = r->dir;
    } else {
        p = r;
        q = r->esq;
        while (q->dir != NULL) {
            p = q;
            q = q->dir;
        }
        if (p != r) {
            p->dir = q->esq;
            q->esq = r->esq;
        }
        q->dir = r->dir;
    }
    free (r);
    return q;
}

no* busca (arvre r, char k_chave) {
    if (r == NULL || r->chave == k_chave) {
        return r;
    }
    if (r->chave > k_chave) {
        return busca (r->esq, k_chave);
    } else {
        return busca (r->dir, k_chave);
    }
}

void pre_red (arvre r, char v[], int *k) {
    if (r != NULL) {
        v[(*k)++] = r->chave;
        pre_red(r->esq, v, k);
        pre_red(r->dir, v, k);
    }
}

void em_erd (arvre r, char v[], int *k) {
    if (r != NULL) {
        em_erd(r->esq, v, k);
        v[(*k)++] = r->chave;
        em_erd(r->dir, v, k);
    }
}

void pos_edr (arvre r, char v[], int *k) {
    if (r != NULL) {
        pos_edr(r->esq, v, k);
        pos_edr(r->dir, v, k);
        v[(*k)++] = r->chave;
    }
}

void imprime_vetor (char v[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%c", v[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

int main () {
    arvre r = NULL;
    char cmd[15];
    char letra;
    char saida[60];
    int n;

    while (scanf("%s", cmd) != EOF) {
        if (strcmp(cmd, "I") == 0) {
            scanf(" %c", &letra);
            r = insere(r, cria_no(letra));
        } else if (strcmp(cmd, "P") == 0) {
            scanf(" %c", &letra);
            if (busca(r, letra) != NULL) {
                printf("%c existe\n", letra);
            } else {
                printf("%c nao existe\n", letra);
            }
        } else if (strcmp(cmd, "INFIXA") == 0) {
            n = 0;
            em_erd(r, saida, &n);
            imprime_vetor(saida, n);
        } else if (strcmp(cmd, "PREFIXA") == 0) {
            n = 0;
            pre_red(r, saida, &n);
            imprime_vetor(saida, n);
        } else if (strcmp(cmd, "POSFIXA") == 0) {
            n = 0;
            pos_edr(r, saida, &n);
            imprime_vetor(saida, n);
        }
    }

    while (r != NULL) {
        r = remove_raiz(r);
    }

    return 0;
}