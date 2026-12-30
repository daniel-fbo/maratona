// Union-Find com desfazer
// custo: O(log n)
// uso: Desfazer a última união: conectividade offline, D&C no tempo.
#include "../base.h"

// >>>
struct DSUDesfaz {
    vector<int> p, sz, pilha;  // pilha = raízes que viraram filhas
    int comps;
    DSUDesfaz(int n) : p(n), sz(n, 1), comps(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) const { while (p[x] != x) x = p[x]; return x; }  // SEM compressão
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) { pilha.push_back(-1); return false; }
        if (sz[a] < sz[b]) swap(a, b);  // por tamanho: altura O(log n)
        p[b] = a; sz[a] += sz[b]; comps--;
        pilha.push_back(b);
        return true;
    }
    void desfaz() {  // desfaz o último unite
        int b = pilha.back(); pilha.pop_back();
        if (b == -1) return;
        sz[p[b]] -= sz[b]; p[b] = b; comps++;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int n = 12;
    DSUDesfaz d(n);
    vector<vector<int>> h = {vector<int>(n)};
    iota(h[0].begin(), h[0].end(), 0);
    for (int t = 0; t < 3000; t++) {
        if (h.size() == 1 || sorteia(0, 2)) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            auto c = h.back();
            CHECA(d.unite(a, b) == (c[a] != c[b]));
            int x = c[a], y = c[b];
            for (int& z : c)
                if (z == x)
                    z = y;
            h.push_back(c);
        } else {
            d.desfaz();
            h.pop_back();
        }
        int p = (int)sorteia(0, n - 1), q = (int)sorteia(0, n - 1);
        CHECA((d.find(p) == d.find(q)) == (h.back()[p] == h.back()[q]));
        if (h.size() > 40)
            while (h.size() > 1)
                d.desfaz(), h.pop_back();
    }
}
#endif
