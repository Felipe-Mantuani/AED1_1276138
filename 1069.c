/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 03/12/2026
Objetivo    : Procurar diamantes (<>) no meio da areia (.) usando pilhas, inserindo quando encontra '<' e removendo e adicionando um diamante quando encontra '>'
Dificuldade : Média
Uso de IA   : Utilizei IA para me ajudar a entender o que se pedia no exercicio
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    char c;
    struct No* prox;
} No;

void push(No *cabeca, char x){
    No* novo = malloc(sizeof(No));
    novo -> c = x;
    novo -> prox = cabeca -> prox;
    cabeca -> prox = novo;
}

int pop(No* cabeca){
    if(cabeca->prox==NULL){
        return 0;
    }
    No *aux = cabeca->prox;
    cabeca->prox = aux->prox;
    free(aux);
    return 1;
}

void esvaziarPilha(No* cabeca){
    while(cabeca->prox != NULL){
        pop(cabeca);
    }
}

int main(){
    int n;
    scanf("%d", &n);
    while (getchar() != '\n'); //remover o \n
    for(int i = 0; i<n; i++){
        No* topo = malloc(sizeof(No));
        topo->prox = NULL;
        char diamantes[1005];
        int qtd = 0; //quantidade de diamantes encontrados
        fgets(diamantes, sizeof(diamantes), stdin);
        for(int j = 0; diamantes[j]!='\0' && diamantes[j]!='\n'; j++){
            if(diamantes[j] == '<'){
                push(topo, '<');
            }
            else if(diamantes[j] == '>'){
                if(pop(topo)){
                    qtd++;
                }
            }
        }
        printf("%d\n", qtd);
        esvaziarPilha(topo);
        free(topo);
    }

    return 0;
}