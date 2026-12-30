---
title: Reconhecer a técnica
description: Do que o enunciado diz para a técnica que costuma resolver.
---

Procure pela frase do enunciado. Cada linha é um palpite bom, não uma garantia: confira o custo em [Limites](/maratona/metodo/limites/) antes de escrever.

<filtro />

## Vetores e trechos

| O enunciado pede | Pense em | Porque |
| --- | --- | --- |
| Muitas somas de trecho, vetor fixo | [Soma de prefixo](/maratona/tecnicas/prefixos/) | Soma de [l, r] é a diferença de dois prefixos. |
| Muitos "some x em [l, r]", leitura só no fim | [Vetor de diferenças](/maratona/tecnicas/prefixos/) | Cada operação mexe em duas posições. |
| Soma de trecho com alterações no meio | [Fenwick](/maratona/estruturas/intervalos/) | Update e consulta em O(log n), código curto. |
| Mínimo ou máximo de trecho, vetor fixo | [Sparse table](/maratona/estruturas/intervalos/) | O(1) por consulta depois de montar. |
| Alterar e consultar trechos inteiros | [Segment tree com lazy](/maratona/estruturas/segment-tree/) | Adia a alteração até alguém precisar dela. |
| Maior ou menor trecho que respeita um limite | [Janela deslizante](/maratona/tecnicas/dois-ponteiros/) | Se crescer só piora, as duas pontas só avançam. |
| Contar trechos com soma exatamente k | [Prefixo com mapa](/maratona/estruturas/conjuntos-e-mapas/) | Para cada prefixo P, conte os anteriores iguais a P - k. Vale com negativos. |
| Trecho de soma máxima | [Kadane](/maratona/tecnicas/prefixos/) | Prefixo negativo nunca ajuda: recomece. |
| Par com soma alvo | [Dois ponteiros](/maratona/tecnicas/dois-ponteiros/) ou mapa | Ordenado, cada passo descarta um valor. |
| Próximo elemento maior; maior retângulo | [Pilha monotônica](/maratona/estruturas/pilha-e-fila/) | Quem foi superado nunca mais importa. |
| Máximo de toda janela de tamanho k | [Deque monotônico](/maratona/estruturas/pilha-e-fila/) | O(n) no total. |
| Trocas de vizinhos para ordenar | [Contagem de inversões](/maratona/tecnicas/divisao-e-conquista/) | Cada troca desfaz exatamente uma inversão. |
| k-ésimo menor, com inserção e remoção | [ordered_set](/maratona/estruturas/conjuntos-e-mapas/) ou [Fenwick](/maratona/estruturas/intervalos/) | Os dois respondem por posição em O(log n). |
| Mediana enquanto os números chegam | [Dois heaps](/maratona/estruturas/heap/) | A metade menor de um lado, a maior do outro. |
| Consultas de trecho difíceis, todas conhecidas antes | [Mo](/maratona/tecnicas/truques/) | Reordene as consultas para as pontas andarem pouco. |

## Escolhas e otimização

| O enunciado pede | Pense em | Porque |
| --- | --- | --- |
| Minimizar o maior, maximizar o menor | [Busca binária na resposta](/maratona/tecnicas/busca-binaria/) | "Dá com x?" é mais fácil que "qual o melhor x?". |
| Menor tempo, tamanho ou capacidade que basta | [Busca binária na resposta](/maratona/tecnicas/busca-binaria/) | Se x basta, x + 1 também basta. |
| Escolher itens com capacidade pequena | [Mochila](/maratona/pd/mochila/) | O estado é a capacidade usada. |
| Maior número de intervalos sem conflito | [Guloso por fim](/maratona/tecnicas/gulosos/) | O que acaba antes deixa mais espaço. |
| Intervalos com valor, soma máxima | [PD com busca binária](/maratona/pd/sequencias/) | Com peso, o guloso falha. |
| Mínimo de salas ou de recursos simultâneos | [Varredura de eventos](/maratona/tecnicas/gulosos/) | É o pico de intervalos abertos. |
| Mínimo de moedas, moedas quaisquer | [PD de troco](/maratona/pd/mochila/) | O guloso só vale em alguns sistemas de moedas. |
| n até uns 20, visitar ou atribuir tudo | [PD com máscara](/maratona/pd/intervalos-e-mascaras/) | 2ⁿ conjuntos cabem na memória. |
| n até uns 40, escolher subconjunto | [Meet in the middle](/maratona/tecnicas/forca-bruta/) | Duas metades de 2²⁰ em vez de 2⁴⁰. |
| Juntar vizinhos com custo, n até 500 | [PD em intervalos](/maratona/pd/intervalos-e-mascaras/) | Decida a última junção do trecho. |
| Fundir sempre dois quaisquer, custo mínimo | [Huffman com heap](/maratona/tecnicas/gulosos/) | Os dois menores primeiro. |
| Maior sequência crescente | [LIS](/maratona/pd/sequencias/) | O(n log n) guardando o menor final de cada tamanho. |
| Transformar um texto em outro | [Distância de edição](/maratona/pd/sequencias/) | Estado: um prefixo de cada texto. |

