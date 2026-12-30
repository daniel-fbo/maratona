#!/usr/bin/env python3
# Gerador de casos
# custo: O(n)
# uso: Entradas aleatórias pequenas para o stress; troque o miolo pelo formato da questão.
# >>>
import random
import sys

random.seed(int(sys.argv[1]))            # mesma semente, mesmo caso


def vetor(n, a, b):
    return [random.randint(a, b) for _ in range(n)]


def arvore(n):                           # cada vértice liga em um anterior
    return [(random.randint(1, i - 1), i) for i in range(2, n + 1)]


def grafo(n, m):                         # sem laço e sem aresta repetida
    todas = [(u, v) for u in range(1, n + 1) for v in range(u + 1, n + 1)]
    return random.sample(todas, min(m, len(todas)))


n = random.randint(1, 6)                 # n pequeno: o erro fica fácil de ler
print(1)
print(n)
print(*vetor(n, -5, 5))
# <<<
