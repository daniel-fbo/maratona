// Karatsuba
// custo: O(n^1,585)
// uso: Produto de polinômios ou números grandes sem FFT.
#include "../base.h"

// >>>
typedef vector<ll> poly;
poly ingenuo(const poly &a, const poly &b) {
    poly r(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++) r[i + j] += a[i] * b[j];
    return r;
}

poly karatsuba(const poly &a, const poly &b) {              // a e b do MESMO tamanho n
    int n = a.size();
    if (n <= 32) return ingenuo(a, b);                      // base: abaixo disso o n² ganha
    int m = n / 2;
    poly a0(a.begin(), a.begin() + m), a1(a.begin() + m, a.end());  // a = a0 + a1*x^m
    poly b0(b.begin(), b.begin() + m), b1(b.begin() + m, b.end());
    poly z0 = karatsuba(a0, b0);                            // baixa*baixa
    poly z2 = karatsuba(a1, b1);                            // alta*alta
    poly sa = a1, sb = b1;                                  // (a0+a1) e (b0+b1)
    for (int i = 0; i < m; i++) sa[i] += a0[i], sb[i] += b0[i];
    poly z1 = karatsuba(sa, sb);                            // a única multiplicação "extra"
    for (size_t i = 0; i < z0.size(); i++) z1[i] -= z0[i];  // z1 = a0b1 + a1b0
    for (size_t i = 0; i < z2.size(); i++) z1[i] -= z2[i];
    poly r(2 * n - 1, 0);
    for (size_t i = 0; i < z0.size(); i++) r[i] += z0[i];
    for (size_t i = 0; i < z1.size(); i++) r[i + m] += z1[i];
    for (size_t i = 0; i < z2.size(); i++) r[i + 2 * m] += z2[i];
    return r;
}

// inteiros grandes: dígitos ao contrário (unidade em [0]), iguala tamanhos com zeros,
// multiplica e faz: for i: r[i+1] += r[i] / 10; r[i] %= 10;
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 31, 33, 100, 257}) {
        poly a(n), b(n);
        for (auto& x : a)
            x = sorteia(-9, 9);
        for (auto& x : b)
            x = sorteia(-9, 9);
        CHECA(karatsuba(a, b) == ingenuo(a, b));
    }
}
#endif
