// DFS e componentes conexas
// custo: O(n + m)
// uso: Contar grupos, flood fill, base de quase tudo em grafos.
// cuidado: Caminho com 10⁵ ou mais vértices pode estourar a pilha: use a versão iterativa.
#include "../base.h"

// >>>
vector<vector<int>> G;
vector<int> comp;  // comp[u] = id da componente (-1 = não visto)
void dfs(int u, int c) {
    comp[u] = c;
    for (int v : G[u])
        if (comp[v] == -1) dfs(v, c);
}

int componentes() {
    int n = G.size(), c = 0;
    comp.assign(n, -1);
    for (int u = 0; u < n; u++)
        if (comp[u] == -1) dfs(u, c++);  // cada DFS nova = uma componente
    return c;
}

void dfs_iter(int s, vector<bool> &vis) {  // sem recursão (grafos com 10^6 vértices)
    stack<int> st; st.push(s);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (vis[u]) continue;  // pode ter sido empilhado 2x
        vis[u] = true;
        for (int v : G[u]) if (!vis[v]) st.push(v);
    }
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 100; t++) {
        int n = 9;
        G.assign(n, {});
        vector<int> c(n);
        iota(c.begin(), c.end(), 0);
        for (int m = 0; m < 6; m++) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            G[a].push_back(b);
            G[b].push_back(a);
            int x = c[a], y = c[b];
            for (int& z : c)
                if (z == x)
                    z = y;
        }
        CHECA(componentes() == (int)set<int>(c.begin(), c.end()).size());
        vector<bool> v(n, false);
        dfs_iter(0, v);
        for (int i = 0; i < n; i++) {
            CHECA(v[i] == (c[i] == c[0]));
            CHECA((comp[i] == comp[0]) == (c[i] == c[0]));
        }
    }
}
#endif
