// A*
// custo: no máximo o do Dijkstra
// uso: Uma origem e um alvo, com boa estimativa da distância.
// cuidado: A estimativa não pode passar do custo real, senão o caminho pode não ser ótimo.
#include "../base.h"

// >>>
int astar(const vector<string> &grid, pair<int, int> s, pair<int, int> t) {  // -1 se impossível
    int R = grid.size(), C = grid[0].size();
    auto h = [&](int r, int c) { return abs(r - t.first) + abs(c - t.second); };  // Manhattan
    vector<vector<int>> g(R, vector<int>(C, INT_MAX));  // g = custo real desde s
    // (f, r, c)
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
    g[s.first][s.second] = 0;
    pq.push({h(s.first, s.second), s.first, s.second});
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!pq.empty()) {
        auto [f, r, c] = pq.top(); pq.pop();
        if (make_pair(r, c) == t) return g[r][c];  // alvo saiu da fila: ótimo
        if (f > g[r][c] + h(r, c)) continue;       // entrada velha
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C || grid[nr][nc] == '#') continue;
            if (g[r][c] + 1 < g[nr][nc]) {
                g[nr][nc] = g[r][c] + 1;
                pq.push({g[nr][nc] + h(nr, nc), nr, nc});  // prioridade = g + h
            }
        }
    }
    return -1;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int R = 6, C = 7;
        vector<string> a(R, string(C, '.'));
        for (auto& l : a)
            for (char& c : l)
                if (!sorteia(0, 3))
                    c = '#';
        a[0][0] = a[R - 1][C - 1] = '.';
        vector<vector<int>> d(R, vector<int>(C, -1));
        queue<pair<int, int>> q;
        d[0][0] = 0;
        q.push({0, 0});
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (auto [x, y] : {pair{r + 1, c}, {r - 1, c}, {r, c + 1}, {r, c - 1}})
                if (x >= 0 && y >= 0 && x < R && y < C && a[x][y] == '.' && d[x][y] < 0)
                    d[x][y] = d[r][c] + 1, q.push({x, y});
        }
        CHECA(astar(a, {0, 0}, {R - 1, C - 1}) == d[R - 1][C - 1]);
    }
}
#endif
