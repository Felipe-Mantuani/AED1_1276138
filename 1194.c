/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 15/11/2026 
Objetivo    : reconstruir uma árvore binária a partir dos seus percursos prefixo (pré-ordem) e infixo (em-ordem) para determinar e imprimir o seu percurso posfixo (pós-ordem).
Dificuldade : Díficil
Uso de IA   : Utilizei IA para me auxiliar na logica de construcao da arvore
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    char letra;
    struct No *esquerda, *direita;
} No;

int busca(char arr[], int inicio, int fim, char valor) {
    int i;
    for (i = inicio; i <= fim; i++) {
        if (arr[i] == valor) return i;
    }
    return -1;
}

int preIndex = 0;
No* constroiArvore(char pre[], char in[], int inInicio, int inFim) {
    if (inInicio > inFim) return NULL;

    No* raiz = (No*)malloc(sizeof(No));
    raiz->letra = pre[preIndex++];
    raiz->esquerda = raiz->direita = NULL;

    if (inInicio == inFim) return raiz;

    int inIndice = busca(in, inInicio, inFim, raiz->letra);

    raiz->esquerda = constroiArvore(pre, in, inInicio, inIndice - 1);
    raiz->direita  = constroiArvore(pre, in, inIndice + 1, inFim);

    return raiz;
}

void post(No* raiz) {
    if (raiz != NULL) {
        post(raiz->esquerda);
        post(raiz->direita);
        printf("%c", raiz->letra);
    }
}

void liberaArvore(No* raiz) {
    if (raiz != NULL) {
        liberaArvore(raiz->esquerda);
        liberaArvore(raiz->direita);
        free(raiz);
    }
}

int main() {
    int c;
    scanf("%d", &c);
    while (c--) {
        int n;
        char pre[53], in[53];
        scanf("%d %s %s", &n, pre, in);
        preIndex = 0;
        No* raiz = constroiArvore(pre, in, 0, n - 1);
        post(raiz);
        printf("\n");
        liberaArvore(raiz);
    }
    return 0;
}