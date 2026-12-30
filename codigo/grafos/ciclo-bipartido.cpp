// Ciclo dirigido e bipartição
// custo: O(n + m)
// uso: Dependência circular; dividir em dois times sem conflito.
#include "../base.h"

// >>>
vector<int> cor;                       // 0 branco, 1 cinza, 2 preto
bool tem_ciclo_dfs(const vector<vector<int>> &g, int u) {
    cor[u] = 1;                        // entrou na pilha
    for (int v : g[u]) {
        if (cor[v] == 1) return true;  // volta para alguém na pilha: ciclo
        if (cor[v] == 0 && tem_ciclo_dfs(g, v)) return true;
    }
    cor[u] = 2;  // saiu da pilha
    return false;
}

bool tem_ciclo(const vector<vector<int>> &g) {
    cor.assign(g.size(), 0);
    for (int u = 0; u < (int)g.size(); u++)
        if (cor[u] == 0 && tem_ciclo_dfs(g, u)) return true;
    return false;
}

bool bipartido(const vector<vector<int>> &g, vector<int> &lado) {
    int n = g.size();
    lado.assign(n, -1);
    for (int s = 0; s < n; s++) {  // cada componente
        if (lado[s] != -1) continue;
        lado[s] = 0;
        queue<int> q; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                if (lado[v] == -1) { lado[v] = lado[u] ^ 1; q.push(v); }  // cor oposta
                else if (lado[v] == lado[u]) return false;  // vizinhos iguais: ciclo ímpar
            }
        }
    }
    return true;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    auto sorteado = [](int n, int m, bool dirigido) {
        vector<vector<int>> g(n);
        while (m--) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            if (a == b)
                continue;
            g[a].push_back(b);
            if (!dirigido)
                g[b].push_back(a);
        }
        return g;
    };
    auto alcanca = [](const vector<vector<int>>& g) {
        int n = g.size();
        vector<vector<bool>> r(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) {
            r[i][i] = true;
            for (int v : g[i])
                r[i][v] = true;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (r[i][k] && r[k][j])
                        r[i][j] = true;
        return r;
    };

    for (int t = 0; t < 200; t++) {
        auto g = sorteado(6, 6, true);
        auto r = alcanca(g);
        bool c = false;
        for (int u = 0; u < 6; u++)
            for (int v : g[u])
                c |= r[v][u];
        CHECA(tem_ciclo(g) == c);
        auto h = sorteado(6, 6, false);
        bool b = false;
        vector<int> lado;
        for (int m = 0; m < 64; m++) {
            bool ok = true;
            for (int u = 0; u < 6; u++)
                for (int v : h[u])
                    ok &= ((m >> u ^ m >> v) & 1);
            b |= ok;
        }
        CHECA(bipartido(h, lado) == b);
    }
}
#endif
