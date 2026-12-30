---
title: Segment tree
description: Consulta e alteração em trechos para qualquer operação que se junta.
---

Cada nó resume um trecho; o pai junta os dois filhos. Qualquer [l, r] se parte em O(log n) nós.

<visual nome="segment-tree" />

## Alterar um ponto

<codigo id="estruturas/segment-tree" />

Para trocar a operação, mude só duas coisas: o **neutro** e a **junção**.

| Operação | Neutro | Junção |
| --- | --- | --- |
| Soma | 0 | `a + b` |
| Mínimo | +∞ | `min(a, b)` |
| Máximo | -∞ | `max(a, b)` |
| MDC | 0 | `gcd(a, b)` |
| Produto com módulo | 1 | `a * b % M` |
| XOR | 0 | `a ^ b` |

Se a ordem importa (matriz, texto), junte os pedaços da esquerda e da direita separados.

## Resumos maiores

O nó pode ser um `struct`. Pergunte: **o que preciso saber de cada metade para montar o todo?**

<codigo id="estruturas/segment-tree-generica" />

## Alterar um trecho

A etiqueta (**lazy**) diz "isto vale para toda a minha parte, mas ainda não avisei os filhos". Ela só desce quando alguém precisa passar por ali.

<codigo id="estruturas/segment-tree-lazy" />

| Alteração | Efeito na soma do nó | Etiquetas em sequência |
| --- | --- | --- |
| Somar x | `+ x * tamanho` | Somam |
| Trocar por x | `= x * tamanho` | A última vale |
| Multiplicar e somar (a, b) | `a * soma + b * tamanho` | (a2·a1, a2·b1 + b2) |
| Inverter 0 e 1 | `tamanho - soma` | Duas se cancelam |

<codigo id="estruturas/segment-tree-atribui" fechado />

## Versões antigas

Cada alteração cria só O(log n) nós novos; as raízes antigas continuam valendo.

<codigo id="estruturas/segment-tree-persistente" fechado />

## Busca descendo

Para "primeira posição com valor ≥ x", guarde o máximo e desça: se o filho da esquerda tem máximo ≥ x, vá para ele. É O(log n), sem busca binária por fora.

## Treino

<treino cses="1649 1143 1190 1735 1736 2206 2166 1737" />
