/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 04/12/2026
Objetivo    : Contar quantos passos no labirinto, usando grafos
Dificuldade : Tive dificuldades para entender o que se pedia no exercicio
Uso de IA   : utilizei IA para me ajudar a entender o exercicio
-------------------------------------------------------------------------- */

#include <stdio.h>

int dfs(int atual, int v, int m[v][v], int visitado[v]){
    visitado[atual] = 1; //Marca o vertice como ja visitado
    int passos = 0;
    for(int vizinho = 0; vizinho < v; vizinho++){
        if(m[atual][vizinho] == 1 && visitado[vizinho] == 0){
            passos++; //passo de ida
            passos+= dfs(vizinho, v, m, visitado);
            passos++; //passo de volta
        }
    }
    return passos;
}

int main(){
    int t;
    scanf("%d", &t);
    for(int i = 0; i<t; i++){
        int n; //No inicial
        scanf("%d", &n);
        int v, a;
        scanf("%d %d", &v, &a);
        int m[v][v];
        for(int l = 0; l<v; l++){
            for(int c = 0; c<v; c++){
                m[l][c] = 0;
            }
        }
        for(int j = 0; j<a; j++){
            int u, w;
            scanf("%d %d", &u, &w);
            m[u][w] = 1;
            m[w][u] = 1;
        }
        int visitado[v]; //vetor de visitas
        for(int k = 0; k<v; k++){
            visitado[k] = 0;
        }
        int totalPassos = dfs(n, v, m, visitado);
        printf("%d\n", totalPassos);
    }
    return 0;
}
