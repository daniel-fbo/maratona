// Regras do conteúdo, conferidas em todo deploy. Devolve a lista de problemas.
import { categorias } from "./categorias.mjs";
import { lerCodigo } from "./codigos.mjs";
import { lerTabelas } from "./tabelas.mjs";

export const LIMITE = 180;
/** Cabe na página em uma tela de 1366 px. */
export const COLUNAS = 96;
const BASE = "/maratona/";
const LIVRES = ["index", "glossario"];
const ordem = new Intl.Collator("pt-BR", { sensitivity: "base" });
/** Texto visível: sem crases, negrito e endereço dos links. @param {string} c */
const visivel = (c) =>
  c.replace(/\[([^\]]*)\]\([^)]*\)/g, "$1").replace(/[`*]|\\(?=\|)/g, "");

/** Tira os blocos de código, mantendo a numeração das linhas. @param {string} t */
const semCodigo = (t) =>
  t.replace(/^(`{3,}).*\n[\s\S]*?^\1$/gm, (b) => b.replace(/.+/g, ""));

/**
 * @typedef {{ id: string, caminho: string, texto: string }} Arquivo
 * @param {{ paginas: Arquivo[], codigos: Arquivo[], visuais: string[], cses: Record<string, string> }} site
 * @returns {string[]}
 */
export function problemas({ paginas, codigos, visuais, cses }) {
  /** @type {string[]} */
  const lista = [];
  const esperadas = new Set([
    ...LIVRES,
    ...categorias.flatMap((c) => c.paginas.map((p) => `${c.id}/${p}`)),
  ]);
  const ids = new Set(paginas.map((p) => p.id));
  for (const id of esperadas)
    if (!ids.has(id)) lista.push(`${id}: está em categorias.mjs, sem arquivo`);

  const conhecidos = new Set(codigos.map((c) => c.id));
  const usados = new Map();
  const vistos = new Set();

  for (const { id, caminho, texto } of paginas) {
    if (!esperadas.has(id))
      lista.push(`${caminho}: fora de src/categorias.mjs`);
    const frente = /^---\n([\s\S]*?)\n---\n/.exec(texto)?.[1] ?? "";
    for (const campo of ["title", "description"])
      if (!new RegExp(`^${campo}: \\S`, "m").test(frente))
        lista.push(`${caminho}: falta "${campo}" no frontmatter`);

    semCodigo(texto)
      .split("\n")
      .forEach((l, i) => {
        const onde = `${caminho}:${i + 1}`;
        const marca =
          /^<(codigo|visual|treino|calculadora|filtro|indice)\b([^>]*)>$/.exec(
            l,
          );
        if (
          !marca &&
          /<\/?(codigo|visual|treino|calculadora|filtro|indice)\b/.test(l)
        )
          lista.push(`${onde}: marca precisa estar sozinha na linha`);
        const valor = /="([^"]*)"/.exec(marca?.[2] ?? "")?.[1] ?? "";
        if (marca?.[1] === "codigo") {
          if (!conhecidos.has(valor))
            lista.push(`${onde}: não há codigo/${valor}`);
          if (usados.has(valor))
            lista.push(`${onde}: ${valor} já aparece em ${usados.get(valor)}`);
          usados.set(valor, onde);
        }
        if (marca?.[1] === "visual") {
          if (!visuais.includes(valor))
            lista.push(`${onde}: não há visual ${valor}`);
          vistos.add(valor);
        }
        if (marca?.[1] === "treino")
          for (const q of valor.split(" "))
            if (!cses[q]) lista.push(`${onde}: não há a questão ${q} no CSES`);
        for (const [, alvo] of l.matchAll(/\]\((\/[^)#\s]*)/g)) {
          const pagina = alvo.slice(BASE.length).replace(/\/$/, "");
          if (
            !alvo.startsWith(BASE) ||
            !alvo.endsWith("/") ||
            !(ids.has(pagina || "index") || pagina === "codigos")
          )
            lista.push(`${onde}: link quebrado ${alvo}`);
        }
      });

    for (const t of lerTabelas(texto)) {
      const chaves = new Set();
      t.linhas.forEach((l, i) => {
        const aqui = `${caminho}:${l.linha}`;
        if (l.celulas.length !== t.colunas.length)
          lista.push(
            `${aqui}: ${l.celulas.length} células para ${t.colunas.length} colunas (barra dentro da célula é \\|)`,
          );
        const vazia = l.celulas.findIndex((c) => !c);
        if (vazia >= 0) lista.push(`${aqui}: célula ${vazia + 1} vazia`);
        // No glossário o termo é único; nas outras, a condição pode repetir.
        const chave = l.celulas
          .slice(0, caminho === "glossario.md" ? 1 : 2)
          .join(" | ")
          .toLowerCase();
        if (chaves.has(chave))
          lista.push(`${aqui}: ${chave} repetido na tabela`);
        chaves.add(chave);
        for (const c of l.celulas)
          if (visivel(c).length > LIMITE)
            lista.push(
              `${aqui}: célula com ${visivel(c).length} caracteres (máximo ${LIMITE})`,
            );
        if (
          caminho === "glossario.md" &&
          i > 0 &&
          ordem.compare(
            visivel(t.linhas[i - 1].celulas[0]),
            visivel(l.celulas[0]),
          ) > 0
        )
          lista.push(`${aqui}: fora da ordem alfabética`);
      });
    }
  }

  for (const { id, caminho, texto } of codigos) {
    const c = lerCodigo(caminho, texto);
    for (const campo of /** @type {const} */ (["titulo", "custo", "uso"]))
      if (!c[campo]) lista.push(`codigo/${caminho}: falta "${campo}"`);
    if (!usados.has(id))
      lista.push(`codigo/${caminho}: não aparece em nenhuma página`);
    for (const u of c.usa)
      if (!conhecidos.has(u))
        lista.push(`codigo/${caminho}: depende de ${u}, que não existe`);
    const longa = c.trecho.split("\n").findIndex((l) => l.length > COLUNAS);
    if (longa >= 0)
      lista.push(
        `codigo/${caminho}: linha ${longa + 1} do trecho passa de ${COLUNAS} colunas`,
      );
  }
  for (const v of visuais)
    if (!vistos.has(v))
      lista.push(`visual ${v}: não aparece em nenhuma página`);
  return lista;
}
