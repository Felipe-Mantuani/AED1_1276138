/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 22/11/2026
Objetivo    : Verificar os componentes conexos
Dificuldade : Tive dificuldades no DFS
Uso de IA   : Usei IA para me auxiliar no DFS
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int** inicializarMatriz(int v){
    int **m = (int**)malloc(v*sizeof(int*));
    for(int c = 0; c<v; c++){
        m[c] = (int*)malloc(v*sizeof(int));
        for (int j = 0; j < v; j++) {
            m[c][j] = 0;
        }
    }
    return m;
}

void dfs(int atual, int v, int **grafo, int visitado[], int componentes) {
    visitado[atual] = componentes;

    for (int i = 0; i < v; i++) {
        if (grafo[atual][i] == 1 && visitado[i] == 0) {
            dfs(i, v, grafo, visitado, componentes);
        }
    }
}

int main(){
    int n;
    scanf("%d", &n);
    for(int i = 1; i<=n; i++){
        int v, e;
        scanf("%d %d", &v, &e);
        int **grafo = inicializarMatriz(v);
        char u, w;
        for(int j = 0; j<e; j++){
            scanf(" %c %c", &u, &w);
            //Para pegar os indices
            int x = u - 'a';
            int y = w - 'a';
            grafo[x][y] = 1;
            grafo[y][x] = 1;
        }
        int *visitado = calloc(v, sizeof(int)); //vetor inicializa com 0
        int componentes = 0;

        for (int k = 0; k < v; k++) {
            if (visitado[k] == 0) {
                componentes++;
                dfs(k, v, grafo, visitado, componentes);
            }
        }
        printf("Case #%d:\n", i);

        for (int c = 1; c <= componentes; c++) {
            for (int j = 0; j < v; j++) {
                if (visitado[j] == c) {
                    printf("%c,", 'a' + j);
                }
            }
            printf("\n");
        }
        printf("%d connected components\n", componentes);
        printf("\n");
    }

    return 0;
}