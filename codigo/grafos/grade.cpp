// Grade como grafo
// custo: O(1)
// uso: Labirinto, mapa, matriz de células.
#include "../base.h"
#pragma GCC diagnostic ignored "-Wunused-variable"

// >>>
struct Aresta {
    int u, v; ll w;
    bool operator<(const Aresta &o) const { return w < o.w; }  // para sort (Kruskal)
};

// grade: célula (r, c) é vértice; vizinhos são as 4 direções (ou 8)
const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};  // cima, baixo, esq, dir
// 8 direções: dr = {-1,-1,-1,0,0,1,1,1}, dc = {-1,0,1,-1,1,-1,0,1}
bool dentro(int r, int c, int R, int C) { return r >= 0 && r < R && c >= 0 && c < C; }
int id(int r, int c, int C) { return r * C + c; }      // (r, c) -> número do vértice
// uso: for (int k = 0; k < 4; k++) { int nr = r + dr[k], nc = c + dc[k];
//          if (dentro(nr, nc, R, C) && grade[nr][nc] != '#') ... }
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(dentro(0, 2, 1, 3) && !dentro(1, 0, 1, 3) && id(2, 1, 5) == 11 &&
          Aresta{0, 1, 2} < Aresta{0, 1, 3});
}
#endif
