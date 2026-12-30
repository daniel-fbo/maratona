// struct com operadores
// custo: O(1)
// uso: Usar um tipo seu em sort, set, map e cout.
#include "../base.h"

// >>>
struct Ponto {
    ll x, y;                                   // campos (membros)
    Ponto(ll x = 0, ll y = 0) : x(x), y(y) {}  // construtor com lista de inicialização
    ll dist2(const Ponto &o) const {           // const no fim: não altera o objeto
        return (x - o.x) * (x - o.x) + (y - o.y) * (y - o.y);
    }
    Ponto operator+(const Ponto &o) const { return Ponto(x + o.x, y + o.y); }  // p + q
    bool operator<(const Ponto &o) const {  // permite sort(), set<Ponto>, map<Ponto,...>
        return x != o.x ? x < o.x : y < o.y;
    }
    bool operator==(const Ponto &o) const { return x == o.x && y == o.y; }
};

ostream &operator<<(ostream &os, const Ponto &p) {  // permite cout << p
    return os << "(" << p.x << ", " << p.y << ")";
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<Ponto> v = {{2, 1}, {1, 5}, {1, 2}};
    sort(v.begin(), v.end());
    ostringstream os;
    os << v[0] + v[2];
    CHECA(os.str() == "(3, 3)" && v[0].dist2(v[1]) == 9 && v[0] == Ponto(1, 2) &&
          set<Ponto>(v.begin(), v.end()).size() == 3);
}
#endif
