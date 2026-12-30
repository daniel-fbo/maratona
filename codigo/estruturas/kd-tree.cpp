// KD-tree
// custo: O(log n) médio
// uso: Ponto mais próximo, com muitas consultas.
#include "../base.h"

// >>>
struct KDTree {
    struct P { ll x, y; };
    vector<P> pts;                        // árvore implícita: meio do intervalo é a raiz
    KDTree(vector<P> v) : pts(move(v)) { build(0, pts.size(), 0); }
    static ll coord(const P &p, int eixo) { return eixo ? p.y : p.x; }
    void build(int l, int r, int eixo) {  // pts[l..r)
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        nth_element(pts.begin() + l, pts.begin() + m, pts.begin() + r,
                    // mediana em O(n)
                    [&](const P &a, const P &b) { return coord(a, eixo) < coord(b, eixo); });
        build(l, m, eixo ^ 1);  // alterna o eixo
        build(m + 1, r, eixo ^ 1);
    }
    ll melhor;
    void busca(int l, int r, int eixo, const P &q) {
        if (l >= r) return;
        int m = (l + r) / 2;
        ll dx = pts[m].x - q.x, dy = pts[m].y - q.y;
        melhor = min(melhor, dx * dx + dy * dy);  // o nó do meio
        ll diff = coord(q, eixo) - coord(pts[m], eixo);
        if (diff < 0) {                           // lado do ponto primeiro
            busca(l, m, eixo ^ 1, q);
            // o outro só se puder ter algo melhor
            if (diff * diff < melhor) busca(m + 1, r, eixo ^ 1, q);
        } else {
            busca(m + 1, r, eixo ^ 1, q);
            if (diff * diff < melhor) busca(l, m, eixo ^ 1, q);
        }
    }
    // dist²
    ll mais_proximo(const P &q) {
        melhor = LLONG_MAX;
        busca(0, pts.size(), 0, q);
        return melhor;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<KDTree::P> p(60);
    for (auto& q : p)
        q = {sorteia(-99, 99), sorteia(-99, 99)};
    KDTree k(p);
    for (int t = 0; t < 300; t++) {
        KDTree::P q = {sorteia(-120, 120), sorteia(-120, 120)};
        ll b = LLONG_MAX;
        for (auto& a : p)
            b = min(b, (a.x - q.x) * (a.x - q.x) + (a.y - q.y) * (a.y - q.y));
        CHECA(k.mais_proximo(q) == b);
    }
}
#endif
