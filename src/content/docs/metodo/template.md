---
title: Template e testes
description: Ponto de partida em C++ e em C, com os comandos para compilar e testar.
---

## C++

<codigo id="metodo/template" />

Os códigos do site supõem este começo: `using ll = long long;` e `bits/stdc++.h`. Copie a função e chame no `solve()`.

## C

<codigo id="metodo/template-c" />

## Compilar

| Objetivo | Comando |
| --- | --- |
| Parecido com o juiz | `g++ -std=c++17 -O2 sol.cpp -o sol` |
| Achar erro | `g++ -std=c++17 -g -Wall -Wextra -Wshadow -fsanitize=address,undefined -D_GLIBCXX_DEBUG sol.cpp -o sol` |
| Em C | `gcc -std=gnu11 -O2 -Wall -Wextra sol.c -o sol -lm` |
| Rodar com arquivo | `./sol < in.txt` |
| Medir | `time ./sol < in.txt` |
| Comparar com o esperado | `./sol < in.txt \| diff - out.txt` |

## Meus atalhos

| Comando | O que faz |
| --- | --- |
| `cpnew a.cpp` | Cria o arquivo a partir do template (`.cpp`, `.c`, `.rs` ou `.py`). |
| `cpc a.cpp in.txt` | Compila e roda. `-f` é o modo rápido, como o juiz; `-d` abre a depuração. |
| `cpt a.cpp` | Roda `a_input0.txt`, `a_input1.txt`... e compara com `a_output0.txt`... |
| `stress sol.cpp bruta.cpp gen.py 500` | [Stress test](/maratona/metodo/depurar/) com 500 casos. |

## Quando Python basta

| Use Python | Fique no C++ |
| --- | --- |
| Números com centenas de dígitos | Mais de uns 10⁷ passos de laço |
| Manipular texto, datas e frações | Recursão funda (Python para perto de 1000 níveis) |
| Conferir uma fórmula ou gerar casos | Tempo limite apertado, sem PyPy |

```python
import sys
from collections import Counter, defaultdict, deque
from functools import cache                 # PD com memória: @cache
from heapq import heappop, heappush         # heap de mínimo
from bisect import bisect_left, bisect_right
from math import comb, gcd, isqrt, lcm

input = sys.stdin.readline                  # bem mais rápido
sys.setrecursionlimit(10**6)
n, m = map(int, input().split())
v = list(map(int, input().split()))
```
