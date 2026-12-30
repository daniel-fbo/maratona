// Lê as tabelas de uma página em Markdown. Usado pelo mapa e pela validação.

/** @typedef {{ linha: number, celulas: string[] }} Linha */
/** @typedef {{ secao: string, linha: number, colunas: string[], linhas: Linha[] }} Tabela */

/** Separa as células; `\|` é uma barra dentro da célula. @param {string} texto */
const celulas = (texto) =>
  texto
    .trim()
    .replace(/^\|/, "")
    .replace(/(?<!\\)\|$/, "")
    .split(/(?<!\\)\|/)
    .map((c) => c.trim());

/** @param {string} markdown @returns {Tabela[]} */
export function lerTabelas(markdown) {
  const linhas = markdown.split("\n");
  /** @type {Tabela[]} */
  const tabelas = [];
  let secao = "";
  let cerca = "";
  /** @type {Tabela | null} */
  let atual = null;

  linhas.forEach((texto, i) => {
    const marca = /^\s*(`{3,}|~{3,})/.exec(texto)?.[1];
    if (marca) {
      if (!cerca) cerca = marca;
      else if (marca[0] === cerca[0] && marca.length >= cerca.length)
        cerca = "";
      atual = null;
      return;
    }
    if (cerca) return;
    const titulo = /^#{2,4}\s+(.+)/.exec(texto);
    if (titulo) secao = titulo[1].trim();
    if (!texto.trim().startsWith("|")) {
      atual = null;
      return;
    }
    if (atual) {
      // `atual.linha` é o cabeçalho (base 1), então o separador tem i === linha.
      if (i > atual.linha)
        atual.linhas.push({ linha: i + 1, celulas: celulas(texto) });
      return;
    }
    // Cabeçalho: a linha seguinte precisa ser o separador (| --- | --- |).
    if (/^\s*\|(\s*:?-+:?\s*\|)+\s*$/.test(linhas[i + 1] ?? "")) {
      atual = { secao, linha: i + 1, colunas: celulas(texto), linhas: [] };
      tabelas.push(atual);
    }
  });
  return tabelas;
}
