import assert from "node:assert/strict";
import { test } from "node:test";
import { filtra, simples } from "../src/filtro.ts";

const linhas = [
  "Maior número de intervalos sem conflito",
  "Mínimo ou máximo de trecho, vetor fixo",
  "Menor número de passos",
  "Dois jogadores, ambos perfeitos",
].map(simples);
const acha = (busca) =>
  filtra(linhas, busca).passa.flatMap((p, i) => (p ? [i] : []));

test("sem busca mostra tudo", () => assert.deepEqual(acha("  "), [0, 1, 2, 3]));
test("ignora acento, maiúscula e plural", () =>
  assert.deepEqual(acha("CONFLITOS"), [0]));
test("aceita sinônimos", () => {
  assert.deepEqual(acha("máximo intervalo"), [0, 1]);
  assert.deepEqual(acha("subarray fixo"), [1]);
});
test("sem linha completa, mostra as mais próximas", () => {
  const r = filtra(linhas, "passos zebra");
  assert.equal(r.completo, false);
  assert.deepEqual(acha("passos zebra"), [2]);
});
test("nada parecido não mostra nada", () =>
  assert.deepEqual(acha("zebra"), []));
