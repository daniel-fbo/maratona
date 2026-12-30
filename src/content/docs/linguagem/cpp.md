---
title: C++ essencial
description: Entrada, tipos, funções e recursão em C++, com as armadilhas que dão WA.
---

## Entrada e saída

<codigo id="linguagem/leitura" />

<codigo id="linguagem/casos" />

| Situação | Cuidado |
| --- | --- |
| `cin >> n` e depois `getline` | Sobra o `\n`: chame `cin.ignore()` ou `getline(cin >> ws, s)`. |
| Mais de 10⁵ números | `sync_with_stdio(false)` e `cin.tie(nullptr)` no começo do `main`. |
| Misturar `cin` com `scanf` | Só sem `sync_with_stdio(false)`. Escolha um dos dois. |
| Casas decimais | `cout << fixed << setprecision(9) << x`. |

## Tipos

<codigo id="linguagem/tipos" />

| Conta | Errado | Certo |
| --- | --- | --- |
| Produto que passa de `int` | `ll x = a * b;` | `ll x = 1LL * a * b;` |
| Divisão arredondada para cima | `ceil(a / b)` | `(a + b - 1) / b` com a ≥ 0 e b > 0 |
| Resto de negativo | `-7 % 3` dá -1 | `((x % m) + m) % m` |
| Raiz inteira | `(int)sqrt(n)` | Ajuste com `while` depois do `sqrt` |
| Comparar `double` | `a == b` | `fabs(a - b) < 1e-9` |

## Includes

`<bits/stdc++.h>` traz tudo no GCC. Se o juiz não aceitar (MSVC, alguns Clang), use estes:

| Include | Traz |
| --- | --- |
| `<iostream>`, `<iomanip>`, `<sstream>` | `cin`, `cout`; `setprecision`; `stringstream` |
| `<vector>`, `<string>`, `<array>`, `<deque>` | Os contêineres com índice |
| `<algorithm>` | `sort`, `lower_bound`, `reverse`, `unique`, `max` |
| `<numeric>` | `accumulate`, `iota`, `gcd`, `lcm` |
| `<queue>`, `<stack>` | `queue`, `priority_queue`, `stack` |
| `<set>`, `<map>` | Também `multiset` e `multimap` |
| `<unordered_set>`, `<unordered_map>` | As versões com hash |
| `<cmath>`, `<climits>` | `sqrt`, `acos`; `INT_MAX`, `LLONG_MAX` |
| `<bitset>`, `<functional>`, `<tuple>` | `bitset`; `greater`, `function`; `tuple`, `tie` |
| `<random>`, `<chrono>` | `mt19937_64` e o relógio para a semente |

## Controle e funções

<codigo id="linguagem/fluxo" fechado />

<codigo id="linguagem/funcoes" />

| Parâmetro | Quando usar |
| --- | --- |
| `int x` | Número: copiar é barato. |
| `const vector<int> &v` | Só ler, sem copiar. É o padrão. |
| `vector<int> &v` | Alterar o vetor de quem chamou. |
| `vector<int> v` | Você quer mesmo uma cópia para bagunçar. |

## Recursão

Três partes: **caso base**, **passo** que chega mais perto dele e, se os subproblemas se repetem, **memória**.

<codigo id="linguagem/recursao" />

| Profundidade | Risco |
| --- | --- |
| log n (busca binária, D&C) | Nenhum |
| 10⁴ | Tranquilo |
| 10⁵ a 10⁶ (caminho em grafo) | Pode estourar a pilha: use pilha própria ou a [versão sem recursão](/maratona/grafos/arvores/) |

## Agrupar valores

<codigo id="linguagem/pares" />

## Números que não cabem

<codigo id="linguagem/grandes" />

## Leitura no limite

Só vale a pena acima de 10⁶ números.

<codigo id="linguagem/leitura-rapida" fechado />

## Precedência que engana

| Escrito | O que o C++ entende | Escreva |
| --- | --- | --- |
| `x & 1 == 0` | `x & (1 == 0)` | `(x & 1) == 0` |
| `1 << n - 1` | `1 << (n - 1)` | Com parênteses, qualquer que seja a intenção |
| `a ^ b == c` | `a ^ (b == c)` | `(a ^ b) == c` |
| `cout << a & b` | `(cout << a) & b` | `cout << (a & b)` |
| `if (0 < x < 10)` | `(0 < x) < 10`, sempre verdade | `0 < x && x < 10` |
| `p && q \|\| r` | `(p && q) \|\| r` | Com parênteses, para quem lê |
