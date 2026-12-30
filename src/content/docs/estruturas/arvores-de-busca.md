---
title: Árvores de busca
description: Da ABB à rubro-negra e à B+, com o que cada uma garante, e a treap para usar.
---

Em prova de programação, `set`, `map` e [ordered_set](/maratona/estruturas/conjuntos-e-mapas/) bastam. Quando não bastarem, use a treap. As outras são para a disciplina.

| Árvore | O que garante | Altura | Onde aparece |
| --- | --- | --- | --- |
| ABB | Só a ordem | Até n | Base das outras |
| AVL | Alturas dos filhos diferem em até 1 | 1,44 log n | Muita busca, pouca alteração |
| 2-3 | Todas as folhas no mesmo nível | log n | Ideia por trás da rubro-negra |
| Rubro-negra | Mesma quantidade de pretos em todo caminho | 2 log n | `set` e `map` |
| Splay | O último acessado sobe à raiz | log n amortizado | Acessos repetidos |
| Treap | Prioridade sorteada em heap | log n esperado | Split e merge |
| B e B+ | Muitos filhos por nó | log na base m | Bancos de dados e discos |

## ABB

Menores à esquerda, maiores à direita. Em ordem, sai tudo ordenado.

<codigo id="estruturas/abb" />

| Remover nó com | Faça |
| --- | --- |
| Nenhum filho | Apague |
| Um filho | O filho toma o lugar |
| Dois filhos | Copie o sucessor (menor da direita) e apague o sucessor |

| Percurso | Ordem | Serve para |
| --- | --- | --- |
| Pré-ordem | raiz, esquerda, direita | Copiar a árvore |
| Em ordem | esquerda, raiz, direita | Sair ordenado |
| Pós-ordem | esquerda, direita, raiz | Apagar, somar subárvores |
| Por nível | Fila | Largura, menor profundidade |

## Rotação

<visual nome="rotacao" />

## AVL

<codigo id="estruturas/avl" />

| Desbalanceio | Conserto |
| --- | --- |
| Esquerda da esquerda | Rotação à direita |
| Direita da direita | Rotação à esquerda |
| Direita da esquerda | Esquerda no filho, depois direita |
| Esquerda da direita | Direita no filho, depois esquerda |

## Treap

A que vale a pena decorar: dois procedimentos, `split` e `merge`, fazem todo o resto.

<codigo id="estruturas/treap" />

<codigo id="estruturas/treap-implicita" />

## Rubro-negra

1. A raiz é preta.
2. Vermelho não tem filho vermelho.
3. Todo caminho da raiz até uma folha vazia tem o mesmo número de pretos.

<codigo id="estruturas/rubro-negra" fechado />

<codigo id="estruturas/llrb" fechado />

<codigo id="estruturas/arvore-2-3" fechado />

## Splay

<codigo id="estruturas/splay" fechado />

## B e B+

<codigo id="estruturas/b-tree" fechado />

<codigo id="estruturas/b-mais" fechado />

Na B+, os dados ficam só nas folhas, ligadas em lista: uma consulta de intervalo acha a primeira folha e segue andando.

## Treino

<treino cses="2072 2073 2074" />
