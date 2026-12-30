// ordered_set: k-ésimo e posição
// custo: O(log n)
// uso: k-ésimo menor e quantos são menores que x, com inserção e remoção.
// cuidado: Só existe no GCC. Para repetidos, use a chave {valor, índice}.
#include "../base.h"

// >>>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// com repetidos: use pair<valor, id_unico> como chave (ou less_equal, que tem pegadinhas)

ll inversoes_os(const vector<int> &v) {
    ordered_set<int> os;
    ll inv = 0;
    for (int i = (int)v.size() - 1; i >= 0; i--) {
        inv += os.order_of_key(v[i]);  // quantos já vistos (à direita) são < v[i]
        os.insert(v[i]);
    }
    return inv;  // (valores distintos neste exemplo)
}

// os.find_by_order(k) -> iterador para o k-ésimo (0-based);  os.order_of_key(x) -> nº de < x
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    ordered_set<int> s;
    set<int> b;
    for (int t = 0; t < 3000; t++) {
        int x = (int)sorteia(0, 99);
        if (sorteia(0, 2))
            s.insert(x), b.insert(x);
        else
            s.erase(x), b.erase(x);
        int q = (int)sorteia(0, 99);
        CHECA((int)s.order_of_key(q) == distance(b.begin(), b.lower_bound(q)));
        if (!b.empty()) {
            int k = (int)sorteia(0, (int)b.size() - 1);
            CHECA(*s.find_by_order(k) == *next(b.begin(), k));
        }
    }
    CHECA(inversoes_os({3, 1, 2}) == 2);
}
#endif
