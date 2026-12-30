// BFS com caminho
// custo: O(n + m)
// uso: Menor número de arestas até cada vértice.
// cuidado: Marque ao enfileirar, não ao tirar, senão o vértice entra várias vezes.
#include "../base.h"

// >>>
vector<int> bfs(const vector<vector<int>> &g, int s, vector<int> &pai) {
    int n = g.size();
    vector<int> dist(n, -1);  // -1 = não visitado
    pai.assign(n, -1);
    queue<int> q;
    dist[s] = 0; q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u])
            if (dist[v] == -1) {  // marca AO ENFILEIRAR (não ao tirar)
                dist[v] = dist[u] + 1;
                pai[v] = u;
                q.push(v);
            }
    }
    return dist;
}

vector<int> caminho(const vector<int> &pai, int t) {    // de s até t (t precisa ser alcançável)
    vector<int> c;
    for (int v = t; v != -1; v = pai[v]) c.push_back(v);  // sobe pelos pais
    reverse(c.begin(), c.end());
    return c;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 100; t++) {
        int n = 9;
        vector<vector<int>> g(n);
        vector<vector<int>> d(n, vector<int>(n, 99));
        vector<int> pai;
        for (int i = 0; i < n; i++)
            d[i][i] = 0;
        for (int m = 0; m < 12; m++) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            g[a].push_back(b);
            if (a != b)
                d[a][b] = 1;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        auto r = bfs(g, 0, pai);
        for (int i = 0; i < n; i++) {
            CHECA(r[i] == (d[0][i] == 99 ? -1 : d[0][i]));
            if (r[i] >= 0) {
                auto c = caminho(pai, i);
                CHECA((int)c.size() == r[i] + 1 && c[0] == 0 && c.back() == i);
            }
        }
    }
}
#endif
