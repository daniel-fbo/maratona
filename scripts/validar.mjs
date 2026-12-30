import { problemas } from "../src/regras.mjs";
import { codigos, paginas, site } from "./paginas.mjs";

const lista = problemas(site());
if (lista.length) {
  console.error(lista.join("\n"));
  console.error(`\n${lista.length} problemas.`);
  process.exit(1);
}
console.log(
  `${paginas().length} páginas e ${codigos().length} códigos certos.`,
);
