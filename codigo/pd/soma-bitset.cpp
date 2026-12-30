// Soma de subconjunto com bitset
// custo: O(n * S / 64)
// uso: "Dá para somar exatamente x?" com soma até uns 10⁶.
#include "../base.h"

// >>>
template <int S> bitset<S + 1> somas_possiveis(const vector<int> &v) {
    bitset<S + 1> pode;
    pode[0] = 1;                        // subconjunto vazio
    for (int x : v) pode |= pode << x;  // com x ou sem x
    return pode;                        // pode[s] = existe subconjunto com soma s
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 100; t++) {
        int n = (int)sorteia(0, 9);
        auto v = teste::vetor(n, 1, 9);
        auto r = somas_possiveis<100>(v);
        vector<bool> b(101, false);
        for (int m = 0; m < (1 << n); m++) {
            int s = 0;
            for (int i = 0; i < n; i++)
                if (m >> i & 1)
                    s += v[i];
            b[s] = true;
        }
        for (int s = 0; s <= 100; s++)
            CHECA(r[s] == b[s]);
    }
}
#endif
