// Soma sobre subconjuntos (SOS)
// custo: O(n * 2^n)
// uso: Para cada máscara, somar f de todas as submáscaras.
#include "../base.h"

// >>>
// ao sair, f[m] = soma dos f originais de toda submáscara de m
void soma_submascaras(vector<ll> &f, int n) {
    for (int i = 0; i < n; i++)
        for (int m = 0; m < (1 << n); m++)
            if (m >> i & 1) f[m] += f[m ^ (1 << i)];
}

// supermáscaras: troque a condição por !(m >> i & 1) e some f[m | (1 << i)]
// desfazer: os mesmos laços com -= no lugar de +=
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int n = 8;
    vector<ll> f(1 << n);
    for (auto& x : f)
        x = sorteia(-9, 9);
    auto g = f;
    soma_submascaras(g, n);
    for (int m = 0; m < (1 << n); m++) {
        ll s = f[0];
        for (int b = m; b; b = (b - 1) & m)
            s += f[b];
        CHECA(s == g[m]);
    }
}
#endif
