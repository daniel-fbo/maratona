// Lista as páginas de conteúdo e os códigos, com o texto de cada um.
import { readdirSync, readFileSync } from "node:fs";
import { fileURLToPath } from "node:url";
import { visuais } from "../src/visual/passos.ts";

export const raiz = fileURLToPath(
  new URL("../src/content/docs/", import.meta.url),
);
export const raizCodigo = fileURLToPath(new URL("../codigo/", import.meta.url));

/** @param {string} pasta @param {RegExp} tipo */
const lista = (pasta, tipo) =>
  readdirSync(pasta, { recursive: true })
    .map((caminho) => String(caminho))
    .filter((caminho) => tipo.test(caminho))
    .sort()
    .map((caminho) => ({
      caminho,
      id: caminho.replace(/\.\w+$/, ""),
      texto: readFileSync(pasta + caminho, "utf8"),
    }));

export const paginas = () => lista(raiz, /\.md$/);
export const codigos = () => lista(raizCodigo, /\.(c|cpp|py|sh)$/);

/** Tudo o que a validação precisa. */
export const site = () => ({
  paginas: paginas(),
  codigos: codigos(),
  visuais: Object.keys(visuais),
  cses: JSON.parse(
    readFileSync(new URL("../src/dados/cses.json", import.meta.url), "utf8"),
  ),
});
