/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 03/12/2026
Objetivo    : apresentar a matriz de acordo com a entrada do usuario, usando alocacao dinamica de matriz
Dificuldade : Média
Uso de IA   : Não fiz nenhum uso de IA para implementar esse código.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int** InicializaMatriz(int n) {
    int **matriz = malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        matriz[i] = malloc(n * sizeof(int));
    }

    int inicio_linha = 1;
    for (int i = 0; i < n; i++) {
        int valor = inicio_linha;
        for (int j = 0; j < n; j++) {
            matriz[i][j] = valor;
            valor *= 2;
        }
        inicio_linha *= 2;
    }

    return matriz;
}

void LiberaMatriz(int **matriz, int n) {
    for (int i = 0; i < n; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

int main() {
    int x;
    while (1) {
        scanf("%d", &x);
        if (x == 0) break;

        int **mat = InicializaMatriz(x);

        int maior = mat[x - 1][x - 1];
        int t = 0;
        while (maior > 0) {
            maior /= 10;
            t++;
        }

        for (int i = 0; i < x; i++) {
            for (int j = 0; j < x; j++) {
                if (j == 0)
                    printf("%*d", t, mat[i][j]);
                else
                    printf(" %*d", t, mat[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        LiberaMatriz(mat, x);
    }
    return 0;
}