## Grafos

| O enunciado pede | Pense em | Porque |
| --- | --- | --- |
| Menor número de passos | [BFS](/maratona/grafos/buscas/) | A primeira visita já é a menor. |
| Labirinto ou mapa em grade | [BFS em grade](/maratona/grafos/buscas/) | Célula é vértice, vizinha é aresta. |
| Distância até o mais próximo de vários | [BFS com várias origens](/maratona/grafos/buscas/) | Todas entram na fila com 0. |
| Menor custo, pesos ≥ 0 | [Dijkstra](/maratona/grafos/caminhos-minimos/) | O mais perto da fila já é definitivo. |
| Custo só 0 ou 1 | [BFS 0-1](/maratona/grafos/caminhos-minimos/) | Um deque no lugar do heap. |
| Peso negativo ou ciclo de lucro | [Bellman-Ford](/maratona/grafos/caminhos-minimos/) | Se ainda melhora na rodada n, há ciclo negativo. |
| Distância entre todos os pares, n até 500 | [Floyd-Warshall](/maratona/grafos/caminhos-minimos/) | Três laços. |
| Caminho com cupom, combustível ou chave | [Dijkstra com estado](/maratona/grafos/caminhos-minimos/) | O vértice passa a ser (lugar, recurso). |
| Quantos grupos; estão ligados? | [DFS](/maratona/grafos/buscas/) ou [Union-Find](/maratona/estruturas/union-find/) | Union-Find quando as arestas vão chegando. |
| Arestas sendo removidas | [Union-Find](/maratona/estruturas/union-find/) de trás para frente | Remoção ao contrário é inserção. |
| Ligar tudo gastando o mínimo | [Árvore geradora](/maratona/grafos/arvore-geradora/) | Kruskal: a mais barata que não fecha ciclo. |
| Pré-requisitos, ordem de tarefas | [Ordem topológica](/maratona/grafos/ordem-e-componentes/) | Sobrou vértice: há ciclo. |
| Dividir em dois grupos sem conflito | [Bipartição](/maratona/grafos/buscas/) | Falha se houver ciclo ímpar. |
| Ir e voltar entre quaisquer dois | [Componentes fortes](/maratona/grafos/ordem-e-componentes/) | Condensadas, viram um DAG. |
| Qual ligação, se cair, isola alguém | [Pontes](/maratona/grafos/ordem-e-componentes/) | Uma DFS só. |
| Passar por toda aresta uma vez | [Euleriano](/maratona/grafos/ordem-e-componentes/) | Só depende dos graus e de ser conexo. |
| Variáveis sim ou não, regras de duas em duas | [2-SAT](/maratona/grafos/ordem-e-componentes/) | "a ou b" vira duas implicações. |
| Distância entre dois nós de uma árvore | [LCA](/maratona/grafos/arvores/) | prof(a) + prof(b) - 2 prof(lca). |
| Consulta na subárvore | [Passeio de Euler](/maratona/grafos/arvores/) | Subárvore vira trecho de vetor. |
| Um para um entre dois lados | [Emparelhamento](/maratona/grafos/fluxo/) | Caso particular de fluxo. |
| Máximo que passa; mínimo a cortar | [Fluxo máximo](/maratona/grafos/fluxo/) | Corte mínimo = fluxo máximo. |
| Cada posição leva a uma única outra, k passos | [Saltos em potência de 2](/maratona/grafos/ordem-e-componentes/) | k até 10¹⁸ vira 60 saltos. |

