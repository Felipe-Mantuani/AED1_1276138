/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 22/11/2026
Objetivo    : Verificar se existe pelo menos um loop no grafo direcionado
Dificuldade : Tive dificuldades na implementação do código, pois estava fazendo com a matriz de adjacência porém deu problema de memoria no beecrowd
Uso de IA   : Usei IA para me esclarecer porque estava dando problema de memoria, ai ele me deu a ideia de fazer lista de adjascência
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int destino;
    struct No *prox;
} No;

void insere(No **lista, int destino) {
    No *novo = malloc(sizeof(No));

    novo->destino = destino;
    novo->prox = *lista;

    *lista = novo;
}

int dfs(int atual, No **grafo, int estado[]) {
    estado[atual] = 1;

    for (No *p = grafo[atual]; p != NULL; p = p->prox) {
        int vizinho = p->destino;

        if (estado[vizinho] == 1) {
            return 1;
        }

        if (estado[vizinho] == 0) {
            if (dfs(vizinho, grafo, estado)) {
                return 1;
            }
        }
    }

    estado[atual] = 2;
    return 0;
}

int main() {
    int t;
    scanf("%d", &t);

    for (int i = 0; i < t; i++) {
        int n, m;
        scanf("%d %d", &n, &m);

        No **grafo = calloc(n, sizeof(No*));

        for (int k = 0; k < m; k++) {
            int a, b;
            scanf("%d %d", &a, &b);

            insere(&grafo[a-1], b-1);
        }

        int *estado = calloc(n, sizeof(int));
        int ciclo = 0;

        for (int j = 0; j < n; j++) {
            if (estado[j] == 0) {
                if (dfs(j, grafo, estado)) {
                    ciclo = 1;
                    break;
                }
            }
        }

        if (ciclo) {
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }

        for (int j = 0; j < n; j++) {
            No *p = grafo[j];
            while (p != NULL) {
                No *aux = p;
                p = p->prox;
                free(aux);
            }
        }

        free(grafo);
        free(estado);
    }

    return 0;
}
