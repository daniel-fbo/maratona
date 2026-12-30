---
title: Union-Find
description: Juntar grupos e perguntar se dois elementos estão no mesmo.
---

Cada grupo é uma árvore e a raiz é o nome dele. Dois truques deixam tudo quase O(1): **pendurar o menor no maior** e **comprimir o caminho**.

<visual nome="union-find" />

<codigo id="estruturas/dsu" />

| Quero também | Guarde na raiz |
| --- | --- |
| Tamanho do grupo | `tam`, somado na união |
| Quantos grupos | Um contador que cai a cada união que deu certo |
| Menor, maior ou soma do grupo | O valor, combinado na união |
| Próximo livre à direita | Una i com i + 1 ao ocupar; `find(i)` é o próximo livre |

## Iguais e opostos

<codigo id="estruturas/dsu-paridade" />

A mesma ideia com distância no lugar da paridade guarda "a está x à frente de b".

## Desfazer

<codigo id="estruturas/dsu-desfaz" />

Sem compressão de caminho, cada união muda duas posições, fáceis de restaurar.

| Situação | Saída |
| --- | --- |
| Só remoções | Leia as operações de trás para frente |
| Inserções e remoções, offline | D&C no tempo com a versão que desfaz |
| Grafo dirigido | Não serve: use [componentes fortes](/maratona/grafos/ordem-e-componentes/) |

## Treino

<treino cses="1676 1675 1666 2101 2133" />
