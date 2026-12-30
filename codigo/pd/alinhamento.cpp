// Alinhamento, distância de edição e LCS
// custo: O(n * m)
// uso: Transformar uma string em outra; maior subsequência comum.
#include "../base.h"

// >>>
ll alinha(const string &x, const string &y, ll gap, ll mism,
                 string &ax, string &ay) {
    int n = x.size(), m = y.size();
    vector<vector<ll>> dp(n + 1, vector<ll>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i * gap;  // base: só lacunas
    for (int j = 0; j <= m; j++) dp[0][j] = j * gap;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            // casa x_i com y_j
            dp[i][j] = min({dp[i - 1][j - 1] + (x[i - 1] == y[j - 1] ? 0 : mism),
                            dp[i - 1][j] + gap,    // x_i com lacuna
                            dp[i][j - 1] + gap});  // y_j com lacuna
    ax.clear(); ay.clear();                        // reconstrução de (n, m) até (0, 0)
    for (int i = n, j = m; i > 0 || j > 0; ) {
        if (i > 0 && j > 0 &&
            dp[i][j] == dp[i - 1][j - 1] + (x[i - 1] == y[j - 1] ? 0 : mism)) {
            ax += x[--i]; ay += y[--j];
        } else if (i > 0 && dp[i][j] == dp[i - 1][j] + gap) {
            ax += x[--i];
            ay += '-';
        } else {
            ax += '-';
            ay += y[--j];
        }
    }
    reverse(ax.begin(), ax.end()); reverse(ay.begin(), ay.end());
    return dp[n][m];
}

int lcs(const string &a, const string &b) {  // maior subsequência comum
    vector<vector<int>> dp(a.size() + 1, vector<int>(b.size() + 1, 0));
    for (size_t i = 1; i <= a.size(); i++)
        for (size_t j = 1; j <= b.size(); j++)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1
                                            : max(dp[i - 1][j], dp[i][j - 1]);
    return dp[a.size()][b.size()];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    string x, y;
    CHECA(alinha("sitio", "sito", 1, 1, x, y) == 1 && x.size() == y.size());
    CHECA(alinha("intention", "execution", 1, 1, x, y) == 5);
    CHECA(lcs("AGGTAB", "GXTXAYB") == 4 && lcs("", "a") == 0);
    for (int t = 0; t < 200; t++) {
        string a = teste::texto((int)sorteia(0, 9), 3),
               b = teste::texto((int)sorteia(0, 9), 3);
        size_t m = 0;
        for (int k = 0; k < (1 << a.size()); k++) {
            size_t j = 0, c = 0;
            bool ok = true;
            for (size_t i = 0; i < a.size() && ok; i++)
                if (k >> i & 1) {
                    while (j < b.size() && b[j] != a[i])
                        j++;
                    ok = j < b.size();
                    j++;
                    c++;
                }
            if (ok)
                m = max(m, c);
        }
        CHECA(lcs(a, b) == (int)m);
    }
}
#endif
