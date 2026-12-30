// Ordenar por ângulo sem double
// custo: O(n log n)
// uso: Varredura angular, pontos visíveis a partir de um centro.
#include "../base.h"
#include "ponto.cpp"

// >>>
int metade(P p) { return p.y < 0 || (p.y == 0 && p.x < 0); }  // 0: ângulo em [0, 180)
bool por_angulo(P a, P b) {  // de 0 a 360 graus, a partir do eixo x
    if (metade(a) != metade(b)) return metade(a) < metade(b);
    return cruz(a, b) > 0;
}

// em volta de c: sort(..., [&](P a, P b) { return por_angulo(a - c, b - c); });
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<P> p;
    for (ll x = -3; x <= 3; x++)
        for (ll y = -3; y <= 3; y++)
            if (x || y)
                p.push_back({x, y});
    shuffle(p.begin(), p.end(), teste::gerador);
    sort(p.begin(), p.end(), por_angulo);
    auto g = [](P a) {
        double t = atan2((double)a.y, (double)a.x);
        return t < -1e-12 ? t + 2 * M_PI : t;
    };
    for (size_t i = 1; i < p.size(); i++)
        CHECA(g(p[i - 1]) <= g(p[i]) + 1e-9);
}
#endif
