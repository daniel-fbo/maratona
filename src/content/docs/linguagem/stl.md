---
title: STL
description: Contêineres e algoritmos da biblioteca padrão, com custo e escolha rápida.
---

## Qual contêiner

| Preciso | Use | Custo principal |
| --- | --- | --- |
| Lista com índice | `vector` | Acesso e `push_back` O(1) |
| Tirar o último que entrou | `stack` ou `vector` | O(1) |
| Tirar o primeiro que entrou | `queue` | O(1) |
| Mexer nas duas pontas | `deque` | O(1) |
| Tirar sempre o maior ou o menor | `priority_queue` | O(log n), topo O(1) |
| Já vi este valor? | `unordered_set` ou `set` | O(1) médio ou O(log n) |
| Contar ou associar | `map` ou `unordered_map` | O(log n) ou O(1) médio |
| Vizinho maior ou menor que x | `set` com `lower_bound` | O(log n) |
| Repetidos em ordem | `multiset` | O(log n) |
| k-ésimo menor com alterações | `ordered_set` | O(log n) |
| Milhares de sim ou não | `bitset` | n / 64 por operação |

Detalhes de `set`, `map` e hash em [Conjuntos e mapas](/maratona/estruturas/conjuntos-e-mapas/).

## vector

<codigo id="linguagem/vector" />

<codigo id="estruturas/vetor-dinamico" fechado />

## string

<codigo id="linguagem/string" />

| Operação | Custo |
| --- | --- |
| `s += c` | O(1) amortizado |
| `s = s + c` | O(n): copia tudo. Em laço vira O(n²). |
| `s.substr(i, k)` | O(k), cria outra string |
| `s.find(t)` | Rápido na prática, O(n · m) no pior caso. Garantido: [KMP](/maratona/strings/busca-de-padrao/) |
| `a == b`, `a < b` | O(tamanho comum) |

## Busca em vetor ordenado

<codigo id="linguagem/limites" />

| Quero | Expressão |
| --- | --- |
| Primeiro ≥ x | `lower_bound(all(v), x)` |
| Primeiro > x | `upper_bound(all(v), x)` |
| Último ≤ x | `prev(upper_bound(all(v), x))`, se não for `begin()` |
| Último < x | `prev(lower_bound(all(v), x))`, se não for `begin()` |
| Quantos iguais a x | `upper_bound - lower_bound` |
| Quantos em [a, b] | `upper_bound(b) - lower_bound(a)` |

## Algoritmos prontos

| Função | O que faz | Custo |
| --- | --- | --- |
| `sort(all(v))` | Ordena | O(n log n) |
| `stable_sort` | Ordena sem trocar iguais de lugar | O(n log n) |
| `nth_element(b, b + k, e)` | Põe o k-ésimo no lugar, menores antes | O(n) médio |
| `partial_sort(b, b + k, e)` | Só os k menores, em ordem | O(n log k) |
| `reverse`, `rotate` | Inverte, gira | O(n) |
| `unique` | Junta iguais **vizinhos**: ordene antes | O(n) |
| `next_permutation` | Próxima na ordem; comece ordenado | O(n) |
| `accumulate(b, e, 0LL)` | Soma. O `0LL` evita estouro. | O(n) |
| `partial_sum` | Prefixos | O(n) |
| `iota(b, e, 0)` | 0, 1, 2, ... | O(n) |
| `max_element`, `minmax_element` | Posição do maior; do menor e do maior | O(n) |
| `count`, `count_if`, `find_if` | Conta ou acha | O(n) |
| `all_of`, `any_of`, `none_of` | Todos, algum, nenhum | O(n) |
| `gcd`, `lcm` | MDC e MMC, de `<numeric>` | O(log n) |
| `__builtin_popcountll(x)` | Bits ligados | O(1) |

`all(v)` é o atalho do [template](/maratona/metodo/template/) para `v.begin(), v.end()`.

## Quando um iterador deixa de valer

| Contêiner | Inserir | Apagar |
| --- | --- | --- |
| `vector` | Todos, se realocar; senão, do ponto em diante | Do ponto apagado em diante |
| `deque` | Todos os iteradores | Todos, se for no meio |
| `set`, `map` | Nenhum | Só o apagado |
| `unordered_*` | Todos, se refizer a tabela (referências continuam) | Só o apagado |
