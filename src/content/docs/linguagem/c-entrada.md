---
title: "C: entrada e saída"
description: scanf, printf, linhas, fim de arquivo e leitura rápida em C.
---

## Formatos

<codigo id="linguagem/c-scanf" />

| Tipo | `scanf` | `printf` |
| --- | --- | --- |
| `int` | `%d` | `%d` |
| `long long` | `%lld` | `%lld` |
| `unsigned long long` | `%llu` | `%llu` |
| `double` | `%lf` | `%f` ou `%.9f` |
| `char` | `" %c"` (o espaço pula brancos) | `%c` |
| Palavra | `%99s` em `char s[100]` | `%s` |
| `size_t` | `%zu` | `%zu` |
| Hexadecimal | `%x` | `%x` |

| Formato | Resultado |
| --- | --- |
| `%5d` | Largura 5, alinhado à direita |
| `%-5d` | Alinhado à esquerda |
| `%05d` | Completa com zeros |
| `%.3f` | 3 casas decimais |
| `%*d` | Em `scanf`: lê e joga fora. Em `printf`: a largura vem como argumento |

## Até quando ler

<codigo id="linguagem/c-eof" />

`while (!feof(f))` erra: só vira verdade **depois** de uma leitura falhar. Teste o retorno do `scanf`.

## Linhas

<codigo id="linguagem/c-linhas" />

<codigo id="linguagem/c-linha" fechado />

Depois de um `scanf("%d")`, o `\n` continua na entrada e o próximo `fgets` devolve uma linha vazia. Consuma antes: `scanf("%d ", &n)` ou `getchar()`.

## Leitura e saída rápidas

<codigo id="linguagem/c-leitura-rapida" />

<codigo id="linguagem/c-saida-rapida" fechado />

Não misture o buffer próprio com `printf` sem descarregar antes: a ordem da saída embaralha.

## Arquivos

<codigo id="linguagem/c-arquivos" />
