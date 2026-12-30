// Heap com remoção preguiçosa
// custo: O(log n) amortizado
// uso: Remover qualquer elemento sem usar multiset.
#include "../base.h"

// >>>
struct HeapRem {  // máximo; toda remoção é de algo que está dentro
    priority_queue<ll> vivos, mortos;
    void limpa() {
        while (!mortos.empty() && vivos.top() == mortos.top()) { vivos.pop(); mortos.pop(); }
    }
    void push(ll x) { vivos.push(x); }
    void remove(ll x) { mortos.push(x); }  // só anota; sai quando chegar ao topo
    ll top() { limpa(); return vivos.top(); }
    int size() const { return (int)vivos.size() - (int)mortos.size(); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    HeapRem h;
    multiset<ll> m;
    for (int t = 0; t < 4000; t++) {
        if (m.empty() || sorteia(0, 2)) {
            ll x = sorteia(0, 50);
            h.push(x);
            m.insert(x);
        } else {
            auto it = next(m.begin(), sorteia(0, (int)m.size() - 1));
            h.remove(*it);
            m.erase(it);
        }
        CHECA(h.size() == (int)m.size());
        if (!m.empty())
            CHECA(h.top() == *m.rbegin());
    }
}
#endif
