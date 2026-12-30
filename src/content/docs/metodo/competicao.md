---
title: Competição e treino
description: Como usar o tempo da prova, treinar com método e tratar interativos.
---

## Durante a prova

| Momento | O que fazer |
| --- | --- |
| Primeiros minutos | Passe os olhos em todos os enunciados. A ordem nem sempre é a de dificuldade. |
| Escolher | Comece pela que você já sabe resolver, não pela mais interessante. |
| Placar | Se muita gente resolveu uma questão que você não abriu, abra. |
| Preso há 20 a 30 min | Anote onde parou e troque de questão. |
| Tomou WA | Releia o enunciado antes de mexer no código. |
| Últimos 30 min | Termine o que está perto; não comece questão nova difícil. |

**Em equipe com um computador:** quem está no teclado já sabe o que vai escrever. Depure no papel, com o código impresso, enquanto outra pessoa digita. Explique a ideia a alguém antes de sentar: metade dos erros aparece aí.

## Regras que mudam a estratégia

| Formato | Penalidade | Consequência |
| --- | --- | --- |
| ICPC e maratona | Tempo mais 20 min por envio errado em questão resolvida | Ordene pelas rápidas; teste antes de enviar. |
| Codeforces | A questão vale menos com o passar do tempo | Velocidade nas fáceis conta muito. |
| AtCoder | Tempo do último acerto mais minutos por erro | Leia a questão seguinte antes de insistir. |
| OBI | Pontos por parte dos casos | A força bruta já pontua: envie. |

## Problema interativo

O programa pergunta e o juiz responde. Quase sempre é busca binária com um limite de perguntas: 2¹⁰ ≈ 1000, 2²⁰ ≈ 10⁶, 2³⁰ ≈ 10⁹.

<codigo id="metodo/interativo" />

Para testar em casa, troque `pergunta` por uma função que conhece a resposta e conta quantas vezes foi chamada.

## Treinar

1. **Escolha um nível em que você resolve cerca de metade.** Se acerta tudo, está fácil demais.
2. **Tente por 30 a 60 minutos** antes de abrir a solução.
3. **Leu a solução? Feche e escreva do zero.** Se não sai, você ainda não entendeu.
4. **Anote em uma linha o que faltou enxergar.** É essa linha que vira prática.
5. **Resolva depois da prova** a primeira questão que você não conseguiu.
6. **Repita em alguns dias** as que só saíram com ajuda.

| Onde | Bom para |
| --- | --- |
| [CSES](https://cses.fi/problemset/) | Um conjunto fixo por assunto, do básico ao avançado. As listas "Treino" daqui apontam para lá. |
| [Codeforces](https://codeforces.com/problemset) | Provas frequentes; filtre por assunto e dificuldade. |
| [AtCoder](https://atcoder.jp/) | Enunciados curtos e ideias limpas. |
| [Beecrowd](https://judge.beecrowd.com/) | Questões em português, muitas de maratonas brasileiras. |
| [cp-algorithms](https://cp-algorithms.com/) | Explicação e prova de quase todo algoritmo daqui. |

## Ordem para estudar

| Etapa | Assuntos |
| --- | --- |
| 1 | [C++](/maratona/linguagem/cpp/), [STL](/maratona/linguagem/stl/), [limites](/maratona/metodo/limites/), [força bruta](/maratona/tecnicas/forca-bruta/) |
| 2 | [Prefixos](/maratona/tecnicas/prefixos/), [dois ponteiros](/maratona/tecnicas/dois-ponteiros/), [busca binária](/maratona/tecnicas/busca-binaria/), [gulosos](/maratona/tecnicas/gulosos/) |
| 3 | [BFS e DFS](/maratona/grafos/buscas/), [Dijkstra](/maratona/grafos/caminhos-minimos/), [Union-Find](/maratona/estruturas/union-find/), [ordem topológica](/maratona/grafos/ordem-e-componentes/) |
| 4 | [PD](/maratona/pd/metodo/): mochila, LIS, edição, máscara |
| 5 | [Números](/maratona/matematica/numeros/), [contagem](/maratona/matematica/contagem/), [KMP e hash](/maratona/strings/busca-de-padrao/) |
| 6 | [Fenwick](/maratona/estruturas/intervalos/), [segment tree](/maratona/estruturas/segment-tree/), [LCA](/maratona/grafos/arvores/) |
| 7 | [Fluxo](/maratona/grafos/fluxo/), [sufixos](/maratona/strings/sufixos/), [otimizações de PD](/maratona/pd/otimizacoes/), [NTT](/maratona/matematica/polinomios/) |
