// __int128 e inteiros gigantes
// custo: O(n) por operação
// uso: Produto de dois long long, ou resposta com centenas de dígitos.
#include "../base.h"

// >>>
string texto(__int128 x) {  // cout não imprime __int128
    if (x < 0) return "-" + texto(-x);
    string s;
    do { s += char('0' + (int)(x % 10)); x /= 10; } while (x);
    reverse(s.begin(), s.end());
    return s;
}

// número grande: dígitos em base 10⁹, do menos para o mais significativo
typedef vector<uint32_t> Grande;
const uint32_t BASE = 1000000000;
Grande soma(const Grande &a, const Grande &b) {
    Grande r;
    uint64_t vai = 0;
    for (size_t i = 0; i < max(a.size(), b.size()) || vai; i++) {
        if (i < a.size()) vai += a[i];
        if (i < b.size()) vai += b[i];
        r.push_back(vai % BASE); vai /= BASE;
    }
    return r;
}

Grande vezes(const Grande &a, uint32_t k) {  // grande * int
    Grande r;
    uint64_t vai = 0;
    for (size_t i = 0; i < a.size() || vai; i++) {
        if (i < a.size()) vai += (uint64_t)a[i] * k;
        r.push_back(vai % BASE); vai /= BASE;
    }
    return r;
}

string texto(const Grande &a) {
    if (a.empty()) return "0";
    string s = to_string(a.back());
    for (int i = (int)a.size() - 2; i >= 0; i--) {
        string p = to_string(a[i]);
        s += string(9 - p.size(), '0') + p;  // completa com zeros
    }
    return s;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(texto((__int128)4000000000000000000LL * 4) == "16000000000000000000" &&
          texto((__int128)-7) == "-7");
    Grande f = {1};
    for (int i = 2; i <= 30; i++)
        f = vezes(f, i);
    CHECA(texto(f) == "265252859812191058636308480000000");
    Grande a = {1}, b = {1};
    for (int i = 3; i <= 200; i++) {
        Grande c = soma(a, b);
        a = b;
        b = c;
    }
    CHECA(texto(b) == "280571172992510140037611932413038677189525");
}
#endif
