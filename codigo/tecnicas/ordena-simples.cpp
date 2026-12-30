// Bubble, selection e insertion
// custo: O(n²)
// uso: n pequeno, vetor quase ordenado (insertion) ou questão de prova.
#include "../base.h"

// >>>
void bubble(vector<int> &v) {
    int n = v.size();
    for (int fim = n - 1; fim > 0; fim--) {  // v[fim+1..] já está no lugar
        bool trocou = false;
        for (int i = 0; i < fim; i++)
            if (v[i] > v[i + 1]) {           // vizinhos fora de ordem
                swap(v[i], v[i + 1]);
                trocou = true;
            }
        if (!trocou) break;  // passada limpa: acabou
    }
}

void selection(vector<int> &v) {
    int n = v.size();
    for (int i = 0; i + 1 < n; i++) {
        int m = i;                     // índice do menor até agora
        for (int j = i + 1; j < n; j++)
            if (v[j] < v[m]) m = j;
        if (m != i) swap(v[i], v[m]);  // 1 troca por posição
    }
}

void insertion(vector<int> &v, int lo, int hi) {  // ordena v[lo..hi]
    for (int i = lo + 1; i <= hi; i++) {
        int x = v[i], j = i - 1;                  // x = carta a inserir
        while (j >= lo && v[j] > x) {             // empurra os maiores para a direita
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = x;  // encaixa x no buraco
    }
}

void insertion(vector<int> &v) { if (!v.empty()) insertion(v, 0, (int)v.size() - 1); }
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        if (t % 3 == 0)
            bubble(v);
        else if (t % 3 == 1)
            selection(v);
        else
            insertion(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
