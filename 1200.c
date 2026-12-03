/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 03/12/2026
Objetivo    : Adicionar na arvore binaria, percorrer e apresentar posfixa, infixa e prefixa
Dificuldade : Fácil
Uso de IA   : Não usei IA
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char valor;
    struct No *direita, *esquerda;
} No;

No* push(No* raiz, char l) {
    if (raiz == NULL) {
        No* aux = (No*)malloc(sizeof(No));

        if (aux == NULL) return raiz;

        aux->valor = l;
        aux->direita = NULL;
        aux->esquerda = NULL;

        return aux;
    }
    else {
        if (l < raiz->valor) {
            raiz->esquerda = push(raiz->esquerda, l);
        }
        else if (l > raiz->valor) {
            raiz->direita = push(raiz->direita, l);
        }

        return raiz;
    }
}

void inf(No* raiz, int *primeiro) {
    if (raiz == NULL) return;

    inf(raiz->esquerda, primeiro);

    if (*primeiro == 0) printf(" ");
    printf("%c", raiz->valor);
    *primeiro = 0;

    inf(raiz->direita, primeiro);
}

void pre(No* raiz, int *primeiro) {
    if (raiz == NULL) return;

    if (*primeiro == 0) printf(" ");
    printf("%c", raiz->valor);
    *primeiro = 0;

    pre(raiz->esquerda, primeiro);
    pre(raiz->direita, primeiro);
}

void post(No* raiz, int *primeiro) {
    if (raiz == NULL) return;

    post(raiz->esquerda, primeiro);
    post(raiz->direita, primeiro);

    if (*primeiro == 0) printf(" ");
    printf("%c", raiz->valor);
    *primeiro = 0;
}

No* busca(No* raiz, char l) {
    if (raiz == NULL || raiz->valor == l) {
        return raiz;
    }
    else {
        if (l < raiz->valor) {
            return busca(raiz->esquerda, l);
        }
        else {
            return busca(raiz->direita, l);
        }
    }
}

void limpa(No* raiz) {
    if (raiz != NULL) {
        limpa(raiz->esquerda);
        limpa(raiz->direita);
        free(raiz);
    }
}

int main() {
    No* raiz = NULL;
    char comando[10];
    char letra;

    while (scanf("%9s", comando) != EOF) {

        if (strcmp(comando, "I") == 0) {
            scanf(" %c", &letra);
            raiz = push(raiz, letra);
        }

        else if (strcmp(comando, "P") == 0) {
            scanf(" %c", &letra);

            No* aux = busca(raiz, letra);

            if (aux == NULL) {
                printf("%c nao existe\n", letra);
            }
            else {
                printf("%c existe\n", letra);
            }
        }

        else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            inf(raiz, &primeiro);
            printf("\n");
        }

        else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            post(raiz, &primeiro);
            printf("\n");
        }

        else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            pre(raiz, &primeiro);
            printf("\n");
        }
    }

    limpa(raiz);

    return 0;
}