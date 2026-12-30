// Heap binário
// custo: O(log n)
// uso: Fila de prioridade feita à mão.
#include "../base.h"

// >>>
template <typename T>
struct HeapMin {
    vector<T> h;
    void sobe(int i) {
        while (i > 0 && h[i] < h[(i - 1) / 2]) {  // menor que o pai: troca
            swap(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void desce(int i) {
        int n = h.size();
        while (true) {
            int m = i, l = 2 * i + 1, r = l + 1;
            if (l < n && h[l] < h[m]) m = l;  // menor entre i e filhos
            if (r < n && h[r] < h[m]) m = r;
            if (m == i) return;
            swap(h[i], h[m]);
            i = m;
        }
    }
    void push(const T &x) { h.push_back(x); sobe(h.size() - 1); }
    const T &top() const { return h[0]; }
    void pop() { h[0] = h.back(); h.pop_back(); if (!h.empty()) desce(0); }
    bool empty() const { return h.empty(); }
    int size() const { return h.size(); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    HeapMin<int> h;
    priority_queue<int, vector<int>, greater<int>> p;
    for (int t = 0; t < 4000; t++) {
        if (p.empty() || sorteia(0, 2)) {
            int x = (int)sorteia(0, 99);
            h.push(x);
            p.push(x);
        } else {
            CHECA(h.top() == p.top());
            h.pop();
            p.pop();
        }
        CHECA(h.size() == (int)p.size());
    }
}
#endif
