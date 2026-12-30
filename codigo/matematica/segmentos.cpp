// Interseção de segmentos
// custo: O(1)
// uso: Dois segmentos se tocam? Ponto está no segmento?
#include "../base.h"
#include "ponto.cpp"

// >>>
bool no_segmento(P a, P b, P p) {  // p entre a e b, pontas incluídas
    return lado(a, b, p) == 0 && escalar(a - p, b - p) <= 0;
}

bool cruzam(P a, P b, P c, P d) {  // tocar na ponta também conta
    if (no_segmento(a, b, c) || no_segmento(a, b, d)) return true;
    if (no_segmento(c, d, a) || no_segmento(c, d, b)) return true;
    return lado(a, b, c) * lado(a, b, d) < 0 && lado(c, d, a) * lado(c, d, b) < 0;
}

double dist_segmento(P a, P b, P p) {  // distância de p ao segmento ab
    if (a == b || escalar(b - a, p - a) <= 0) return sqrt((double)d2(a, p));
    if (escalar(a - b, p - b) <= 0) return sqrt((double)d2(b, p));
    return fabs((double)cruz(b - a, p - a)) / sqrt((double)d2(a, b));
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(
        cruzam({0, 0}, {4, 4}, {0, 4}, {4, 0}) && !cruzam({0, 0}, {1, 1}, {2, 2}, {3, 3}) &&
        cruzam({0, 0}, {2, 2}, {2, 2}, {5, 0}) && cruzam({0, 0}, {5, 0}, {2, 0}, {9, 0}) &&
        !cruzam({0, 0}, {4, 0}, {1, 1}, {1, 5}));
    CHECA(dist_segmento({0, 0}, {4, 0}, {2, 3}) == 3 &&
          dist_segmento({0, 0}, {4, 0}, {7, 4}) == 5 &&
          dist_segmento({1, 1}, {1, 1}, {4, 5}) == 5);
    for (int t = 0; t < 3000; t++) {
        P p[4];
        for (P& q : p)
            q = {sorteia(0, 4), sorteia(0, 4)};
        bool z = false;
        ll dx = p[1].x - p[0].x, dy = p[1].y - p[0].y, ex = p[3].x - p[2].x,
           ey = p[3].y - p[2].y, den = dx * ey - dy * ex;
        if (den) {
            ll s = (p[2].x - p[0].x) * ey - (p[2].y - p[0].y) * ex,
               u = (p[2].x - p[0].x) * dy - (p[2].y - p[0].y) * dx;
            if (den < 0)
                s = -s, u = -u, den = -den;
            z = s >= 0 && s <= den && u >= 0 && u <= den;
        } else
            z = no_segmento(p[0], p[1], p[2]) || no_segmento(p[0], p[1], p[3]) ||
                no_segmento(p[2], p[3], p[0]) || no_segmento(p[2], p[3], p[1]);
        CHECA(cruzam(p[0], p[1], p[2], p[3]) == z);
    }
}
#endif
