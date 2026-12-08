/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Felipe Silva Mantuani
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 08/12/2026
Objetivo    : Calcular o menor custo total de pedágio para o veículo chegar ao destino (cidade C-1), partindo da cidade K, onde foi consertado
Dificuldade : Difícil
Uso de IA   : Utilizei IA para me auxiliar no codigo
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAX 250
#define INF 1000000000

int g[MAX][MAX];   /* g[a][b] = pedágio de a para b, ou -1 se não pode ir */
int d[MAX], vis[MAX];

/* só aceita a estrada de x para y se x for livre (fora da rota)
   ou se for o próximo passo da rota */
void add(int x, int y, int p, int C) {
    if (x >= C || (y == x + 1 && y < C))
        g[x][y] = p;
}

int main() {
    int N, M, C, K;
    while (scanf("%d %d %d %d", &N, &M, &C, &K) == 4 && N) {
        for (int i = 0; i < N; i++) {
            d[i] = INF;
            vis[i] = 0;
            for (int j = 0; j < N; j++) g[i][j] = -1;
        }

        while (M--) {
            int a, b, p;
            scanf("%d %d %d", &a, &b, &p);
            add(a, b, p, C);
            add(b, a, p, C);
        }

        /* Dijkstra a partir de K */
        d[K] = 0;
        for (int it = 0; it < N; it++) {
            int u = -1;
            for (int i = 0; i < N; i++)
                if (!vis[i] && (u == -1 || d[i] < d[u])) u = i;
            vis[u] = 1;

            for (int v = 0; v < N; v++)
                if (g[u][v] >= 0 && d[u] + g[u][v] < d[v])
                    d[v] = d[u] + g[u][v];
        }

        printf("%d\n", d[C - 1]);
    }
    return 0;
}