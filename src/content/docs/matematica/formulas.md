---
title: Fórmulas
description: Somas, logaritmos, triângulos e círculos para consultar rápido.
---

## Somas

| Soma | Vale |
| --- | --- |
| 1 + 2 + ... + n | n(n + 1)/2 |
| 1² + 2² + ... + n² | n(n + 1)(2n + 1)/6 |
| 1³ + 2³ + ... + n³ | (n(n + 1)/2)² |
| 1 + 3 + 5 + ... (n ímpares) | n² |
| a, a + r, ... (n termos) | n · (primeiro + último)/2 |
| 1 + r + r² + ... + rⁿ | (rⁿ⁺¹ - 1)/(r - 1), com r ≠ 1 |
| 1 + 1/2 + 1/3 + ... + 1/n | Cerca de ln n + 0,577 |
| 1 + 1/2 + 1/4 + ... | Chega perto de 2 |
| n/1 + n/2 + ... + n/n | n ln n: o custo do crivo e dos múltiplos |

## Piso e teto

| Quero | Conta |
| --- | --- |
| Teto de a/b, positivos | (a + b - 1)/b |
| Múltiplos de k em [1, n] | n/k |
| Múltiplos de k em [a, b] | b/k - (a - 1)/k |
| Soma de piso(n/i), i de 1 a n | Só há uns 2√n valores: pule de `i` para `n / (n / i) + 1` |

## Potências e logaritmos

| Referência | Valor |
| --- | --- |
| 2¹⁰ | 1024, cerca de 10³ |
| 2²⁰ | Cerca de 10⁶ |
| 2³⁰ | Cerca de 10⁹ |
| 2⁶⁰ | Cerca de 10¹⁸ |
| 10! | 3 628 800 |
| 12! | 479 001 600, o último que cabe em `int` |
| 20! | 2,4 · 10¹⁸, o último que cabe em `long long` |
| F(46) | 1 836 311 903, o último Fibonacci em `int` |
| Dígitos de n | piso(log₁₀ n) + 1 |
| Dígitos de n! | Some os log₁₀ |
| Zeros no fim de n! | n/5 + n/25 + n/125 + ... |

## Triângulos e círculos

| Quero | Conta |
| --- | --- |
| Área com lados a, b, c | √(s(s-a)(s-b)(s-c)), s = (a + b + c)/2 |
| Área com pontos | [Metade do produto vetorial](/maratona/matematica/geometria/) |
| Lei dos cossenos | c² = a² + b² - 2ab·cos C |
| Lei dos senos | a/sen A = b/sen B = c/sen C = 2R |
| Existe triângulo? | O maior lado é menor que a soma dos outros |
| Área e comprimento do círculo | πr² e 2πr |
| Área do setor | r²θ/2, θ em radianos |
| π no código | `acos(-1.0)` |
| Graus para radianos | · π / 180 |

## Grafos e árvores

| Assunto | Fato |
| --- | --- |
| Soma dos graus | 2m: há um número par de vértices de grau ímpar |
| Árvore | m = n - 1 |
| Grafo planar conexo | V - E + F = 2 |
| Árvores rotuladas com n vértices | nⁿ⁻² |
| Máximo de arestas, bipartido | n²/4 |
| Árvore binária cheia com k folhas | 2k - 1 nós |

## Sequências para reconhecer

| Começo | O que é |
| --- | --- |
| 1, 1, 2, 3, 5, 8, 13 | Fibonacci |
| 1, 1, 2, 5, 14, 42 | [Catalan](/maratona/matematica/contagem/) |
| 1, 3, 6, 10, 15 | Triangulares |
| 1, 0, 1, 2, 9, 44 | Desarranjos |
| 1, 2, 5, 15, 52 | Bell: partições de um conjunto (a partir de n = 1) |
| 1, 2, 3, 5, 7, 11, 15 | Partições de um inteiro (a partir de n = 1) |

Achou um padrão com a força bruta e não reconhece? Procure os primeiros termos na [OEIS](https://oeis.org/), se a prova permitir.
