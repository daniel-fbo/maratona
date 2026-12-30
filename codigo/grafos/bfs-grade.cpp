// BFS em grade com várias origens
// custo: O(linhas * colunas)
// uso: Distância de cada célula até a origem mais próxima.
#include "../base.h"

// >>>
vector<vector<int>> bfs_grade(const vector<string> &a, char origem) {  // '#' é parede
    int R = a.size(), C = a[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));
    queue<pair<int, int>> q;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (a[r][c] == origem) { dist[r][c] = 0; q.push({r, c}); }  // todas com 0
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int x = r + dr[k], y = c + dc[k];
            if (x < 0 || x >= R || y < 0 || y >= C) continue;  // testa ANTES de ler
            if (a[x][y] == '#' || dist[x][y] != -1) continue;
            dist[x][y] = dist[r][c] + 1;
            q.push({x, y});
        }
    }
    return dist;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    auto d = bfs_grade({"F..#.", ".#.#.", "...#F"}, 'F');
    CHECA(d[0][2] == 2 && d[2][2] == 4 && d[0][3] == -1 && d[0][4] == 2 && d[2][4] == 0);
}
#endif
