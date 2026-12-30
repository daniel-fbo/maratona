// Radix sort
// custo: O(d * (n + b))
// uso: Mais de 10⁶ inteiros, quando o sort fica no limite.
#include "../base.h"

// >>>
void radix(vector<int> &v) {
    int n = v.size();
    vector<unsigned> a(n), b(n);
    for (int i = 0; i < n; i++) a[i] = (unsigned)v[i] ^ 0x80000000u;  // vira o bit de sinal:
    for (int sh = 0; sh < 32; sh += 8) {                   // negativos passam a vir antes
        int c[257] = {0};
        for (unsigned x : a) c[((x >> sh) & 255) + 1]++;   // conta o byte atual
        for (int i = 0; i < 256; i++) c[i + 1] += c[i];    // posição inicial de cada byte
        for (unsigned x : a) b[c[(x >> sh) & 255]++] = x;  // distribui (estável)
        swap(a, b);
    }
    for (int i = 0; i < n; i++) v[i] = (int)(a[i] ^ 0x80000000u);  // desfaz
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        radix(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
