// Funções e referência
// custo: O(1)
// uso: Passar vetor sem copiar, alterar o original e devolver dois valores.
// cuidado: vector<int> v sem & copia o vetor inteiro a cada chamada.
#include "../base.h"

// >>>
void dobra(int &x) { x *= 2; }   // altera o original
ll soma(const vector<int> &v) {  // não copia o vetor (rápido) e não altera
    ll s = 0;
    for (int x : v) s += x;
    return s;
}

int area(int l, int a = 1) { return l * a; }    // valor padrão: area(5) == 5
double area(double r) { return M_PI * r * r; }  // sobrecarga: mesmo nome, outro tipo
pair<int, int> divmod(int a, int b) { return {a / b, a % b}; }  // devolver 2 valores
// uso: auto [q, r] = divmod(17, 5);   // "structured binding" (C++17): q = 3, r = 2
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int x = 4;
    dobra(x);
    CHECA(x == 8);
    CHECA(soma({1, 2, 3}) == 6 && area(5) == 5 && area(5, 3) == 15 &&
          fabs(area(1.0) - M_PI) < 1e-12);
    auto [q, r] = divmod(17, 5);
    CHECA(q == 3 && r == 2);
}
#endif
