---
title: Árvore geradora mínima
description: Ligar todos os vértices com custo mínimo, com Kruskal ou Prim.
---

**Por que funciona:** divida os vértices em dois grupos quaisquer. A aresta mais barata que liga os dois está em alguma árvore mínima.

## Kruskal

<visual nome="kruskal" />

<codigo id="grafos/kruskal" />

## Prim

<codigo id="grafos/prim" />

## Qual usar

| Critério | Kruskal | Prim |
| --- | --- | --- |
| Melhor com | Arestas em lista | Grafo denso ou em lista de adjacência |
| Estrutura | [Union-Find](/maratona/estruturas/union-find/) | Heap |
| Grafo completo de pontos | n² arestas pesam | O(n²) sem heap, sem guardar arestas |

## Variações

| Problema | Como |
| --- | --- |
| Árvore geradora máxima | Ordene ao contrário |
| Menor maior aresta entre u e v | É a maior aresta do caminho na árvore mínima |
| Dividir em k grupos o mais afastados | Pare com k componentes |
| Algumas ligações já existem | Una antes, com custo 0 |
| Construir usina ou puxar cabo | Vértice fictício ligado a todos com o custo da usina |
| Esta aresta pode estar numa mínima? | Una todas as menores que ela: se as pontas seguem separadas, pode |
| Segunda melhor árvore | Para cada aresta de fora, troque pela maior do ciclo: [LCA](/maratona/grafos/arvores/) com máximo |

## Treino

<treino cses="1675 1676" />
