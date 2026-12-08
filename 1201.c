/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 07/12/2026
Objetivo    : Realizar diversas operacoes usando arvore binaria
Dificuldade : tive dificuldades em remover um unico no da arvore
Uso de IA   : Utilizei IA para me auxiliar na funcao de remover no
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No{
    int valor;
    struct No *esquerda, *direita;
} No;

No* insere(No* raiz, int x){
    if(raiz == NULL){
        No* novo = (No*)malloc(sizeof(No));
        novo->valor = x;
        novo->esquerda = NULL;
        novo -> direita = NULL;
        return novo;
    }
    else{
        if(x < raiz->valor){
            raiz->esquerda = insere(raiz->esquerda, x);
        }
        else if(x > raiz->valor){
            raiz->direita = insere(raiz->direita, x);
        }
        return raiz;
    }
}

void pre(No* raiz, int* primeiro){
    if(raiz != NULL){
        if(!(*primeiro)){
            printf(" ");
        }
        printf("%d", raiz->valor);
        *primeiro = 0;
        pre(raiz->esquerda, primeiro);
        pre(raiz->direita, primeiro);
    }
}

void inf(No* raiz, int* primeiro){
    if(raiz != NULL){
        inf(raiz->esquerda, primeiro);
        if(!(*primeiro)){
            printf(" ");
        }
        printf("%d", raiz->valor);
        *primeiro = 0;
        inf(raiz->direita, primeiro);
    }
}

void pos(No* raiz, int* primeiro){
    if(raiz != NULL){
        pos(raiz->esquerda, primeiro);
        pos(raiz->direita, primeiro);
        if(!(*primeiro)){
            printf(" ");
        }
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
}


No* busca(No* raiz, int alvo){
    if(raiz == NULL || raiz->valor == alvo){
        return raiz;
    }
    else{
        if(alvo<raiz->valor){
            return busca(raiz->esquerda, alvo);
        }
        return busca(raiz->direita, alvo);
    }
}

No* remover(No* raiz, int x){
    if(raiz == NULL) return NULL;
    if(x < raiz-> valor){
        raiz->esquerda = remover(raiz->esquerda, x);
    }
    else if (x > raiz->valor){
        raiz->direita = remover(raiz->direita, x);
    }
    else{
        //caso 1: nao possui filho esquerdo
        if(raiz->esquerda == NULL){
            No* aux = raiz->direita;
            free(raiz);
            return aux;
        }
        //caso 2: nao possui filho direito
        if(raiz->direita == NULL){
            No* aux = raiz->esquerda;
            free(raiz);
            return aux;
        }
        // Caso 3: possui dois filhos (usa o maior elemento da subárvore esquerda)
        No* antecessor = raiz->esquerda;
        while (antecessor->direita != NULL) {
            antecessor = antecessor->direita;
        }
        raiz->valor = antecessor->valor;
        raiz->esquerda = remover(raiz->esquerda, antecessor->valor);

    }
    return raiz;
}

void destruirArv(No* raiz){
    if(raiz != NULL){
        destruirArv(raiz->esquerda);
        destruirArv(raiz->direita);
        free(raiz);
    }
}

int main(){
    No* raiz = NULL;
    char comando[10];
    int valor;
    while (scanf("%9s", comando) != EOF) {
        if(strcmp(comando, "I") == 0){
            scanf(" %d", &valor);
            raiz = insere(raiz, valor);
        }
        if(strcmp(comando, "P")==0){
            scanf(" %d", &valor);
            No* aux = busca(raiz, valor);
            if(aux!=NULL){
                printf("%d existe\n", valor);
            }
            else{
                printf("%d nao existe\n", valor);
            }
        }
        if(strcmp(comando, "R") == 0){
            scanf(" %d", &valor);
            raiz = remover(raiz, valor);
        }
        if(strcmp(comando, "INFIXA") == 0){
            int primeiro = 1;
            inf(raiz, &primeiro);
            printf("\n");
        }
        if(strcmp(comando, "POSFIXA") == 0){
            int primeiro = 1;
            pos(raiz, &primeiro);
            printf("\n");
        }
        if(strcmp(comando, "PREFIXA") == 0){
            int primeiro = 1;
            pre(raiz, &primeiro);
            printf("\n");
        }
    }
    destruirArv(raiz);
    return 0;
}