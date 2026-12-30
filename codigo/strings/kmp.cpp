// KMP
// custo: O(n + m)
// uso: Achar um padrão; bordas e período de uma string.
#include "../base.h"

// >>>
vector<int> prefixo(const string &s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int k = pi[i - 1];                            // tenta estender a borda anterior
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];  // não deu: cai para a borda da borda
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    return pi;
}

vector<int> ocorrencias(const string &txt, const string &pad) {  // KMP via "pad#txt"
    string s = pad + '\1' + txt;  // separador que não aparece em nenhum
    vector<int> pi = prefixo(s), r;
    int m = pad.size();
    for (int i = m + 1; i < (int)s.size(); i++)
        if (pi[i] == m) r.push_back(i - 2 * m);  // borda do tamanho do padrão = ocorrência
    return r;
}

// período mínimo de s: p = n - pi[n - 1]; s é repetição de s[0..p) se n % p == 0
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        string a = teste::texto((int)sorteia(1, 30), 2),
               b = teste::texto((int)sorteia(1, 4), 2);
        vector<int> r;
        for (size_t p = a.find(b); p != string::npos; p = a.find(b, p + 1))
            r.push_back((int)p);
        CHECA(ocorrencias(a, b) == r);
    }
    CHECA(prefixo("aabaaab") == vector<int>({0, 1, 0, 1, 2, 2, 3}));
}
#endif
