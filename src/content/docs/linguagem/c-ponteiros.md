---
title: "C: ponteiros e memória"
description: Endereços, vetores, alocação e strings em C, com o desenho mental de cada um.
---

## O modelo

Toda variável tem um **valor** e um **endereço**. `&x` é o endereço de `x`; `*p` é o que está no endereço guardado em `p`.

<codigo id="linguagem/c-modelo" />

| Expressão | Leia como |
| --- | --- |
| `int *p = &x;` | p guarda o endereço de x |
| `*p = 5;` | ponha 5 no lugar para onde p aponta |
| `p + 1` | o próximo `int`, 4 bytes à frente |
| `p[i]` | o mesmo que `*(p + i)` |
| `p->campo` | o mesmo que `(*p).campo` |
| `int **pp` | endereço de um ponteiro |
| `const int *p` | não altero o valor por p |
| `int *const p` | p não muda de alvo |

<codigo id="linguagem/c-referencia" />

## Vetor e matriz

<codigo id="linguagem/c-vetor" />

`sizeof(v)` só dá o tamanho do vetor onde ele foi declarado. Dentro da função, `v` é um ponteiro: passe o `n` junto.

<codigo id="linguagem/c-matriz-estatica" />

<codigo id="linguagem/c-matriz" />

## Alocação

<codigo id="linguagem/c-alocacao" />

<codigo id="linguagem/c-vec" />

| Função | Conteúdo inicial | Cuidado |
| --- | --- | --- |
| `malloc(n * sizeof *v)` | Lixo | Confira se voltou `NULL`. |
| `calloc(n, sizeof *v)` | Zeros | Também confere o estouro da multiplicação. |
| `realloc(v, novo)` | Mantém o que cabe | Pode mudar de lugar: ponteiros antigos morrem. |
| `free(v)` | – | Uma vez só. Depois, `v = NULL`. |

<codigo id="linguagem/c-memoria" />

`memset` escreve **bytes**: serve para 0, para -1 e para o infinito `0x3f` (que vira 1 061 109 567 em cada `int`). Não serve para 1.

## Ponteiro para ponteiro

<codigo id="linguagem/c-duplo" />

<codigo id="linguagem/c-campo" />

## Função como argumento

<codigo id="linguagem/c-qsort" />

<codigo id="linguagem/c-generico" />

No comparador, `return x - y` estoura com valores grandes. Use `(x > y) - (x < y)`.

## struct

<codigo id="linguagem/c-const" />

<codigo id="linguagem/c-pool" />

<codigo id="linguagem/c-csr" />

## Strings

<codigo id="linguagem/c-strings" />

| Erro | Correção |
| --- | --- |
| `for (i = 0; i < strlen(s); i++)` | O(n²). Guarde `n = strlen(s)` antes. |
| `char s[5] = "abcde"` | Falta lugar para o `\0`: reserve n + 1. |
| `if (a == b)` | Compara endereços. Use `strcmp(a, b) == 0`. |
| `strncpy` | Pode não pôr o `\0` no fim. Ponha você. |
| `char *s = "abc"; s[0] = 'x';` | Texto constante: derruba o programa. Use `char s[] = "abc"`. |

## Erros de memória

| Sintoma | Causa provável |
| --- | --- |
| Segmentation fault logo no início | `scanf` sem `&`, ponteiro sem valor, vetor local gigante |
| Valor que muda sozinho | Escrita fora de um vetor vizinho |
| Falha só no `free` | Escreveu além do que alocou, ou liberou duas vezes |
| Funciona local, falha no juiz | Variável sem valor inicial |

Compile com `-g -fsanitize=address,undefined`: ele mostra a linha exata.
