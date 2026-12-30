---
title: Bits e conjuntos
description: Um inteiro como conjunto, percorrer subconjuntos e somar sobre eles.
---

O bit i ligado quer dizer "o elemento i está no conjunto". Um `int` guarda até 31; um `long long`, até 63.

## Operações

| Quero | Expressão |
| --- | --- |
| O elemento i está? | `m >> i & 1` |
| Pôr, tirar, trocar i | `m \| 1 << i`, `m & ~(1 << i)`, `m ^ 1 << i` |
| União, interseção, diferença | `a \| b`, `a & b`, `a & ~b` |
| a está dentro de b? | `(a & b) == a` |
| Conjunto cheio com n | `(1 << n) - 1` |
| Tamanho | `__builtin_popcount(m)` |
| Menor elemento | `__builtin_ctz(m)`, com m ≠ 0 |
| Maior elemento | `31 - __builtin_clz(m)`, com m ≠ 0 |
| Só o bit mais baixo | `m & -m` |
| Tirar o bit mais baixo | `m & (m - 1)` |
| Potência de 2? | `m > 0 && (m & (m - 1)) == 0` |

Com `long long`, use `1LL << i` e as versões com `ll` no fim: `__builtin_popcountll`.

## Percorrer

<codigo id="tecnicas/submascaras" />

Todas as submáscaras de todas as máscaras custam 3ⁿ, não 4ⁿ: cada elemento está fora, só na maior ou nas duas.

## Somar sobre subconjuntos

<codigo id="tecnicas/sos" />

| Quero, para cada m | Troque |
| --- | --- |
| Soma dos subconjuntos de m | O código acima |
| Soma dos que contêm m | Teste do bit: `if (!(m >> i & 1)) f[m] += f[m \| 1 << i]` |
| Máximo em vez de soma | `+` por `max` |
| Desfazer | Mesmo laço com `-` |

## Propriedades do XOR

| Fato | Serve para |
| --- | --- |
| `x ^ x = 0` | Achar o único sem par: XOR de tudo |
| `a ^ b = c` é o mesmo que `a ^ c = b` | Procurar o par num mapa |
| `a + b = (a ^ b) + 2 * (a & b)` | Trocar soma por XOR e AND |
| XOR de 0 até n: `n, 1, n + 1, 0` conforme n mod 4 | XOR de um intervalo em O(1) |
| Cada bit é independente | Resolva bit a bit e some 2ⁱ · resposta |

## Treino

<treino cses="2205 1617 2136 1654 1146" />
