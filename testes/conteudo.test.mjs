import assert from "node:assert/strict";
import { test } from "node:test";
import { lerCodigo } from "../src/codigos.mjs";
import { problemas } from "../src/regras.mjs";
import { lerTabelas } from "../src/tabelas.mjs";
import { site } from "../scripts/paginas.mjs";

const fonte = `// Soma
// custo: O(1)
// uso: Somar.
#include "../base.h"
#include "../grafos/dsu.cpp"

int main() {
    // >>>
    int a = 1;
        int b = 2;
    // <<<
}
`;

test("lê a ficha, a dependência e o trecho sem o recuo", () => {
  const c = lerCodigo("pd/soma.cpp", fonte);
  assert.equal(c.titulo, "Soma");
  assert.equal(c.custo, "O(1)");
  assert.equal(c.uso, "Somar.");
  assert.equal(c.cuidado, "");
  assert.deepEqual(c.usa, ["grafos/dsu"]);
  assert.equal(c.trecho, "int a = 1;\n    int b = 2;");
  assert.equal(c.linguagem, "cpp");
});

test("código sem as marcas do trecho é recusado", () => {
  assert.throws(
    () => lerCodigo("pd/x.cpp", "// X\nint main() {}\n"),
    /sem >>>/,
  );
});

test("barra escapada não separa células", () => {
  const [t] = lerTabelas("| a | b |\n| --- | --- |\n| `x \\| y` | z |");
  assert.deepEqual(t.linhas[0].celulas, ["`x \\| y`", "z"]);
});

const certo = site();
const troca = (id, f) => ({
  ...certo,
  paginas: certo.paginas.map((p) =>
    p.id === id ? { ...p, texto: f(p.texto) } : p,
  ),
});
const some = (linha) => (t) => `${t}\n${linha}\n`;

test("o site não tem problemas", () => {
  assert.deepEqual(problemas(certo), []);
});

const erros = [
  [
    "código que não existe",
    some('<codigo id="pd/nada" />'),
    /não há codigo\/pd\/nada/,
  ],
  ["código repetido", some('<codigo id="pd/lis" />'), /já aparece/],
  [
    "código esquecido",
    (t) => t.replace('<codigo id="pd/selos" />', ""),
    /não aparece/,
  ],
  ["visual que não existe", some('<visual nome="nada" />'), /não há visual/],
  ["questão que não existe", some('<treino cses="1 1068" />'), /questão 1 /],
  ["marca no meio da frase", some("veja <calculadora /> aqui"), /sozinha/],
  ["link quebrado", some("[x](/maratona/pd/nada/)"), /link quebrado/],
  ["link sem a base", some("[x](/pd/mochila/)"), /link quebrado/],
  ["sem descrição", (t) => t.replace(/^description: .*\n/m, ""), /description/],
  ["célula vazia", some("| a | b |\n| --- | --- |\n| x | |"), /vazia/],
  [
    "célula longa",
    some(`| a | b |\n| --- | --- |\n| x | ${"y".repeat(181)} |`),
    /181/,
  ],
];
for (const [nome, muda, esperado] of erros)
  test(`acusa: ${nome}`, () => {
    const lista = problemas(troca("pd/mochila", muda));
    assert.equal(lista.length, 1, lista.join("\n"));
    assert.match(lista[0], esperado);
  });

test("acusa: glossário fora de ordem", () => {
  const lista = problemas(
    troca("glossario", (t) => t.replace(/(\| AC \|.*\n)(\|.*\n)/, "$2$1")),
  );
  assert.match(lista.join("\n"), /ordem alfabética/);
});

test("marca dentro de bloco de código é só exemplo", () => {
  const p = troca("pd/mochila", some('```md\n<codigo id="pd/nada" />\n```'));
  assert.deepEqual(problemas(p), []);
});
