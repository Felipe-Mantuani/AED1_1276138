/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 03/12/2026
Objetivo    : entrada e leitura de vetor usando ponteiros
Dificuldade : Fácil
Uso de IA   : Não fiz nenhum uso de IA para implementar esse código.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main(){
    int *x = malloc(10*sizeof(int));
    if (x == NULL) {
        return 1;
    }
    for (int i = 0; i<10; i++){
        int k;
        scanf("%d", &k);
        if(k<=0) k =1;
        *(x+i) = k;
    }
    for(int j = 0; j<10; j++){
        printf("X[%d] = %d\n", j, *(x+j));
    }
    free(x);
    return 0;
}