// Prim
// custo: O(m log n)
// uso: Ligar tudo com custo mínimo, crescendo de um vértice.
#include "../base.h"

// >>>
ll prim(const vector<vector<pair<int, ll>>> &g) {  // -1 se desconexo
    int n = g.size();
    vector<bool> na_arvore(n, false);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;  // (peso, v)
    pq.push({0, 0});
    ll total = 0; int cont = 0;
    while (!pq.empty() && cont < n) {
        auto [w, u] = pq.top(); pq.pop();
        if (na_arvore[u]) continue;               // já entrou por uma aresta mais barata
        na_arvore[u] = true; total += w; cont++;
        for (auto [v, wv] : g[u])
            if (!na_arvore[v]) pq.push({wv, v});  // candidatas que saem da árvore
    }
    return cont == n ? total : -1;
}

// grafo denso (n <= 5000, matriz): Prim O(n²) sem heap -> escolha o min com um laço simples
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = 6;
        vector<tuple<ll, int, int>> e;
        int m = (int)sorteia(3, 9);
        while (m--) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            if (a != b)
                e.push_back({sorteia(1, 20), a, b});
        }
        ll b = -1;
        for (int k = 0; k < (1 << e.size()); k++)
            if (__builtin_popcount(k) == n - 1) {
                vector<int> c(n);
                iota(c.begin(), c.end(), 0);
                ll s = 0;
                int j = 0;
                for (size_t i = 0; i < e.size(); i++)
                    if (k >> i & 1) {
                        auto [w, u, v] = e[i];
                        int x = c[u], y = c[v];
                        j += x != y;
                        s += w;
                        for (int& z : c)
                            if (z == x)
                                z = y;
                    }
                if (j == n - 1 && (b < 0 || s < b))
                    b = s;
            }
        vector<vector<pair<int, ll>>> x(n);
        for (auto [w, u, v] : e)
            x[u].push_back({v, w}), x[v].push_back({u, w});
        CHECA(prim(x) == b);
    }
}
#endif
