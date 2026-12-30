// Compila e roda os testes de codigo/, em paralelo e com sanitizers.
//   npm run -s codigos                 todos
//   npm run -s codigos -- dijkstra     só os que têm o termo no caminho
// Resultado de arquivo que não mudou é reaproveitado de .tmp/codigos/.
import { execFile } from "node:child_process";
import { createHash } from "node:crypto";
import {
  existsSync,
  mkdirSync,
  readFileSync,
  rmSync,
  writeFileSync,
} from "node:fs";
import { availableParallelism } from "node:os";
import { codigos, raizCodigo } from "./paginas.mjs";

const tmp = new URL("../.tmp/codigos/", import.meta.url).pathname;
const avisos = ["-Wall", "-Wextra", "-Wno-unused-parameter"];
const sanitizers = ["-fsanitize=address,undefined", "-fno-sanitize-recover"];
const flags = {
  cpp: ["-std=c++17", "-O1", "-g", "-D_GLIBCXX_ASSERTIONS"],
  // O Ubuntu avisa quando se ignora o retorno do scanf; em competição é normal.
  c: ["-std=gnu11", "-O1", "-g", "-Wno-unused-result"],
};
const LIMITE = 20_000;

/** @param {string} programa @param {string[]} args @param {string} [entrada] */
const executa = (programa, args, entrada = "") =>
  new Promise((ok) => {
    const p = execFile(
      programa,
      args,
      { timeout: LIMITE, maxBuffer: 1 << 26 },
      (erro, saida, erros) =>
        ok({
          falhou: Boolean(erro),
          saida,
          erros: erros || (erro ? String(erro.message) : ""),
        }),
    );
    p.stdin?.on("error", () => {});
    p.stdin?.end(entrada);
  });

/** Texto do arquivo e de tudo que ele inclui, para saber se algo mudou. */
function conteudo(caminho, vistos = new Set()) {
  if (vistos.has(caminho)) return "";
  vistos.add(caminho);
  const texto = readFileSync(raizCodigo + caminho, "utf8");
  const pasta = caminho.split("/").slice(0, -1).join("/");
  return (
    texto +
    [...texto.matchAll(/^#include "([^"]+)"/gm)]
      .map(([, c]) => new URL(c, `file:///${pasta}/`).pathname.slice(1))
      .map((c) => conteudo(c, vistos))
      .join("")
  );
}

async function testa({ caminho, texto }) {
  const tipo = caminho.endsWith(".c") ? "c" : "cpp";
  const chave = createHash("sha1")
    .update(conteudo(caminho) + flags[tipo] + sanitizers + avisos)
    .digest("hex");
  const prova = `${tmp}${chave}.ok`;
  if (existsSync(prova)) return { reaproveitado: true };
  const binario = `${tmp}${chave}`;
  const compila = await executa(tipo === "c" ? "gcc" : "g++", [
    ...flags[tipo],
    ...avisos,
    ...sanitizers,
    ...(tipo === "cpp" ? ["-include", `${tmp}base.h`] : []),
    raizCodigo + caminho,
    "-o",
    binario,
    ...(tipo === "c" ? ["-lm"] : []),
  ]);
  if (compila.falhou || compila.erros) return { problema: compila.erros };
  const [, entrada = "", esperado] =
    /\/\* entrada\n([\s\S]*?)saida\n([\s\S]*?)\*\//.exec(texto) ?? [];
  const r = await executa(binario, [], entrada);
  rmSync(binario, { force: true });
  if (r.falhou) return { problema: r.erros || "terminou com erro" };
  if (esperado !== undefined && r.saida.trim() !== esperado.trim())
    return {
      problema: `esperava:\n${esperado.trim()}\nsaiu:\n${r.saida.trim()}`,
    };
  writeFileSync(prova, "");
  return {};
}

const filtro = process.argv[2] ?? "";
const fila = codigos().filter(
  (c) => /\.(c|cpp)$/.test(c.caminho) && c.caminho.includes(filtro),
);
if (!fila.length) throw new Error(`Nenhum código com "${filtro}".`);
mkdirSync(tmp, { recursive: true });
// Cabeçalho pré-compilado: bits/stdc++.h uma vez só.
const base = `${raizCodigo}base.h`;
const chaveBase = createHash("sha1")
  .update(readFileSync(base, "utf8"))
  .digest("hex");
if (!existsSync(`${tmp}${chaveBase}.base`)) {
  writeFileSync(`${tmp}base.h`, readFileSync(base, "utf8"));
  const r = await executa("g++", [
    ...flags.cpp,
    ...avisos,
    ...sanitizers,
    "-x",
    "c++-header",
    `${tmp}base.h`,
  ]);
  if (r.falhou) throw new Error(r.erros);
  writeFileSync(`${tmp}${chaveBase}.base`, "");
}

let falhas = 0;
let reaproveitados = 0;
const total = fila.length;
const inicio = Date.now();
await Promise.all(
  Array.from({ length: Math.max(2, availableParallelism() - 2) }, async () => {
    for (let c = fila.shift(); c; c = fila.shift()) {
      const r = await testa(c);
      if (r.reaproveitado) reaproveitados++;
      if (r.problema) {
        falhas++;
        console.error(`✗ ${c.caminho}\n${r.problema.slice(0, 1800)}\n`);
      }
    }
  }),
);
console.log(
  `${total - falhas}/${total} códigos passaram (${reaproveitados} sem mudança) em ${((Date.now() - inicio) / 1000).toFixed(1)} s`,
);
process.exit(falhas ? 1 : 0);
