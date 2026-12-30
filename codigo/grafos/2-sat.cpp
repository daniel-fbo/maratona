// 2-SAT
// custo: O(n + m)
// uso: Variáveis sim/não com restrições de duas em duas.
#include "../base.h"
#include "tarjan.cpp"

// >>>
struct DoisSat {  // literal: 2*i = x_i verdadeiro, 2*i+1 = falso
    int n;
    vector<vector<int>> g;
    DoisSat(int n) : n(n), g(2 * n) {}
    void ou(int a, int b) {  // (a ou b): não a implica b, não b implica a
        g[a ^ 1].push_back(b);
        g[b ^ 1].push_back(a);
    }
    void obriga(int a) { ou(a, a); }
    void diferentes(int a, int b) { ou(a, b); ou(a ^ 1, b ^ 1); }
    vector<bool> resolve() {  // vazio se impossível
        Tarjan t(g);
        t.resolve();
        vector<bool> x(n);
        for (int i = 0; i < n; i++) {
            if (t.comp[2 * i] == t.comp[2 * i + 1]) return {};
            x[i] = t.comp[2 * i] < t.comp[2 * i + 1];  // Tarjan numera em ordem inversa
        }
        return x;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int sim = 0;
    for (int t = 0; t < 400; t++) {
        int n = 5, m = (int)sorteia(1, 14);
        DoisSat d(n);
        vector<pair<int, int>> c;
        while (m--) {
            int a = (int)sorteia(0, 9), b = (int)sorteia(0, 9);
            c.push_back({a, b});
            d.ou(a, b);
        }
        auto vale = [&](auto f) {
            for (auto [a, b] : c)
                if (!(f(a / 2) != (a & 1)) && !(f(b / 2) != (b & 1)))
                    return false;
            return true;
        };
        bool ok = false;
        for (int k = 0; k < 32; k++)
            ok |= vale([&](int i) { return bool(k >> i & 1); });
        auto r = d.resolve();
        CHECA(r.empty() == !ok);
        if (ok) {
            sim++;
            CHECA(vale([&](int i) { return bool(r[i]); }));
        }
    }
    CHECA(sim > 50 && sim < 390);
}
#endif