## Contagem e números

| O enunciado pede | Pense em | Porque |
| --- | --- | --- |
| Resposta módulo 10⁹ + 7 | [Contagem](/maratona/matematica/contagem/) ou [PD](/maratona/pd/metodo/) | A resposta é enorme: some e multiplique com módulo. |
| De quantas formas | [PD](/maratona/pd/metodo/) ou [combinações](/maratona/matematica/contagem/) | Se há dependência entre as escolhas, PD. |
| Pelo menos um, nenhum | [Complemento ou inclusão-exclusão](/maratona/matematica/contagem/) | Contar o contrário costuma ser mais fácil. |
| Primos até 10⁷ | [Crivo](/maratona/matematica/numeros/) | Também fatora qualquer número até lá. |
| Fatorar um número até 10¹² | [Divisão até a raiz](/maratona/matematica/numeros/) | 10⁶ passos. |
| Fatorar ou testar primo até 10¹⁸ | [Miller-Rabin e Pollard](/maratona/matematica/numeros/) | Raiz de 10¹⁸ é 10⁹: não passa. |
| Termo n de uma recorrência, n até 10¹⁸ | [Matriz](/maratona/matematica/matrizes/) | Potência em log n passos. |
| Quantos números até N com propriedade dos dígitos | [PD de dígitos](/maratona/pd/intervalos-e-mascaras/) | Monte o número da esquerda para a direita. |
| Soma sobre todos os trechos ou pares | [Contribuição](/maratona/tecnicas/truques/) | Conte em quantos cada elemento aparece. |
| Maior XOR | [Trie binária](/maratona/strings/busca-de-padrao/) (par) ou [base XOR](/maratona/matematica/matrizes/) (subconjunto) | Decida do bit mais alto para o mais baixo. |
| Quantos pares somam cada valor | [Convolução](/maratona/matematica/polinomios/) | Produto de polinômios. |
| Valor esperado | [Linearidade](/maratona/matematica/contagem/) | A soma das esperanças vale mesmo com dependência. |
| Dois jogadores, ambos perfeitos | [Jogos](/maratona/matematica/jogos/) | Posições ganhadoras e perdedoras; soma de jogos é XOR. |

## Textos

| O enunciado pede | Pense em | Porque |
| --- | --- | --- |
| Onde um padrão aparece | [KMP ou Z](/maratona/strings/busca-de-padrao/) | O(n + m), sem risco de colisão. |
| Muitos padrões no mesmo texto | [Aho-Corasick](/maratona/strings/busca-de-padrao/) | Lê o texto uma vez só. |
| Comparar pedaços quaisquer | [Hash](/maratona/strings/busca-de-padrao/) | O(1) por comparação. |
| Palavras com certo prefixo | [Trie](/maratona/strings/busca-de-padrao/) | O caminho é o prefixo. |
| Maior palíndromo contíguo | [Manacher](/maratona/strings/palindromos/) | O(n). |
| Texto que é um bloco repetido | [Período pelo KMP](/maratona/strings/busca-de-padrao/) | n - π[n-1] divide n. |
| Substrings distintas ou a mais repetida | [Suffix array ou autômato](/maratona/strings/sufixos/) | Toda substring é prefixo de um sufixo. |

## Geometria

| O enunciado pede | Pense em | Porque |
| --- | --- | --- |
| Virar à esquerda ou à direita | [Produto vetorial](/maratona/matematica/geometria/) | O sinal responde, só com inteiros. |
| Cerca mínima em volta de pontos | [Fecho convexo](/maratona/matematica/geometria/) | O(n log n). |
| Dois pontos mais próximos | [Par mais próximo](/maratona/matematica/geometria/) | O(n log n). |
| Área total de retângulos sobrepostos | [Varredura](/maratona/tecnicas/truques/) | Entrada e saída viram eventos. |
| Distância de Manhattan máxima | [Girar 45°](/maratona/matematica/geometria/) | u = x + y e v = x - y separam os eixos. |
