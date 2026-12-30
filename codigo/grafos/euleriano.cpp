// Caminho e circuito euleriano
// custo: O(n + m)
// uso: Passar por toda aresta exatamente uma vez.
#include "../base.h"

// >>>
// grafo NÃO dirigido; devolve os vértices na ordem, ou vazio se não existe
vector<int> euler(int n, const vector<pair<int, int>> &es) {
    if (es.empty()) return {};
    vector<vector<pair<int, int>>> g(n);
    for (int i = 0; i < (int)es.size(); i++) {
        g[es[i].first].push_back({es[i].second, i});
        g[es[i].second].push_back({es[i].first, i});
    }
    int impares = 0, s = es[0].first;
    for (int u = 0; u < n; u++) if (g[u].size() % 2) { impares++; s = u; }
    if (impares > 2) return {};  // 0 ímpares: circuito; 2: caminho
    vector<bool> usada(es.size(), false);
    vector<int> pilha = {s}, r;
    while (!pilha.empty()) {     // Hierholzer sem recursão
        int u = pilha.back();
        while (!g[u].empty() && usada[g[u].back().second]) g[u].pop_back();
        if (g[u].empty()) { r.push_back(u); pilha.pop_back(); continue; }
        auto [v, id] = g[u].back(); g[u].pop_back();
        usada[id] = true;
        pilha.push_back(v);
    }
    if (r.size() != es.size() + 1) return {};  // arestas em mais de uma componente
    return r;                                  // dirigido: inverta r no fim
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int achou = 0;
    for (int t = 0; t < 500; t++) {
        int n = 5, m = (int)sorteia(1, 7);
        vector<pair<int, int>> e;
        for (int i = 0; i < m; i++)
            e.push_back({(int)sorteia(0, n - 1), (int)sorteia(0, n - 1)});
        auto r = euler(n, e);
        vector<int> c(n), gr(n, 0);
        iota(c.begin(), c.end(), 0);
        for (auto [a, b] : e) {
            gr[a]++;
            gr[b]++;
            int x = c[a], y = c[b];
            for (int& z : c)
                if (z == x)
                    z = y;
        }
        set<int> s;
        int imp = 0;
        for (int i = 0; i < n; i++) {
            if (gr[i])
                s.insert(c[i]);
            imp += gr[i] % 2;
        }
        CHECA(r.empty() == !(s.size() == 1 && imp <= 2));
        if (r.empty())
            continue;
        achou++;
        multiset<pair<int, int>> q;
        for (auto [a, b] : e)
            q.insert(minmax(a, b));
        for (size_t i = 0; i + 1 < r.size(); i++) {
            auto it = q.find(minmax(r[i], r[i + 1]));
            CHECA(it != q.end());
            q.erase(it);
        }
        CHECA(q.empty());
    }
    CHECA(achou > 50);
}
#endif
