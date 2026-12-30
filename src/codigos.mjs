// Lê os arquivos de codigo/: cabeçalho, trecho mostrado na página e teste.

/** @typedef {{ titulo: string, custo: string, uso: string, cuidado: string, usa: string[], trecho: string, linguagem: string }} Codigo */

export const INICIO = "// >>>";
export const FIM = "// <<<";
export const CAMPOS = ["custo", "uso", "cuidado"];

/** Tira a indentação comum. @param {string[]} linhas */
function desindenta(linhas) {
  const cheias = linhas.filter((l) => l.trim());
  const recuo = Math.min(...cheias.map((l) => l.length - l.trimStart().length));
  return linhas.map((l) => l.slice(recuo).trimEnd()).join("\n");
}

/** @param {string} caminho Relativo a codigo/, como `grafos/dijkstra.cpp`. @param {string} texto @returns {Codigo} */
export function lerCodigo(caminho, texto) {
  const linhas = texto.split("\n");
  const comentario = caminho.endsWith(".py") || caminho.endsWith(".sh");
  const prefixo = comentario ? "#" : "//";
  /** @type {Record<string, string>} */
  const dados = { titulo: "", custo: "", uso: "", cuidado: "" };
  const cabecalho = linhas.filter((l) => !l.startsWith("#!"));
  for (const [i, l] of cabecalho.entries()) {
    if (!l.startsWith(prefixo + " ")) break;
    const conteudo = l.slice(prefixo.length + 1);
    const campo = CAMPOS.find((c) => conteudo.startsWith(c + ": "));
    if (campo) dados[campo] = conteudo.slice(campo.length + 2).trim();
    else if (i === 0) dados.titulo = conteudo.trim();
    else break;
  }
  const marca = (/** @type {string} */ m) =>
    linhas.findIndex((l) => l.trim() === m.replace("//", prefixo));
  const [de, ate] = [marca(INICIO), marca(FIM)];
  if (de < 0 || ate <= de) throw new Error(`${caminho}: sem >>> e <<<`);
  const pasta = caminho.split("/").slice(0, -1).join("/");
  const usa = [...texto.matchAll(/^#include "([^"]+)\.cpp"/gm)].map(([, c]) =>
    new URL(c, `file:///${pasta}/`).pathname.slice(1),
  );
  return {
    ...dados,
    usa,
    trecho: desindenta(linhas.slice(de + 1, ate)).replace(/^\n+|\n+$/g, ""),
    linguagem:
      { cpp: "cpp", c: "c", py: "python", sh: "bash" }[
        caminho.split(".").at(-1) ?? ""
      ] ?? "txt",
  };
}
