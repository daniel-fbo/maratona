// Quadtree
// custo: O(log n + k) médio
// uso: Contar pontos num retângulo, com inserção.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct QuadTree {
    static const int CAP = 4;  // pontos por folha antes de dividir
    struct No {                // região [x0,x1) x [y0,y1)
        int x0, y0, x1, y1, total = 0; vector<pair<int, int>> pts; No *f[4] = {};
        No(int a, int b, int c, int d) : x0(a), y0(b), x1(c), y1(d) {}
    };
    No *raiz;
    // plano [0, lado)², lado potência de 2
    QuadTree(int lado) : raiz(new No{0, 0, lado, lado}) {}
    void insere(No *n, int x, int y) {
        n->total++;
        if (!n->f[0]) {  // folha
            n->pts.push_back({x, y});
            // cabe (ou não dá para dividir)
            if ((int)n->pts.size() <= CAP || n->x1 - n->x0 == 1) return;
            int mx = (n->x0 + n->x1) / 2, my = (n->y0 + n->y1) / 2;
            n->f[0] = new No{n->x0, n->y0, mx, my}; n->f[1] = new No{mx, n->y0, n->x1, my};
            n->f[2] = new No{n->x0, my, mx, n->y1}; n->f[3] = new No{mx, my, n->x1, n->y1};
            for (auto [a, b] : n->pts) insere(filho(n, a, b), a, b);  // redistribui
            n->pts.clear();
            return;
        }
        insere(filho(n, x, y), x, y);
    }
    static No *filho(No *n, int x, int y) {  // quadrante que contém (x, y)
        int mx = (n->x0 + n->x1) / 2, my = (n->y0 + n->y1) / 2;
        return n->f[(x >= mx) + 2 * (y >= my)];
    }
    int conta(No *n, int ax, int ay, int bx, int by) const {  // pontos em [ax,bx) x [ay,by)
        // fora
        if (!n || n->total == 0 || bx <= n->x0 || n->x1 <= ax || by <= n->y0 || n->y1 <= ay)
            return 0;
        // dentro: tudo
        if (ax <= n->x0 && n->x1 <= bx && ay <= n->y0 && n->y1 <= by) return n->total;
        if (!n->f[0]) {  // folha parcial: testa ponto a ponto
            int c = 0;
            for (auto [x, y] : n->pts) c += (ax <= x && x < bx && ay <= y && y < by);
            return c;
        }
        int c = 0;
        for (No *ch : n->f) c += conta(ch, ax, ay, bx, by);
        return c;
    }
    void insere(int x, int y) { insere(raiz, x, y); }
    int conta(int ax, int ay, int bx, int by) const { return conta(raiz, ax, ay, bx, by); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    QuadTree q(64);
    vector<pair<int, int>> p;
    for (int t = 0; t < 600; t++) {
        int x = (int)sorteia(0, 63), y = (int)sorteia(0, 63);
        q.insere(x, y);
        p.push_back({x, y});
        int a = (int)sorteia(0, 63), c = (int)sorteia(a, 64), d = (int)sorteia(0, 63),
            e = (int)sorteia(d, 64);
        int b = 0;
        for (auto [u, v] : p)
            b += a <= u && u < c && d <= v && v < e;
        CHECA(q.conta(a, d, c, e) == b);
    }
}
#endif
