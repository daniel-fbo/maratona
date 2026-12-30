// Decomposição em centroides
// custo: O(n log n)
// uso: Contar caminhos com alguma propriedade.
#include "../base.h"

// >>>
struct Centroide {  // conta pares a distância exatamente K
    const vector<vector<int>> &g;
    int K;
    vector<int> tam;
    vector<bool> fora;
    ll total = 0;
    Centroide(const vector<vector<int>> &g, int K)
            : g(g), K(K), tam(g.size()), fora(g.size(), false) {
        decompoe(0);
    }
    int mede(int u, int p) {
        tam[u] = 1;
        for (int v : g[u]) if (v != p && !fora[v]) tam[u] += mede(v, u);
        return tam[u];
    }
    int acha(int u, int p, int n) {  // centroide: nenhum pedaço passa de n/2
        for (int v : g[u]) if (v != p && !fora[v] && tam[v] > n / 2) return acha(v, u, n);
        return u;
    }
    void coleta(int u, int p, int d, vector<int> &out) {
        if (d > K) return;
        out.push_back(d);
        for (int v : g[u]) if (v != p && !fora[v]) coleta(v, u, d + 1, out);
    }
    void decompoe(int s) {
        int c = acha(s, -1, mede(s, -1));
        // cnt[d] = quantos já vistos a distância d de c
        vector<int> cnt(min(K, tam[s]) + 1, 0);
        cnt[0] = 1;
        for (int v : g[c]) if (!fora[v]) {
            vector<int> ds;
            coleta(v, c, 1, ds);
            // caminhos por c
            for (int d : ds) if (K - d < (int)cnt.size()) total += cnt[K - d];
            for (int d : ds) if (d < (int)cnt.size()) cnt[d]++;
        }
        fora[c] = true;  // tira c e resolve cada pedaço
        for (int v : g[c]) if (!fora[v]) decompoe(v);
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 150; t++) {
        int n = (int)sorteia(1, 14);
        vector<vector<int>> g(n);
        vector<vector<int>> d(n, vector<int>(n, 99));
        for (int i = 0; i < n; i++)
            d[i][i] = 0;
        for (int i = 1; i < n; i++) {
            int p = (int)sorteia(0, i - 1);
            g[i].push_back(p);
            g[p].push_back(i);
            d[i][p] = d[p][i] = 1;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        for (int K = 1; K < 6; K++) {
            ll b = 0;
            for (int i = 0; i < n; i++)
                for (int j = i + 1; j < n; j++)
                    b += d[i][j] == K;
            CHECA(Centroide(g, K).total == b);
        }
    }
}
#endif
