---
title: Fluxo e emparelhamento
description: Fluxo máximo, corte mínimo, pares e atribuição, e como modelar.
---

O difícil é enxergar o fluxo, não o código. Desenhe a origem, o destino e o que cada aresta limita.

<visual nome="corte-minimo" />

## Fluxo máximo

<codigo id="grafos/dinic" />

## Modelar

| Enunciado | Rede |
| --- | --- |
| Várias origens ou destinos | Origem única ligada a todas com capacidade infinita |
| Limite no **vértice** | Parta em entrada e saída, com aresta de capacidade igual ao limite |
| Caminhos sem repetir aresta | Capacidade 1 em cada aresta |
| Caminhos sem repetir vértice | Vértice partido com capacidade 1 |
| Cada pessoa faz até k tarefas | origem → pessoa com capacidade k |
| Escolher projetos com lucro e requisitos | Corte mínimo: lucro ligado à origem, custo ao destino, requisito infinito |
| Mínimo de arestas para separar s de t | Corte mínimo com capacidade 1 |
| Quais arestas cortar | As que saem de quem s ainda alcança na rede residual |

## Emparelhamento

<codigo id="grafos/emparelhamento" />

<codigo id="grafos/hopcroft-karp" fechado />

Em grafo **bipartido**, com emparelhamento máximo M:

| Quero | Vale |
| --- | --- |
| Mínimo de vértices que tocam toda aresta | M (König) |
| Máximo de vértices sem aresta entre si | n - M |
| Mínimo de arestas que cobrem todo vértice | n - M, sem vértice isolado |
| Mínimo de caminhos que cobrem um DAG | n - M, com cada vértice nos dois lados |

**Hall:** todos da esquerda têm par se, e só se, todo grupo de k da esquerda conhece pelo menos k da direita.

## Com custo

<codigo id="grafos/custo-minimo" fechado />

<codigo id="grafos/hungaro" fechado />

| n | Atribuição com custo |
| --- | --- |
| Até 20 | [PD com máscara](/maratona/pd/intervalos-e-mascaras/) |
| Até 500 | Húngaro |
| Restrições a mais (capacidades, limites) | Fluxo de custo mínimo |

## Treino

<treino cses="1694 1695 1696 1711 2121 2129" />
