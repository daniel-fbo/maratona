---
title: Árvores
description: Diâmetro, LCA, subárvore como intervalo, rerooting, HLD e centroide.
---

n vértices, n - 1 arestas, um caminho só entre dois quaisquer.

| Pergunta | Use | Custo |
| --- | --- | --- |
| Tamanho, soma ou altura de cada subárvore | Ordem sem recursão | O(n) |
| Os dois mais distantes | Diâmetro | O(n) |
| Ancestral comum, distância | LCA | O(log n) |
| Alterar e consultar subárvore | Passeio de Euler com [Fenwick](/maratona/estruturas/intervalos/) | O(log n) |
| Alterar e consultar caminho | HLD | O(log² n) |
| Resposta para cada raiz | Rerooting | O(n) |
| Contar caminhos com propriedade | Centroide | O(n log n) |
| Distintos em cada subárvore | Small to large | O(n log² n) |

## Base

<codigo id="grafos/arvore-basica" />

Percorra a ordem **de trás para frente** e cada filho já está pronto quando você chega no pai. Isso evita a recursão com 10⁵ ou mais níveis.

## Diâmetro

<codigo id="grafos/diametro" />

A maior distância a partir de v sempre termina numa das pontas do diâmetro. O centro é o meio dele.

## LCA

<codigo id="grafos/lca" />

| Quero | Fórmula |
| --- | --- |
| Distância | `prof[a] + prof[b] - 2 * prof[lca]` |
| c está no caminho a-b? | `dist(a, c) + dist(c, b) == dist(a, b)` |
| Soma do caminho | `S[a] + S[b] - S[lca] - S[pai(lca)]`, com S somado desde a raiz |
| Somar x em vários caminhos | `d[a] += x`, `d[b] += x`, `d[lca] -= x`, `d[pai(lca)] -= x`; depois some as subárvores |
| Maior aresta do caminho | Guarde o máximo junto de cada salto |

## Subárvore vira trecho

<codigo id="grafos/passeio-de-euler" />

## Cada vértice como raiz

<codigo id="grafos/rerooting" />

Duas passadas: de baixo para cima com a raiz fixa; depois, de cima para baixo, mudando a raiz para o filho.

## Juntar filhos

<codigo id="grafos/small-to-large" />

Cada elemento só muda de conjunto quando o destino pelo menos dobra: no máximo log n vezes.

## Caminhos com alteração

<codigo id="grafos/hld" />

## Contar caminhos

<codigo id="grafos/centroide" />

O centroide deixa pedaços com até metade dos vértices: a recursão tem log n níveis.

## Treino

<treino cses="1674 1131 1132 1133 1688 1135 1136 1137 1138 2134 1139 2080" />
