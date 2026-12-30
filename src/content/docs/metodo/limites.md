---
title: Limites e custo
description: Do tamanho de n para a complexidade que passa no tempo.
---

Um juiz faz por volta de 10⁸ operações simples por segundo; com código enxuto, algumas vezes mais. Olhe o maior n e o tempo **antes** de pensar na solução.

<calculadora />

## Tabela de bolso

| n até | Costuma passar | Ideias típicas |
| --- | --- | --- |
| 10 a 11 | O(n!) | Permutações, backtracking |
| 20 a 25 | O(2ⁿ · n) | Subconjuntos, PD com máscara |
| 40 | O(2^(n/2)) | Meet in the middle |
| 100 a 500 | O(n³) | Floyd-Warshall, PD em intervalos |
| 2000 a 5000 | O(n²) | PD 2D, todos os pares |
| 10⁵ a 10⁶ | O(n log n) | Ordenar, heap, Dijkstra, segment tree, busca binária |
| 10⁷ a 10⁸ | O(n) | Dois ponteiros, prefixos, crivo, leitura rápida |
| 10⁹ a 10¹⁸ | O(√n), O(log n), O(1) | Fórmula, busca binária, potência rápida |

**Leia o limite ao contrário.** n até 5000 quase sempre quer O(n²); n até 2 · 10⁵ quer O(n log n). Se a sua ideia é muito mais rápida que o limite pede, confira se não esqueceu uma condição.

## Quando há mais de um limite

| Enunciado | O que somar |
| --- | --- |
| T casos, sem limite para a soma dos n | T vezes o custo do pior caso. |
| "A soma de n em todos os casos é até 2 · 10⁵" | O custo de um caso só com o n total. Limpar um vetor de 10⁶ por caso estoura. |
| n vértices e m arestas | O(n + m) ou O(m log n). Com m perto de n², a matriz pode ganhar. |
| Valores pequenos (até 10⁶), n grande | Vetor de contagem indexado pelo valor. |
| Valores até 10⁹, n pequeno | [Compressão](/maratona/linguagem/stl/): só a ordem importa. |

## Memória

Com limite de 256 MB:

| Estrutura | Cabe até uns |
| --- | --- |
| `vector<int>` (4 bytes) | 6 · 10⁷ elementos |
| `vector<long long>` (8 bytes) | 3 · 10⁷ elementos |
| Matriz `int` n × n | n = 8000 |
| Matriz `bitset` n × n | n = 40 000 |
| `set` ou `map` de `int` | 5 · 10⁶ (uns 40 a 48 bytes por nó) |
| Recursão | Depende da pilha: com 8 MB, cerca de 10⁵ níveis simples |

## O que pesa na constante

| Operação | Efeito |
| --- | --- |
| `endl` no laço | Descarrega a saída a cada linha. Use `'\n'`. |
| `cin` sem `sync_with_stdio(false)` | Várias vezes mais lento. |
| `map` onde caberia vetor | Cada acesso salta pela memória; 10 vezes mais lento é comum. |
| `%` com módulo variável | Uma divisão custa dezenas de somas. Declare o módulo como `const`. |
| Vetor passado sem `&` | Copia tudo a cada chamada: O(n) escondido. |
| Percorrer matriz por coluna | Perde o cache. Deixe o índice da linha no laço de fora. |
| `vector<vector<int>>` com linhas curtas | Muita alocação. Um vetor só, com `i * m + j`, é mais rápido. |

## Limites dos tipos

| Tipo | Vai até | Serve para |
| --- | --- | --- |
| `int` | 2 147 483 647 (2 · 10⁹) | Índices e valores até 10⁹, sem somar muitos |
| `long long` | 9,2 · 10¹⁸ | Somas e produtos de dois valores até 10⁹ |
| `unsigned long long` | 1,8 · 10¹⁹ | Hash que estoura de propósito, máscaras de 64 bits |
| `__int128` | 1,7 · 10³⁸ | Produto de dois `long long` antes do módulo |
| `double` | 15 a 16 dígitos certos | Raiz, ângulo, média |
| `long double` | 18 a 19 dígitos certos (x86) | Quando o `double` erra na última casa |
