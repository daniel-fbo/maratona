// Par de pontos mais próximos
// custo: O(n log n)
// uso: Menor distância entre dois pontos do plano.
#include "../base.h"

// >>>
struct P { ll x, y; };
ll d2(const P &a, const P &b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }

// p[lo..hi) ordenado por x na entrada
ll cp_rec(vector<P> &p, vector<P> &aux, int lo, int hi) {
    if (hi - lo <= 3) {  // base: força bruta e ordena por y
        ll best = LLONG_MAX;
        for (int i = lo; i < hi; i++)
            for (int j = i + 1; j < hi; j++) best = min(best, d2(p[i], p[j]));
        sort(p.begin() + lo, p.begin() + hi, [](const P &a, const P &b) { return a.y < b.y; });
        return best;
    }
    int mid = (lo + hi) / 2;
    ll midx = p[mid].x;                                     // reta divisória
    ll d = min(cp_rec(p, aux, lo, mid), cp_rec(p, aux, mid, hi));
    merge(p.begin() + lo, p.begin() + mid, p.begin() + mid, p.begin() + hi, aux.begin(),
          [](const P &a, const P &b) { return a.y < b.y; });  // agora p[lo..hi) por y
    copy(aux.begin(), aux.begin() + (hi - lo), p.begin() + lo);
    vector<P> faixa;                                        // pontos a menos de sqrt(d) da reta
    for (int i = lo; i < hi; i++) {
        if ((p[i].x - midx) * (p[i].x - midx) >= d) continue;
        for (int j = (int)faixa.size() - 1; j >= 0; j--) {  // só vizinhos próximos em y
            ll dy = p[i].y - faixa[j].y;
            if (dy * dy >= d) break;
            d = min(d, d2(p[i], faixa[j]));
        }
        faixa.push_back(p[i]);
    }
    return d;
}

ll closest_pair(vector<P> p) {  // devolve a MENOR distância ao quadrado
    sort(p.begin(), p.end(), [](const P &a, const P &b) { return a.x < b.x; });
    vector<P> aux(p.size());
    return cp_rec(p, aux, 0, p.size());
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        vector<P> p((int)sorteia(2, 40));
        for (P& q : p)
            q = {sorteia(-60, 60), sorteia(-60, 60)};
        ll b = LLONG_MAX;
        for (size_t i = 0; i < p.size(); i++)
            for (size_t j = 0; j < i; j++)
                b = min(b, d2(p[i], p[j]));
        CHECA(closest_pair(p) == b);
    }
}
#endif
