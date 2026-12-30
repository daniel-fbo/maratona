// Ponto, produto vetorial e orientação
// custo: O(1)
// uso: Base de toda questão de geometria.
// cuidado: Com coordenadas até 10⁹, o produto chega perto de 8 * 10¹⁸: no limite do long long.
#include "../base.h"

// >>>
struct P {
    ll x, y;
    P operator+(P o) const { return {x + o.x, y + o.y}; }
    P operator-(P o) const { return {x - o.x, y - o.y}; }
    bool operator<(P o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(P o) const { return x == o.x && y == o.y; }
};

ll cruz(P a, P b) { return a.x * b.y - a.y * b.x; }  // área com sinal do paralelogramo
ll escalar(P a, P b) { return a.x * b.x + a.y * b.y; }  // > 0: ângulo agudo; 0: reto
ll d2(P a, P b) { return escalar(b - a, b - a); }
int lado(P a, P b, P c) {                   // 1: c à esquerda de a->b; -1: direita; 0: alinhado
    ll z = cruz(b - a, c - a);
    return (z > 0) - (z < 0);
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    P a{0, 0}, b{4, 0};
    CHECA(lado(a, b, {1, 1}) == 1 && lado(a, b, {1, -1}) == -1 && lado(a, b, {9, 0}) == 0);
    CHECA(d2(a, {3, 4}) == 25 && escalar({1, 0}, {0, 5}) == 0 && a + b == b && b - b == a &&
          a < b);
}
#endif
