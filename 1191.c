/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 05/12/2026
Objetivo    : Transformar uma arvore dada em prefixa e infixa para posfixa
Dificuldade : Tive dificuldades em pensar na lógica de como implementar a funcao posOrdem
Uso de IA   : Utilizei IA para me auxiliar na implementacao da funcao posOrdem
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

void posOrdem(char pre[], char inf[], int *indicePre, int inicio, int fim){
    if(inicio > fim){
        return;
    }
    //pega a raiz pela pre
    char raiz = pre[*indicePre];
    (*indicePre)++;

    int pos = inicio;
    while(pos<=fim && inf[pos] != raiz){
        pos++;
    }

    //percorre a subarvore esquerda
    posOrdem(pre, inf, indicePre, inicio, pos-1);
    //Percorre a subarvore direita
    posOrdem(pre, inf, indicePre, pos+1, fim);
    printf("%c", raiz);
}

int main(){
    char prefixo[60], infixo[60];

    // Lê as duas strings até encontrar o EOF
    while (scanf("%s %s", prefixo, infixo) != EOF) {
        int indicePre = 0;
        posOrdem(prefixo, infixo, &indicePre, 0, strlen(infixo)-1);
        printf("\n");
    }
}