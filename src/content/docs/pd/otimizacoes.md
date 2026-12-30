---
title: Otimizações de PD
description: De O(n²) para O(n log n) quando a transição tem forma conhecida.
---

Primeiro escreva a PD lenta e confira. Depois olhe a forma da transição:

| Transição | Condição | Use | Fica |
| --- | --- | --- | --- |
| `min(dp[j]) + c[i]`, j em janela | – | [Deque monotônico](/maratona/estruturas/pilha-e-fila/) | O(n) |
| `min(dp[j]) + c[i]`, j com valor em faixa | – | [Segment tree ou Fenwick](/maratona/estruturas/segment-tree/) no valor | O(n log n) |
| `min(dp[j] + m[j] * x[i])` | Produto de algo de j com algo de i | Li Chao ou casco convexo | O(n log n) |
| `dp[k][i] = min(dp[k-1][j] + custo(j, i))` | O ótimo nunca anda para trás | Divisão e conquista | O(kn log n) |
| `dp[l][r] = min(dp[l][m] + dp[m][r]) + custo` | Desigualdade quadrangular | Knuth | O(n²) |
| Exatamente k grupos | Custo convexo em k | Busca lambda (Aliens) | O(n log C) |
| Recorrência linear, n enorme | Poucos estados | [Matriz](/maratona/matematica/matrizes/) | O(s³ log n) |
| dp de somas possíveis | Só sim ou não | [`bitset`](/maratona/pd/mochila/) | ÷ 64 |

## Retas

Abra a conta e separe: o que só depende de j é o `b`; o que multiplica algo de i é o `m`; o que só depende de i sai do mínimo.

Exemplo: `dp[i] = min(dp[j] + (s[i] - s[j])²)`. Aberto, `s[i]² + min(-2·s[j]·s[i] + dp[j] + s[j]²)`: reta com m = -2·s[j], b = dp[j] + s[j]² e x = s[i].

<codigo id="pd/li-chao" />

## Divisão e conquista

<codigo id="pd/divide" />

## Knuth

Se `opt[l][r-1] ≤ opt[l][r] ≤ opt[l+1][r]`, procure o corte só entre esses dois. Some a economia: O(n²) no total. Vale para juntar pedras vizinhas e para árvore de busca ótima.

## Lambda

Cobre um preço λ por grupo e esqueça o k. Quanto maior o λ, menos grupos a solução usa. Faça busca binária no λ até usar k. Exige que o custo ótimo seja **convexo** em k.

## Treino

<treino cses="2084 2085 2086 2087 2088" />
