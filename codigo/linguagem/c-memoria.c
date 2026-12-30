// memset, memcpy e memmove
// custo: O(n)
// uso: Zerar, preencher com infinito e copiar blocos.
// cuidado: memset trabalha por byte: só serve para 0, -1 e 0x3f.
#include "../base.h"

// >>>
int dist[1000];
long long dl[1000];
void demo_mem(void) {
    memset(dist, 0, sizeof dist);      // tudo 0
    memset(dist, -1, sizeof dist);     // tudo -1 (bytes 0xFF)
    // tudo 0x3f3f3f3f ~ 1.06e9: "infinito" que soma sem estourar
    memset(dist, 0x3f, sizeof dist);
    memset(dl, 0x3f, sizeof dl);       // long long: 0x3f3f3f3f3f3f3f3f ~ 4.5e18
    // memset(dist, 1, ...) NÃO dá 1: dá 0x01010101 = 16843009
    int a[5] = {1, 2, 3, 4, 5}, b[5];
    memcpy(b, a, sizeof a);            // copia (regiões NÃO podem se sobrepor)
    memmove(a + 1, a, 4 * sizeof *a);  // com sobreposição: use memmove -> {1,1,2,3,4}
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    demo_mem();
    CHECA(dist[7] == 0x3f3f3f3f && dl[0] == 0x3f3f3f3f3f3f3f3fLL);
}
#endif
