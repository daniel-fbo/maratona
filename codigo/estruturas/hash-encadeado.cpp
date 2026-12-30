// Tabela hash com encadeamento
// custo: O(1) médio
// uso: Implementar mapa à mão.
#include "../base.h"

// >>>
template <typename V>
struct HashMapE {
    vector<list<pair<ll, V>>> T;  // T[i] = lista das chaves com hash i
    int n = 0;
    HashMapE(int M = 8) : T(M) {}
    size_t h(ll k) const { return ((k % (ll)T.size()) + T.size()) % T.size(); }
    void rehash() {  // dobra M e reinsere tudo: O(n), raro
        vector<list<pair<ll, V>>> old(T.size() * 2);
        swap(old, T);
        for (auto &lst : old) for (auto &[k, v] : lst) T[h(k)].push_back({k, v});
    }
    V *get(ll k) {  // ponteiro para o valor, ou nullptr
        for (auto &[kk, v] : T[h(k)]) if (kk == k) return &v;
        return nullptr;
    }
    void put(ll k, const V &v) {
        if (V *p = get(k)) { *p = v; return; }  // já existe: atualiza
        if (++n > (int)T.size()) rehash();      // alfa > 1: cresce
        T[h(k)].push_back({k, v});
    }
    bool remove(ll k) {
        auto &lst = T[h(k)];
        for (auto it = lst.begin(); it != lst.end(); ++it)
            if (it->first == k) { lst.erase(it); n--; return true; }
        return false;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    HashMapE<int> h;
    map<ll, int> m;
    for (int t = 0; t < 5000; t++) {
        ll k = sorteia(-100, 100);
        int c = (int)sorteia(0, 2);
        if (c) {
            h.put(k, t);
            m[k] = t;
        } else
            CHECA(h.remove(k) == (m.erase(k) > 0));
        ll q = sorteia(-100, 100);
        int* p = h.get(q);
        CHECA((p != nullptr) == (m.count(q) > 0));
        if (p)
            CHECA(*p == m[q]);
    }
}
#endif
