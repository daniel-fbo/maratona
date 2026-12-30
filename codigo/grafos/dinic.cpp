// Fluxo máximo (Dinic)
// custo: O(n² * m); O(m * √n) em emparelhamento
// uso: Fluxo, corte mínimo, caminhos disjuntos.
#include "../base.h"

// >>>
struct Dinic {
    struct Ar { int v; ll cap; };
    vector<Ar> e;  // e[i] e e[i ^ 1] são ida e volta
    vector<vector<int>> g;
    vector<int> niv, it;
    Dinic(int n) : g(n), niv(n), it(n) {}
    void add(int u, int v, ll cap, ll volta = 0) {  // não dirigida: volta = cap
        g[u].push_back(e.size()); e.push_back({v, cap});
        g[v].push_back(e.size()); e.push_back({u, volta});
    }
    bool bfs(int s, int t) {
        fill(niv.begin(), niv.end(), -1);
        niv[s] = 0;
        queue<int> q; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int i : g[u])
                if (e[i].cap > 0 && niv[e[i].v] == -1) {
                    niv[e[i].v] = niv[u] + 1;
                    q.push(e[i].v);
                }
        }
        return niv[t] != -1;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t || f == 0) return f;
        for (int &k = it[u]; k < (int)g[u].size(); k++) {  // & : não repete aresta morta
            int i = g[u][k];
            if (niv[e[i].v] != niv[u] + 1) continue;
            if (ll d = dfs(e[i].v, t, min(f, e[i].cap))) {
                e[i].cap -= d;
                e[i ^ 1].cap += d;
                return d;
            }
        }
        return 0;
    }
    ll fluxo(int s, int t) {
        ll total = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (ll d = dfs(s, t, LLONG_MAX)) total += d;
        }
        return total;
    }
    // depois do fluxo: u está do lado de s no corte mínimo se niv[u] != -1
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        int n = 6;
        vector<array<ll, 3>> a;
        Dinic d(n);
        for (int i = 0; i < 12; i++) {
            ll u = sorteia(0, n - 1), v = sorteia(0, n - 1), c = sorteia(0, 9);
            a.push_back({u, v, c});
            d.add((int)u, (int)v, c);
        }
        ll corte = LLONG_MAX;
        for (int m = 0; m < (1 << n); m++)
            if ((m & 1) && !(m >> (n - 1) & 1)) {
                ll s = 0;
                for (auto [u, v, c] : a)
                    if ((m >> u & 1) && !(m >> v & 1))
                        s += c;
                corte = min(corte, s);
            }
        CHECA(d.fluxo(0, n - 1) == corte);
        ll s = 0;
        for (auto [u, v, c] : a)
            if (d.niv[u] != -1 && d.niv[v] == -1)
                s += c;
        CHECA(s == corte);
    }
}
#endif
