// Templates de função e de struct
// custo: O(1)
// uso: Escrever uma vez para qualquer tipo; chmin e chmax em PD.
#include "../base.h"

// >>>
template <typename T>
T maior(const vector<T> &v) {  // funciona para int, double, string...
    T m = v[0];
    for (const T &x : v) if (m < x) m = x;
    return m;
}

template <typename T>
struct Pilha {  // Pilha<int>, Pilha<string>...
    vector<T> d;
    void push(const T &x) { d.push_back(x); }
    T pop() { T x = d.back(); d.pop_back(); return x; }
    bool vazia() const { return d.empty(); }
};

template <typename T> void chmin(T &a, const T &b) { if (b < a) a = b; }  // muito usado em CP
template <typename T> void chmax(T &a, const T &b) { if (a < b) a = b; }
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(maior<int>({3, 9, 2}) == 9 && maior<string>({"a", "c", "b"}) == "c");
    Pilha<int> p;
    p.push(1);
    p.push(2);
    CHECA(p.pop() == 2 && p.pop() == 1 && p.vazia());
    int a = 5;
    chmin(a, 3);
    CHECA(a == 3);
    chmax(a, 8);
    CHECA(a == 8);
}
#endif
