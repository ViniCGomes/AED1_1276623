/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Vinicius Cesar Gomes>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1195>>
Data        : 23/11/2026
Objetivo    : Arvore binaria busca
Dificuldade : <<< Entendimento das estruturas caminho, criacao e destruicao de arvores binarias>>>
Uso de IA   : <<<Sim, implementacao e tratamento de dados do beecrowd>>>
-----------------------------------------------------------------------------------------------------------------*/
#include <stdlib.h>
#include <stdio.h>

typedef struct cel {
    int chave;// invariante : chave.esq <= chave.raiz <= chave.dir
    struct cel* esq;
    struct cel* dir;
} node;

typedef node* arvre;

node* cria_node(int);
arvre insere (arvre, node*);
arvre remove_raiz (arvre);
void pre_red(arvre);
void em_erd(arvre);
void pos_edr(arvre);


int main () {
    int C ; 
    scanf("%d", &C);
    for (int i = 0; i < C; i++) {
        int N;
        scanf ("%d",&N);
        arvre semente = NULL;

        for (int j = 0; j < N; j++) {
            int val;
            scanf ("%d", &val);
            semente = insere (semente, cria_node (val));
        }
        
        printf("Case %d:\n", i + 1);

        printf("Pre.:");
        pre_red(semente);
        printf("\n");

        printf("In..:");
        em_erd(semente);
        printf("\n");

        printf("Post:");
        pos_edr(semente);
        printf("\n\n");

        while (semente != NULL) {
            semente = remove_raiz (semente);
        }

    }

        

    return 0;
}

node* cria_node (int chave) {
    node* novo = (node*) malloc (sizeof (node));
    novo->esq = NULL;
    novo->dir = NULL;
    novo->chave = chave;

    return novo;
}

arvre insere (arvre r, node *novo) {
    node *saida, *ant_saida;
    //caso.1 : r seja NULL
    if (r == NULL) {
        return novo;
    }
    saida = r;

    //caso.2 : r aponta para um no
    //vai fazer saida = NULL && ant_saida->saida(ultima folha da sequencia), trata esq e dir
    while (saida != NULL) {
        ant_saida = saida;
        if (saida->chave > novo->chave) {
            saida = saida->esq;
        } else {
            saida = saida->dir;
        }
    }
    //insere aqui realmente, trata esq e direita 
    if (ant_saida->chave > novo->chave) {
        ant_saida->esq = novo;
    } else {
        ant_saida->dir = novo;
    }
    
    return r;
}

arvre remove_raiz (arvre r) {
    if (r == NULL) 
        return NULL;
        
    arvre a, b;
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
    free (r);
    return b;
}

void pre_red(arvre r) {
    if (r != NULL) {
        printf(" %d", r->chave);
        pre_red(r->esq);
        pre_red(r->dir);
    }
}

void em_erd (arvre r) {
    if (r != NULL) {
        em_erd(r->esq);
        printf(" %d", r->chave);
        em_erd(r->dir);
    }
}

void pos_edr (arvre r){
    if (r != NULL) {
        pos_edr(r->esq);
        pos_edr(r->dir);
        printf(" %d", r->chave);
    }
}