---
title: Caminhos mínimos
description: Qual algoritmo usar para cada tipo de peso, e como expandir o estado.
---

## Escolher

| Pesos | Origem | Use | Custo |
| --- | --- | --- | --- |
| Todos iguais | Uma ou várias | [BFS](/maratona/grafos/buscas/) | O(n + m) |
| Só 0 e 1 | Uma | BFS 0-1 | O(n + m) |
| ≥ 0 | Uma | Dijkstra | O((n + m) log n) |
| Negativos | Uma | Bellman-Ford | O(nm) |
| Qualquer, sem ciclo negativo | Todas | Floyd-Warshall | O(n³) |
| Qualquer, em DAG | Uma | [PD na ordem topológica](/maratona/pd/metodo/) | O(n + m) |
| Árvore | Qualquer par | [LCA](/maratona/grafos/arvores/) | O(log n) |

## Dijkstra

<visual nome="dijkstra" />

<codigo id="grafos/dijkstra" />

| Variação | Como |
| --- | --- |
| Várias origens | Todas entram com 0 |
| Até um alvo só | Pare quando ele **sair** da fila |
| Quantos caminhos mínimos | `cnt[v] = cnt[u]` se melhorou; some se empatou |
| Arestas em algum caminho mínimo | `ds[u] + w + dt[v] == total`, com Dijkstra dos dois lados |
| Grafo denso, n até 5000 | Sem heap, com laço para achar o menor: O(n²) |
| Minimizar a maior aresta | Troque `+` por `max` |
| Segundo menor caminho | Guarde as duas menores distâncias de cada vértice |

## Expandir o estado

Quando o caminho carrega um recurso, o vértice é o par (lugar, recurso). O grafo cresce, o algoritmo é o mesmo.

| Enunciado | Estado |
| --- | --- |
| Um cupom que corta uma passagem pela metade | (cidade, já usei?) |
| Tanque com capacidade C | (cidade, combustível) |
| No máximo k arestas | (cidade, arestas usadas) |
| Só passo em arestas de cor diferente | (cidade, última cor) |

## BFS 0-1

<codigo id="grafos/bfs-01" />

## Bellman-Ford

<codigo id="grafos/bellman-ford" />

**Restrições de diferença:** `x_v - x_u ≤ c` vira aresta de u para v com peso c. Há solução se não houver ciclo negativo, e as distâncias são uma solução.

## Floyd-Warshall

<codigo id="grafos/floyd-warshall" />

O laço de **k fica por fora**: depois da volta k, os caminhos usam só os primeiros k vértices como intermediários. Com `bool` e `bitset`, responde quem alcança quem em n³/64.

## A*

<codigo id="grafos/a-estrela" fechado />

## Treino

<treino cses="1671 1672 1673 1195 1197 1196 1202" />
