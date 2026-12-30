// Matriz de adjacência
// custo: O(n²) de memória
// uso: Grafo denso, n até uns 5000, Floyd-Warshall.
#include "../base.h"

// >>>
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    const ll INF = 1e18;
    vector<vector<ll>> adj(n, vector<ll>(n, INF));  // INF = sem aresta
    for (int i = 0; i < n; i++) adj[i][i] = 0;
    for (int i = 0; i < m; i++) {
        int u, v; ll w;
        cin >> u >> v >> w;
        adj[u][v] = min(adj[u][v], w);  // min: trata arestas repetidas
        adj[v][u] = min(adj[v][u], w);  // não direcionado: as duas direções
    }
    // sem peso: vector<vector<bool>> ou bitset<N> m[N] (bitset: 64 arestas por palavra)
    cout << adj[0][3] << '\n';  // 10
    return 0;
}
// <<<
/* entrada
4 3
0 1 5
0 3 10
0 3 12
saida
10
*/
