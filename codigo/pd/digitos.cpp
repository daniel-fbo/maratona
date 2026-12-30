// PD de dígitos
// custo: O(dígitos * estados * 10)
// uso: Quantos números até N têm uma propriedade dos dígitos.
#include "../base.h"

// >>>
struct Digitos {  // quantos em [0, N] têm soma de dígitos == S
    string s;
    int S;
    ll memo[20][181];
    ll f(int i, int soma, bool preso) {  // preso: o prefixo ainda é igual ao de N
        if (soma > S) return 0;
        if (i == (int)s.size()) return soma == S;
        ll &m = memo[i][soma];
        if (!preso && m != -1) return m;  // só memoriza o estado livre
        ll r = 0;
        int lim = preso ? s[i] - '0' : 9;
        for (int d = 0; d <= lim; d++) r += f(i + 1, soma + d, preso && d == lim);
        if (!preso) m = r;
        return r;
    }
    ll conta(ll N, int alvo) {
        if (N < 0) return 0;
        s = to_string(N); S = alvo;
        memset(memo, -1, sizeof memo);
        return f(0, 0, true);
    }
};

// em [a, b]: conta(b) - conta(a - 1)
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Digitos d;
    for (int S : {0, 1, 7, 15}) {
        ll c = 0;
        for (int n = 0; n <= 3000; n++) {
            int s = 0;
            for (int x = n; x; x /= 10)
                s += x % 10;
            c += s == S;
            if (n % 37 == 0)
                CHECA(d.conta(n, S) == c);
        }
    }
    CHECA(d.conta(999999999999999999LL, 1) == 18);
}
#endif
