// Pool de nós e forward star
// custo: O(1) por nó
// uso: Muitos nós ou arestas sem pagar malloc por item.
#include "../base.h"

// >>>
#define MAXN 200005
int val[MAXN], prox[MAXN], top = 1;  // nó 0 = NULL; top = próximo nó livre

int novo_no(int x, int nx) {  // "malloc" em O(1)
    val[top] = x; prox[top] = nx;
    return top++;
}

// lista de adjacência estática (muito usada em C):
int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ecnt;  // head[u] = 1ª aresta de u; -1 = nenhuma

void grafo_init(int n) { for (int i = 0; i < n; i++) head[i] = -1; ecnt = 0; }
void add_aresta(int u, int v) {
    to[ecnt] = v;         // destino da aresta ecnt
    nxt[ecnt] = head[u];  // empilha na lista de u
    head[u] = ecnt++;
}

// percorrer vizinhos: for (int e = head[u]; e != -1; e = nxt[e]) { int v = to[e]; ... }
// truque: arestas e e e^1 são ida e volta (útil em fluxo) se adicionadas em par
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    grafo_init(3);
    add_aresta(0, 1);
    add_aresta(0, 2);
    int s = 0;
    for (int e = head[0]; e != -1; e = nxt[e])
        s += to[e];
    int a = novo_no(7, 0), b = novo_no(8, a);
    CHECA(s == 3 && val[prox[b]] == 7 && head[1] == -1);
}
#endif
