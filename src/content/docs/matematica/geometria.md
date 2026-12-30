---
title: Geometria
description: Orientação, segmentos, polígonos e fecho convexo com inteiros.
---

Fique nos inteiros o quanto puder: compare distâncias **ao quadrado**, use o produto vetorial em vez de ângulo e o dobro da área em vez da área.

## Ponto e orientação

<codigo id="matematica/ponto" />

| Produto vetorial (b - a) × (c - a) | Significa |
| --- | --- |
| Positivo | c à esquerda de a→b (anti-horário) |
| Negativo | c à direita (horário) |
| Zero | Alinhados |
| Valor absoluto | O dobro da área do triângulo |

| Produto escalar | Ângulo |
| --- | --- |
| Positivo | Agudo |
| Zero | Reto |
| Negativo | Obtuso |

## Segmentos

<codigo id="matematica/segmentos" />

## Polígonos

<codigo id="matematica/poligono" />

## Fecho convexo

<visual nome="fecho-convexo" />

<codigo id="matematica/fecho-convexo" />

Para **manter** os pontos alinhados na borda, troque `<= 0` por `< 0`. O par de pontos mais distante está sempre no fecho.

## Mais próximos

<codigo id="matematica/par-proximo" />

## Por ângulo

<codigo id="matematica/ordena-angulo" />

## Distâncias

| Distância | Fórmula | Truque |
| --- | --- | --- |
| Euclidiana | √(dx² + dy²) | Compare sem a raiz |
| Manhattan | \|dx\| + \|dy\| | Com u = x + y e v = x - y vira max(\|du\|, \|dv\|) |
| Chebyshev (rei no xadrez) | max(\|dx\|, \|dy\|) | O caminho inverso do de cima |

Maior Manhattan entre pontos: `max(max u - min u, max v - min v)`. Ponto que minimiza a soma das Manhattan: mediana dos x e mediana dos y, separadas.

## Precisão

| Cuidado | Faça |
| --- | --- |
| Comparar com `==` | `fabs(a - b) < 1e-9` |
| `acos(1.0000001)` | Dá `nan`: limite a [-1, 1] antes |
| `atan(y / x)` | Use `atan2(y, x)`, que acerta o quadrante |
| Valores até 10⁹ | Vetorial chega a 8 · 10¹⁸, no limite do `long long`. Acima, `__int128` |

## Treino

<treino cses="2189 2190 2191 2192 2193 2194 2195 3410" />
