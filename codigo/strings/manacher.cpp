// Palíndromos em O(n) (Manacher)
// custo: O(n)
// uso: Maior substring palíndroma; contar palíndromos.
#include "../base.h"

// >>>
// impar[i] = raio com centro em i (inclui o centro); par[i] = raio com centro entre i-1 e i
void manacher(const string &s, vector<int> &impar, vector<int> &par) {
    int n = s.size();
    impar.assign(n, 0); par.assign(n, 0);
    for (int z = 0; z < 2; z++) {  // z = 0: ímpar; z = 1: par
        auto &d = z ? par : impar;
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = i > r ? 1 - z : min(d[l + r - i + z], r - i + 1);  // espelho
            while (i - k - z >= 0 && i + k < n && s[i - k - z] == s[i + k]) k++;
            d[i] = k;
            if (i + k - 1 > r) { l = i - k + 1 - z; r = i + k - 1; }
        }
    }
}

string maior_palindromo(const string &s) {
    vector<int> a, b;
    manacher(s, a, b);
    int ini = 0, tam = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (2 * a[i] - 1 > tam) { tam = 2 * a[i] - 1; ini = i - a[i] + 1; }
        if (2 * b[i] > tam) { tam = 2 * b[i]; ini = i - b[i]; }
    }
    return s.substr(ini, tam);  // nº de palíndromos = soma de todos os raios
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        string s = teste::texto((int)sorteia(1, 16), 2);
        vector<int> a, b;
        manacher(s, a, b);
        int n = s.size(), m = 0, c = 0;
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++) {
                string u = s.substr(i, j - i + 1);
                if (u == string(u.rbegin(), u.rend()))
                    m = max(m, j - i + 1), c++;
            }
        CHECA(accumulate(a.begin(), a.end(), 0) + accumulate(b.begin(), b.end(), 0) == c);
        string p = maior_palindromo(s);
        CHECA((int)p.size() == m && p == string(p.rbegin(), p.rend()) &&
              s.find(p) != string::npos);
    }
}
#endif
