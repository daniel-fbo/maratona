// Fecho convexo
// custo: O(n log n)
// uso: Menor polígono convexo que contém todos os pontos.
#include "../base.h"
#include "ponto.cpp"

// >>>
vector<P> fecho(vector<P> p) {  // anti-horário, sem pontos alinhados
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size(), k = 0;
    if (n < 3) return p;
    vector<P> h(2 * n);
    for (int i = 0; i < n; i++) {  // parte de baixo
        while (k >= 2 && lado(h[k - 2], h[k - 1], p[i]) <= 0) k--;  // não vira à esquerda
        h[k++] = p[i];
    }
    for (int i = n - 2, base = k + 1; i >= 0; i--) {  // parte de cima
        while (k >= base && lado(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);  // o último repete o primeiro
    return h;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        vector<P> p((int)sorteia(3, 14));
        for (P& q : p)
            q = {sorteia(-5, 5), sorteia(-5, 5)};
        auto h = fecho(p);
        int n = h.size();
        set<P> v;
        for (P a : p) {
            bool ext = true;
            for (P b : p)
                for (P c : p)
                    if (!(b == a) && !(c == a) && lado(b, c, a) == 0 &&
                        escalar(b - a, c - a) < 0)
                        ext = false;
            if (ext) {
                bool sep = false;
                for (P b : p)
                    if (!(b == a)) {
                        bool e = true, d = true;
                        for (P c : p)
                            if (!(c == a)) {
                                int l = lado(a, b, c);
                                e &= l >= 0;
                                d &= l <= 0;
                            }
                        sep |= e || d;
                    }
                if (sep)
                    v.insert(a);
            }
        }
        if (n >= 3) {
            CHECA(set<P>(h.begin(), h.end()) == v && (int)v.size() == n);
            for (int i = 0; i < n; i++)
                for (P q : p)
                    CHECA(lado(h[i], h[(i + 1) % n], q) >= 0);
        }
    }
}
#endif
