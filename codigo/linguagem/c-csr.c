// Grafo compacto (CSR)
// custo: O(n + m)
// uso: Todas as arestas conhecidas antes; a lista de adjacência mais rápida.
#include "../base.h"

// >>>
typedef struct { int n, *ini, *adj; } grafo;

grafo csr_monta(int n, int m, const int *eu, const int *ev) {  // arestas u->v
    grafo g; g.n = n;
    g.ini = calloc(n + 1, sizeof(int));
    g.adj = malloc((m ? m : 1) * sizeof(int));
    for (int i = 0; i < m; i++) g.ini[eu[i] + 1]++;        // conta grau (deslocado em 1)
    for (int u = 0; u < n; u++) g.ini[u + 1] += g.ini[u];  // prefixo: início de cada lista
    int *pos = malloc((n + 1) * sizeof(int));
    memcpy(pos, g.ini, (n + 1) * sizeof(int));             // cursor de escrita por vértice
    for (int i = 0; i < m; i++) g.adj[pos[eu[i]]++] = ev[i];  // coloca v na lista de u
    free(pos);
    return g;
}

// percorrer: for (int k = g.ini[u]; k < g.ini[u + 1]; k++) { int v = g.adj[k]; ... }
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int u[] = {0, 0, 2, 1}, v[] = {1, 2, 0, 2};
    grafo g = csr_monta(3, 4, u, v);
    CHECA(g.ini[1] == 2 && g.adj[0] == 1 && g.adj[1] == 2 && g.adj[g.ini[2]] == 0 &&
          g.ini[3] == 4);
    free(g.ini);
    free(g.adj);
}
#endif
