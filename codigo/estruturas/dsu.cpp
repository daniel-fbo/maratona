// Union-Find
// custo: quase O(1) amortizado
// uso: Juntar grupos e perguntar se dois estão no mesmo.
// cuidado: Não separa grupos: para remover arestas, processe ao contrário.
#include "../base.h"

// >>>
struct DSU {
    vector<int> p, sz;
    int comps;
    DSU(int n) : p(n), sz(n, 1), comps(n) { iota(p.begin(), p.end(), 0); }  // cada um sozinho
    int find(int x) {
        // compressão "pela metade" (iterativa, sem recursão)
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;  // já juntos
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b]; comps--;
        return true;
    }
    bool mesmo(int a, int b) { return find(a) == find(b); }
    int tamanho(int x) { return sz[find(x)]; }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 50; t++) {
        int n = 20;
        DSU d(n);
        vector<int> c(n);
        iota(c.begin(), c.end(), 0);
        for (int k = 0; k < 25; k++) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            CHECA(d.unite(a, b) == (c[a] != c[b]));
            int x = c[a], y = c[b];
            for (int& z : c)
                if (z == x)
                    z = y;
            int p = (int)sorteia(0, n - 1), q = (int)sorteia(0, n - 1);
            CHECA(d.mesmo(p, q) == (c[p] == c[q]) &&
                  d.tamanho(p) == count(c.begin(), c.end(), c[p]));
        }
        CHECA(d.comps == (int)set<int>(c.begin(), c.end()).size());
    }
}
#endif
