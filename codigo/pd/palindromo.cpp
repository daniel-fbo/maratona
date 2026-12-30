// Maior subsequência palíndroma
// custo: O(n²)
// uso: PD em intervalos na forma mais simples.
#include "../base.h"

// >>>
int maior_palindromo(const string &s) {
    int n = s.size();
    if (n == 0) return 0;
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int l = n - 1; l >= 0; l--) {  // l de trás para frente: dp[l+1] já existe
        dp[l][l] = 1;
        for (int r = l + 1; r < n; r++)
            dp[l][r] = s[l] == s[r] ? dp[l + 1][r - 1] + 2 : max(dp[l + 1][r], dp[l][r - 1]);
    }
    return dp[0][n - 1];  // mínimo de inserções = n - isto
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        string s = teste::texto((int)sorteia(1, 10), 3);
        int b = 0;
        for (int m = 1; m < (1 << s.size()); m++) {
            string u;
            for (size_t i = 0; i < s.size(); i++)
                if (m >> i & 1)
                    u += s[i];
            if (u == string(u.rbegin(), u.rend()))
                b = max(b, (int)u.size());
        }
        CHECA(maior_palindromo(s) == b);
    }
}
#endif
