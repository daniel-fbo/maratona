// Suffix array e LCP
// custo: O(n log n)
// uso: Substrings distintas, repetidas ou comuns.
#include "../base.h"

// >>>
vector<int> suffix_array(string s) {
    s += char(0);                                // sentinela menor que tudo
    int n = s.size(), cls = 256;
    vector<int> p(n), c(n), cnt(max(256, n), 0);
    for (char ch : s) cnt[(unsigned char)ch]++;  // rodada 0: ordena por 1 caractere
    for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
    for (int i = 0; i < n; i++) p[--cnt[(unsigned char)s[i]]] = i;
    c[p[0]] = 0; cls = 1;
    for (int i = 1; i < n; i++) { if (s[p[i]] != s[p[i - 1]]) cls++; c[p[i]] = cls - 1; }
    vector<int> pn(n), cn(n);
    for (int h = 0; (1 << h) < n; h++) {  // de 2^h para 2^(h+1)
        for (int i = 0; i < n; i++) {     // já em ordem pela 2ª metade
            pn[i] = p[i] - (1 << h);
            if (pn[i] < 0) pn[i] += n;
        }
        fill(cnt.begin(), cnt.begin() + cls, 0);
        for (int i = 0; i < n; i++) cnt[c[pn[i]]]++;  // counting sort estável pela 1ª metade
        for (int i = 1; i < cls; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) p[--cnt[c[pn[i]]]] = pn[i];
        cn[p[0]] = 0; cls = 1;
        for (int i = 1; i < n; i++) {  // novas classes: pares (1ª metade, 2ª metade)
            pair<int, int> a = {c[p[i]], c[(p[i] + (1 << h)) % n]};
            pair<int, int> b = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % n]};
            if (a != b) cls++;
            cn[p[i]] = cls - 1;
        }
        c.swap(cn);
    }
    p.erase(p.begin());  // remove o sufixo da sentinela
    return p;
}

vector<int> kasai(const string &s, const vector<int> &sa) {  // lcp[i] = LCP(sa[i], sa[i+1])
    int n = s.size(), k = 0;
    vector<int> rk(n), lcp(max(n - 1, 0));
    for (int i = 0; i < n; i++) rk[sa[i]] = i;
    for (int i = 0; i < n; i++) {  // na ordem do TEXTO: k cai no máximo 1 por passo
        if (rk[i] == n - 1) { k = 0; continue; }
        int j = sa[rk[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[rk[i]] = k;
        if (k) k--;
    }
    return lcp;
}

ll substrings_distintas(const string &s) {  // n(n+1)/2 - soma do LCP
    auto sa = suffix_array(s);
    auto lcp = kasai(s, sa);
    ll n = s.size(), r = n * (n + 1) / 2;
    for (int x : lcp) r -= x;
    return r;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        string a = teste::texto((int)sorteia(1, 18), 2);
        int n = a.size();
        vector<int> o(n);
        iota(o.begin(), o.end(), 0);
        sort(o.begin(), o.end(), [&](int i, int j) { return a.substr(i) < a.substr(j); });
        auto sa = suffix_array(a);
        CHECA(sa == o);
        auto l = kasai(a, sa);
        for (int i = 0; i + 1 < n; i++) {
            int k = 0;
            while (sa[i] + k < n && sa[i + 1] + k < n && a[sa[i] + k] == a[sa[i + 1] + k])
                k++;
            CHECA(l[i] == k);
        }
        set<string> d;
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++)
                d.insert(a.substr(i, j - i + 1));
        CHECA(substrings_distintas(a) == (ll)d.size());
    }
}
#endif
