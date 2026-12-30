// Union-Find com paridade
// custo: quase O(1) amortizado
// uso: "a e b são iguais" ou "opostos"; bipartição com arestas chegando.
#include "../base.h"

// >>>
struct DSUParidade {              // "a e b estão em lados opostos/iguais"
    vector<int> p, par;           // par[x] = paridade de x em relação ao pai
    DSUParidade(int n) : p(n), par(n, 0) { iota(p.begin(), p.end(), 0); }
    pair<int, int> find(int x) {  // (raiz, paridade de x até a raiz)
        if (p[x] == x) return {x, 0};
        auto [r, pp] = find(p[x]);
        par[x] ^= pp; p[x] = r;   // compressão acumulando a paridade
        return {r, par[x]};
    }
    bool une(int a, int b, int d) {  // impõe paridade(a) ^ paridade(b) = d; false se contradiz
        auto [ra, pa] = find(a);
        auto [rb, pb] = find(b);
        if (ra == rb) return (pa ^ pb) == d;
        p[rb] = ra; par[rb] = pa ^ pb ^ d;
        return true;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = 6;
        vector<array<int, 3>> r;
        DSUParidade d(n);
        for (int k = 0; k < 8; k++) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1),
                x = (int)sorteia(0, 1);
            r.push_back({a, b, x});
            bool ok = false;
            for (int m = 0; m < (1 << n); m++) {
                bool s = true;
                for (auto [p, q, z] : r)
                    s &= ((m >> p ^ m >> q) & 1) == z;
                ok |= s;
            }
            CHECA(d.une(a, b, x) == ok);
            if (!ok)
                r.pop_back();
        }
    }
}
#endif
