// Multiplicação de polinômios (NTT)
// custo: O(n log n)
// uso: Convolução: quantos pares somam cada valor.
// cuidado: Coeficientes negativos: some P antes. Resultado acima de P não volta.
#include "../base.h"

// >>>
const ll P = 998244353;                   // primo com raiz primitiva 3
ll potp(ll b, ll e) {
    ll r = 1;
    for (b %= P; e; e >>= 1, b = b * b % P)
        if (e & 1) r = r * b % P;
    return r;
}
void ntt(vector<ll> &a, bool volta) {     // tamanho potência de 2
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {  // reordena por bits invertidos
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll w = potp(3, (P - 1) / len);
        if (volta) w = potp(w, P - 2);
        for (int i = 0; i < n; i += len) {
            ll x = 1;
            for (int k = 0; k < len / 2; k++, x = x * w % P) {
                ll u = a[i + k], v = a[i + k + len / 2] * x % P;
                a[i + k] = u + v < P ? u + v : u + v - P;
                a[i + k + len / 2] = u - v >= 0 ? u - v : u - v + P;
            }
        }
    }
    if (volta) { ll iv = potp(n, P - 2); for (ll &x : a) x = x * iv % P; }
}

vector<ll> multiplica(vector<ll> a, vector<ll> b) {  // coeficientes módulo P
    if (a.empty() || b.empty()) return {};
    size_t n = 1, tam = a.size() + b.size() - 1;
    while (n < tam) n <<= 1;
    a.resize(n); b.resize(n);
    ntt(a, false); ntt(b, false);
    for (size_t i = 0; i < n; i++) a[i] = a[i] * b[i] % P;
    ntt(a, true);
    a.resize(tam);
    return a;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 60; t++) {
        vector<ll> a((int)sorteia(1, 40)), b((int)sorteia(1, 40));
        for (ll& x : a)
            x = sorteia(0, P - 1);
        for (ll& x : b)
            x = sorteia(0, P - 1);
        vector<ll> c(a.size() + b.size() - 1, 0);
        for (size_t i = 0; i < a.size(); i++)
            for (size_t j = 0; j < b.size(); j++)
                c[i + j] = (c[i + j] + a[i] * b[j]) % P;
        CHECA(multiplica(a, b) == c);
    }
}
#endif
