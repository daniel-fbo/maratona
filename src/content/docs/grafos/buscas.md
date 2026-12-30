---
title: Representação e buscas
description: Guardar o grafo, BFS, DFS, grades, componentes e bipartição.
---

## Guardar o grafo

| Forma | Memória | Vizinhos de u | Existe u-v? | Use |
| --- | --- | --- | --- | --- |
| Lista de adjacência | n + m | grau(u) | grau(u) | Quase sempre |
| Matriz | n² | n | O(1) | n até uns 5000 e denso |
| Lista de arestas | m | m | m | Kruskal, Bellman-Ford |
| Grade | Nenhuma extra | 4 ou 8 | O(1) | Labirintos |

<codigo id="grafos/lista" />

<codigo id="grafos/matriz" />

<codigo id="grafos/grade" />

Vértices de 1 a n na entrada: diminua 1 ao ler ou crie n + 1 posições. Não misture os dois.

## BFS

Visita em camadas: primeiro todos a distância 1, depois 2. Por isso dá o menor número de passos.

<visual nome="bfs" />

<codigo id="grafos/bfs" />

<codigo id="grafos/bfs-grade" />

Marque como visitado ao **entrar** na fila, não ao sair. Senão o mesmo vértice entra muitas vezes.

## DFS

<codigo id="grafos/dfs" />

<codigo id="grafos/ciclo-bipartido" />

| Pergunta | Resposta |
| --- | --- |
| Quantas componentes? | Quantas vezes você começou uma busca nova |
| Tem ciclo (não dirigido)? | Vizinho visitado que não é o pai; ou m ≥ n numa componente |
| Tem ciclo (dirigido)? | Aresta para vértice ainda aberto (cinza) |
| É bipartido? | Pinte com duas cores; falha se há ciclo ímpar |
| É árvore? | Conexo e m = n - 1 |

## BFS ou DFS?

| Preciso | Use |
| --- | --- |
| Menor número de passos | BFS |
| Só saber quem alcanço | Qualquer uma |
| Ordem de término, pontes, subárvores | DFS |
| Grafo muito fundo (10⁶) | BFS, ou DFS com pilha própria |

## O estado pode ser o vértice

Quebra-cabeças, chaves no labirinto, jarros de água: cada **configuração** é um vértice e cada jogada é uma aresta. Conte as configurações antes; se couberem, é BFS.

| Problema | Estado | Tamanho |
| --- | --- | --- |
| Labirinto com k chaves | (célula, máscara das chaves) | n · m · 2ᵏ |
| Quebrar até k paredes | (célula, paredes quebradas) | n · m · k |
| Cavalo no tabuleiro | Casa | n² |
| Trocar uma letra por vez | Palavra | Tamanho do dicionário |

## Treino

<treino cses="1192 1193 1666 1667 1668 1669 1194 1678" />
