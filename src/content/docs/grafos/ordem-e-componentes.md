---
title: Ordem, componentes e ciclos
description: Ordem topológica, componentes fortes, pontes, 2-SAT, Euler e sucessores.
---

## Ordem topológica

Uma fila em que toda dependência vem antes. Só existe se não há ciclo.

<visual nome="kahn" />

<codigo id="grafos/topologica-kahn" />

<codigo id="grafos/topologica-dfs" />

| Quero | Como |
| --- | --- |
| Detectar ciclo | A ordem saiu com menos de n vértices |
| Menor ordem lexicográfica | `priority_queue` no lugar da fila |
| A ordem é única? | A fila nunca teve mais de um elemento |
| Maior caminho, número de caminhos | [PD na ordem](/maratona/pd/metodo/) |
| Mínimo de semestres | Tamanho da maior cadeia: conte as camadas |

## Componentes fortemente conexas

Grupos em que todo mundo alcança todo mundo. Juntando cada grupo num ponto, sobra um DAG.

<codigo id="grafos/kosaraju" />

<codigo id="grafos/tarjan" />

| Pergunta | No DAG das componentes |
| --- | --- |
| De quantos vértices preciso partir para alcançar todos? | Componentes sem entrada |
| Quantas arestas faltam para ficar tudo forte? | max(sem entrada, sem saída); 0 se já é uma só |
| Quantas moedas consigo pegar? | Some por componente e faça PD |

## 2-SAT

"a ou b" é o mesmo que "se não a, então b" e "se não b, então a". Impossível se x e não-x caem na mesma componente.

<codigo id="grafos/2-sat" />

| Regra | Cláusulas |
| --- | --- |
| a é verdade | (a ou a) |
| a implica b | (não a ou b) |
| Exatamente um | (a ou b) e (não a ou não b) |
| Iguais | (a ou não b) e (não a ou b) |
| No máximo um de muitos | Variáveis auxiliares de prefixo |

## Pontes e articulações

<codigo id="grafos/pontes" />

`low[v]` é o ponto mais antigo que a subárvore de v alcança por fora. Se não passa de v, a aresta até v é ponte.

## Passar por toda aresta

<codigo id="grafos/euleriano" />

| Grafo | Circuito | Caminho |
| --- | --- | --- |
| Não dirigido | Todo grau par | Exatamente 2 vértices de grau ímpar |
| Dirigido | Entrada = saída em todos | Um com saída + 1, outro com entrada + 1 |

Nos dois casos, as arestas precisam estar numa componente só. Passar por todo **vértice** uma vez é Hamiltoniano: difícil, só com [máscara](/maratona/pd/intervalos-e-mascaras/).

## Um só próximo

<codigo id="grafos/sucessor" />

Todo grafo funcional é um conjunto de ciclos com árvores penduradas. Seguindo de qualquer ponto, em até n passos você está num ciclo.

## Treino

<treino cses="1679 1680 1681 1683 1684 1686 1691 1692 1693 1750 1160 2076 2077" />
