// Área e ponto em polígono
// custo: O(n)
// uso: Área com inteiros; ponto dentro, fora ou na borda.
#include "../base.h"
#include "segmentos.cpp"

// >>>
ll area2(const vector<P> &p) {  // o DOBRO da área; > 0 se anti-horário
    ll s = 0;
    for (size_t i = 0; i < p.size(); i++) s += cruz(p[i], p[(i + 1) % p.size()]);
    return s;
}

int dentro(const vector<P> &p, P q) {  // 1 dentro, 0 na borda, -1 fora
    bool in = false;
    for (size_t i = 0; i < p.size(); i++) {
        P a = p[i], b = p[(i + 1) % p.size()];
        if (no_segmento(a, b, q)) return 0;
        if (a.y > b.y) swap(a, b);  // raio horizontal para a direita
        if (a.y <= q.y && q.y < b.y && lado(a, b, q) > 0) in = !in;
    }
    return in ? 1 : -1;
}

// Pick: area2 = 2 * internos + borda - 2, com borda = soma dos mdc(|dx|, |dy|)
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<P> p = {{0, 0}, {6, 0}, {6, 4}, {3, 1}, {0, 4}};
    CHECA(area2(p) == 30);
    int in = 0, bo = 0;
    for (ll x = -1; x < 8; x++)
        for (ll y = -1; y < 6; y++) {
            int d = dentro(p, {x, y});
            in += d == 1;
            bo += d == 0;
        }
    ll b = 0;
    for (size_t i = 0; i < p.size(); i++) {
        P d = p[(i + 1) % 5] - p[i];
        b += gcd(abs(d.x), abs(d.y));
    }
    CHECA(bo == b && area2(p) == 2 * in + bo - 2);
    CHECA(dentro(p, {3, 2}) == -1 && dentro(p, {3, 1}) == 0 && dentro(p, {1, 1}) == 1);
}
#endif
