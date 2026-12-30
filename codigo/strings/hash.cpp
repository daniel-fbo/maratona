// Hash de string
// custo: O(n) para montar, O(1) por trecho
// uso: Comparar substrings quaisquer em O(1).
#include "../base.h"

// >>>
struct StrHash {
    static const uint64_t MOD = (1ULL << 61) - 1;
    static uint64_t mul(uint64_t a, uint64_t b) {  // a*b mod 2^61-1 sem estourar
        __uint128_t c = (__uint128_t)a * b;
        uint64_t r = (uint64_t)(c & MOD) + (uint64_t)(c >> 61);
        return r >= MOD ? r - MOD : r;
    }
    static uint64_t base() {  // base aleatória: anti-hack
        static mt19937_64 g(chrono::steady_clock::now().time_since_epoch().count());
        static uint64_t B = g() % (MOD - 1000) + 500;
        return B;
    }
    vector<uint64_t> pre, pw;
    StrHash(const string &s) : pre(s.size() + 1, 0), pw(s.size() + 1, 1) {
        for (size_t i = 0; i < s.size(); i++) {
            pre[i + 1] = (mul(pre[i], base()) + (unsigned char)s[i]) % MOD;  // Horner
            pw[i + 1] = mul(pw[i], base());
        }
    }
    uint64_t get(int l, int r) const {  // hash de s[l..r), O(1)
        uint64_t x = pre[r] + MOD - mul(pre[l], pw[r - l]);  // tira a parte antes de l
        return x >= MOD ? x - MOD : x;
    }
};

vector<int> rabin_karp(const string &texto, const string &padrao) {  // posições de ocorrência
    StrHash ht(texto), hp(padrao);
    int n = texto.size(), m = padrao.size();
    vector<int> r;
    for (int i = 0; i + m <= n; i++)
        if (ht.get(i, i + m) == hp.get(0, m)) r.push_back(i);  // compara hashes em O(1)
    return r;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        string a = teste::texto((int)sorteia(1, 30), 2),
               b = teste::texto((int)sorteia(1, 4), 2);
        vector<int> r;
        for (size_t p = a.find(b); p != string::npos; p = a.find(b, p + 1))
            r.push_back((int)p);
        CHECA(rabin_karp(a, b) == r);
    }
}
#endif
