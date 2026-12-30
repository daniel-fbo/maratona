---
title: Polinômios e NTT
description: Convolução em O(n log n) e como reconhecer que é disso que se trata.
---

O produto de dois polinômios soma expoentes: o coeficiente k junta todos os pares com i + j = k. Então **contar pares por soma** é multiplicar.

<codigo id="matematica/ntt" />

| Problema | Polinômios |
| --- | --- |
| Quantos pares somam cada k | a[v] = quantos valores v; b igual |
| Quantos pares com cada **diferença** | Inverta um dos vetores |
| Casar padrão com coringa | Soma de quadrados das diferenças, com 0 no coringa |
| Diferença de Hamming em cada deslocamento | Uma convolução por letra, com o padrão invertido |
| Multiplicar números enormes | Dígitos como coeficientes, depois o vai-um |
| Somas possíveis usando k itens | Polinômio elevado a k |

| Módulo do problema | Faça |
| --- | --- |
| 998 244 353 | NTT direto: é o primo feito para isso |
| 10⁹ + 7 | Três primos de NTT e [CRT](/maratona/matematica/numeros/), ou FFT com divisão em partes |
| Nenhum, resultado abaixo de 998 244 353 | NTT direto |
| Nenhum, resultado maior | Dois primos e CRT |

n até uns 2000: os dois laços de O(n²) são mais curtos e bastam.

## Outras transformadas

| Combina os índices com | Use |
| --- | --- |
| i + j | NTT ou FFT |
| i XOR j | Walsh-Hadamard: (x, y) vira (x + y, x - y); na volta, divida por n |
| i OR j, i AND j | [Soma sobre subconjuntos](/maratona/tecnicas/bits/), multiplica ponto a ponto e desfaz |
| mdc(i, j) | Soma sobre múltiplos, multiplica e desfaz |

## Treino

<treino cses="2111 2112 2113" />
