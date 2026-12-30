---
title: Conjuntos, mapas e hash
description: set, map, versões com hash, k-ésimo menor e padrões resolvidos com mapa.
---

## Qual usar

| Preciso | `set` / `map` | `unordered_*` |
| --- | --- | --- |
| Buscar, inserir, apagar | O(log n) | O(1) médio, O(n) no pior |
| Percorrer em ordem | Sim | Não |
| Menor, maior, vizinho | Sim | Não |
| Chave `pair` ou `vector` | Direto | Precisa de hash próprio |
| Teste maldoso | Não afeta | Pode derrubar: use hash sorteado |

Até uns 10⁵ elementos, `map` resolve. Se as chaves vão até 10⁶, um vetor ganha dos dois.

## map

<codigo id="estruturas/map" />

`m[k]` **cria** a chave se ela não existe. Para só perguntar, use `find` ou `count`.

<codigo id="estruturas/map-padroes" />

## set e multiset

<codigo id="estruturas/set" />

<codigo id="estruturas/multiset" />

| Erro | Correção |
| --- | --- |
| `lower_bound(s.begin(), s.end(), x)` | O(n) em `set`. Use `s.lower_bound(x)`. |
| `ms.erase(x)` | Apaga **todos** os iguais. Um só: `ms.erase(ms.find(x))`. |
| `*s.rbegin()` com s vazio | Comportamento indefinido. Teste `empty()`. |
| `prev(s.begin())` | Fora do conjunto. Compare antes. |

## k-ésimo e posição

<codigo id="estruturas/ordered-set" />

## Operações de conjunto

<codigo id="estruturas/operacoes-de-conjunto" />

## Hash

<codigo id="estruturas/hash-seguro" />

<codigo id="estruturas/hash-encadeado" />

<codigo id="estruturas/hash-aberto" fechado />

| Conceito | Resumo |
| --- | --- |
| Fator de carga | Elementos / posições. Perto de 1 no encadeado, abaixo de 0,7 no aberto. |
| Colisão | Duas chaves no mesmo lugar. Inevitável; o que importa é espalhar bem. |
| Rehash | Dobra a tabela e reinsere tudo: O(1) amortizado. |
| Lápide | No aberto, marca o apagado para a busca não parar cedo. |

## Cache LRU

<codigo id="estruturas/lru" fechado />

## Treino

<treino cses="1621 1091 1661 1641 1163 2163 1144" />
