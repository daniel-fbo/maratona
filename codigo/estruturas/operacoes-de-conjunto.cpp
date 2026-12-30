// Operações de conjunto
// custo: O(n + m)
// uso: União, interseção e diferença de vetores ordenados.
#include "../base.h"

int main() {
    // >>>
    vector<int> A = {1, 2, 4, 6}, B = {2, 3, 6, 8}, R;
    set_union(A.begin(), A.end(), B.begin(), B.end(), back_inserter(R));  // {1,2,3,4,6,8}
    vector<int> I;
    set_intersection(A.begin(), A.end(), B.begin(), B.end(), back_inserter(I));  // {2, 6}
    vector<int> D;
    set_difference(A.begin(), A.end(), B.begin(), B.end(), back_inserter(D));  // A \ B = {1, 4}
    vector<int> S;
    // {1,3,4,8}
    set_symmetric_difference(A.begin(), A.end(), B.begin(), B.end(), back_inserter(S));
    bool contido = includes(A.begin(), A.end(), I.begin(), I.end());  // I contido em A ?
    // com set<int> funciona igual, porque já está ordenado
    // para juntar dois sets: a.insert(b.begin(), b.end())
    // small-to-large: ao unir dois sets, insira o MENOR no MAIOR -> O(n log² n) no total
    // <<<
    CHECA(R.size() == 6 && I == vector<int>({2, 6}) && D == vector<int>({1, 4}) && S.size() == 4 && contido);
}
