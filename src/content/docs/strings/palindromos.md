---
title: Palíndromos e rotações
description: Manacher, palíndromos com PD e hash, e comparação de textos circulares.
---

| Pergunta | Use | Custo |
| --- | --- | --- |
| Este texto é palíndromo? | Duas pontas | O(n) |
| Maior trecho palíndromo | Manacher | O(n) |
| Quantos trechos palíndromos | Soma dos raios de Manacher | O(n) |
| [l, r] é palíndromo? Muitas vezes | Raio de Manacher no centro | O(1) |
| O mesmo, com letras mudando | [Hash](/maratona/strings/busca-de-padrao/) dos dois sentidos em segment tree | O(log n) |
| Maior **subsequência** palíndroma | [PD em intervalos](/maratona/pd/sequencias/) | O(n²) |
| Mínimo de inserções para virar palíndromo | n - maior subsequência | O(n²) |
| Dá para reordenar em palíndromo? | No máximo uma letra com contagem ímpar | O(n) |

## Manacher

<codigo id="strings/manacher" />

Até uns 5000 letras, expandir a partir de cada centro é O(n²) e cabe em 6 linhas:

```cpp
for (int c = 0; c < 2 * n - 1; c++) {       // 2n - 1 centros: letras e vãos
    int l = c / 2, r = l + c % 2;
    while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
    best = max(best, r - l - 1);
}
```

## Textos circulares

<codigo id="strings/menor-rotacao" />

| Pergunta | Como |
| --- | --- |
| a é rotação de b? | Mesmo tamanho e b aparece em a + a |
| Quantas rotações distintas | O menor período p, se divide n; senão, n |
| Colares iguais | Compare a menor rotação |

## Treino

<treino cses="1755 1111 2420 3138 1110" />
