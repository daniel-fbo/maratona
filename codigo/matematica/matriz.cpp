// Exponenciação de matriz
// custo: O(k³ log n)
// uso: Recorrência linear com n até 10¹⁸; caminhos de tamanho n.
#include "../base.h"

// >>>
typedef vector<vector<ll>> M2;
const ll MODP = 1e9 + 7;
M2 mulm(const M2 &A, const M2 &B) {
    int n = A.size(); M2 C(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            for (int j = 0; j < n; j++) C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MODP;
    return C;
}

M2 potm(M2 B, ll e) {
    int n = B.size(); M2 R(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) R[i][i] = 1;  // identidade
    while (e) {
        if (e & 1) R = mulm(R, B);            // bit ligado: multiplica
        B = mulm(B, B);                       // quadrado
        e >>= 1;
    }
    return R;
}

ll fib_mod(ll n) { return potm({{1, 1}, {1, 0}}, n)[0][1]; }  // [[1,1],[1,0]]^n
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    ll a = 0, b = 1;
    for (int i = 0; i < 80; i++) {
        CHECA(fib_mod(i) == a);
        ll c = (a + b) % MODP;
        a = b;
        b = c;
    }
}
#endif
