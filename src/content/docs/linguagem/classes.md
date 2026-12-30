---
title: Classes e templates
description: struct, classe, herança e código genérico, para prova e para o dia a dia.
---

Em competição, `struct` com operadores resolve quase tudo. O resto da página é para a disciplina de C++.

## struct

<codigo id="linguagem/struct" />

`struct` e `class` são iguais, menos em uma coisa: em `struct` tudo começa `public`; em `class`, `private`.

## Classe

<codigo id="linguagem/classe" />

| Conceito | Para que serve |
| --- | --- |
| `private` | Só a própria classe mexe: a regra não pode ser burlada de fora. |
| Construtor | Garante que o objeto já nasce válido. |
| `: saldo(s)` | Inicializa direto; obrigatório para `const` e referência. |
| Método `const` | Promete não alterar; é o único que um objeto `const` chama. |
| `static` | Pertence à classe, não a cada objeto. |
| `explicit` | Impede a conversão automática de um argumento. |

## Herança

<codigo id="linguagem/heranca" />

| Cuidado | Por quê |
| --- | --- |
| `virtual ~Base()` | Sem ele, apagar pela base não roda o destrutor da filha. |
| `override` | O compilador acusa se a assinatura não bater. |
| Passar por valor | "Fatia" o objeto: sobra só a parte da base. Passe por referência. |
| `= 0` | Método puro: a classe vira abstrata e não pode ser criada. |

## Onde o objeto mora

<codigo id="linguagem/objetos" />

| Forma | Quem apaga | Use |
| --- | --- | --- |
| `Tipo x;` | O fim do bloco | Sempre que der |
| `unique_ptr` | O dono, sozinho | Um dono só; polimorfismo |
| `shared_ptr` | O último dono | Vários donos de verdade |
| `new` e `delete` | Você | Só em prova ou estrutura feita à mão |

**Regra dos três:** se a classe precisa de destrutor, cópia ou atribuição próprios, precisa dos três. Usando `vector` e `unique_ptr`, não precisa de nenhum.

## Código genérico

<codigo id="linguagem/generico" />
