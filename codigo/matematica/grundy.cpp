// Nim e números de Grundy
// custo: O(estados * jogadas)
// uso: Dois jogadores, quem não joga perde.
#include "../base.h"

// >>>
int mex(const vector<int> &v) {  // menor inteiro >= 0 que não aparece
    vector<bool> tem(v.size() + 1, false);
    for (int x : v) if (x < (int)tem.size()) tem[x] = true;
    int m = 0;
    while (tem[m]) m++;
    return m;
}

// pilha de n pedras, tirando uma quantidade de 'jogadas' por vez
vector<int> grundy(int n, const vector<int> &jogadas) {
    vector<int> g(n + 1, 0);  // g = 0: quem joga perde
    for (int i = 1; i <= n; i++) {
        vector<int> alc;
        for (int j : jogadas) if (j <= i) alc.push_back(g[i - j]);
        g[i] = mex(alc);
    }
    return g;
}

// várias pilhas independentes: o primeiro ganha se o XOR dos Grundy for diferente de 0
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<int> j = {1, 3, 4};
    auto g = grundy(8, j);
    map<vector<int>, bool> memo;
    function<bool(vector<int>)> ganha = [&](vector<int> p) {
        sort(p.begin(), p.end());
        if (memo.count(p))
            return memo[p];
        bool r = false;
        for (size_t i = 0; i < p.size(); i++)
            for (int k : j)
                if (k <= p[i]) {
                    auto q = p;
                    q[i] -= k;
                    r |= !ganha(q);
                }
        return memo[p] = r;
    };
    for (int a = 0; a <= 8; a++)
        for (int b = 0; b <= 8; b++)
            for (int c = 0; c <= 8; c++)
                CHECA(ganha({a, b, c}) == ((g[a] ^ g[b] ^ g[c]) != 0));
}
#endif
