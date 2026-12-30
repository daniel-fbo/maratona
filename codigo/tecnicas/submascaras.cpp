// Subconjuntos, submáscaras e bitset
// custo: O(2^n), O(3^n), O(n * S / 64)
// uso: Percorrer subconjuntos com n até uns 20.
#include "../base.h"

int main() {
    // >>>
    int n = 4, total = 0;
    for (int S = 0; S < (1 << n); S++) total++;       // os 2^n subconjuntos
    int mask = 0b1011, subs = 0;
    for (int sub = mask; ; sub = (sub - 1) & mask) {  // todas as submáscaras de mask
        subs++;
        if (sub == 0) break;                          // (somando sobre todas as masks: O(3^n))
    }

    bitset<100> a, b;
    a[3] = 1; a[50] = 1; b[50] = 1;
    bitset<100> inter = a & b;  // interseção em n/64 operações
    int qtd = (a | b).count();  // tamanho da união
    // truque da mochila de subconjuntos: bitset<SOMA+1> pode; pode[0]=1; for x: pode |= pode << x;
    // <<<
    CHECA(total == 16 && subs == 8 && inter.count() == 1 && qtd == 2);
}
