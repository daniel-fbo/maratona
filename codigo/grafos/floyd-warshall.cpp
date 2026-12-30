// Floyd-Warshall
// custo: O(n³)
// uso: Distância entre todos os pares, n até uns 500.
// cuidado: O laço do intermediário k é o de fora.
#include "../base.h"

// >>>
const ll INF = LLONG_MAX / 4;
void floyd(vector<vector<ll>> &d) {  // d[i][j] = peso da aresta, INF se não há, 0 em i==i
    int n = d.size();
    for (int k = 0; k < n; k++)      // k = vértice intermediário permitido (laço de FORA!)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    // ciclo negativo: algum d[i][i] < 0 ao final
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 100; t++) {
        int n = 6;
        vector<vector<ll>> d(n, vector<ll>(n, INF));
        for (int i = 0; i < n; i++)
            d[i][i] = 0;
        for (int m = 0; m < 10; m++) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            if (a != b)
                d[a][b] = sorteia(0, 9);
        }
        auto b = d;
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int u = 0; u < n; u++)
                    for (int v = 0; v < n; v++)
                        if (b[i][u] < INF && b[u][v] < INF)
                            b[i][v] = min(b[i][v], b[i][u] + b[u][v]);
        floyd(d);
        CHECA(d == b);
    }
}
#endif
