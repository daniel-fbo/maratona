// Friso da cidade no cabeçalho: a paisagem do portfólio em versão baixa. A
// semente fixa mantém o desenho igual. Ocupa 2560 x 44, com o horizonte em 44.
const LARGURA = 2560;
const BASE = 44;
let semente = 11;
const sorteio = () => (semente = (semente * 16807) % 2147483647) / 2147483647;
const n = (v: number) => Math.round(v * 10) / 10;
const retangulo = (x: number, y: number, w: number, h: number) =>
  `M${n(x)} ${n(y)}h${n(w)}v${n(h)}h${n(-w)}Z`;

let morro = `M0 ${BASE}`;
for (let x = 0; x <= LARGURA; x += 20)
  morro += `L${x} ${n(BASE - 15 - 7 * Math.sin(x / 190) - 3 * Math.sin(x / 67))}`;
morro += `L${LARGURA} ${BASE}Z`;

let predios = "";
let janelas = "";
for (let x = 8; x < LARGURA - 30;) {
  // Bairros altos espaçados; entre eles, casas baixas.
  const alto = Math.cos((x - 90) / 199) > 0.6;
  const largura = alto ? 11 + sorteio() * 13 : 15 + sorteio() * 15;
  const altura = alto ? 15 + sorteio() * 22 : 6 + sorteio() * 6;
  const topo = BASE - altura;
  if (alto) {
    predios += retangulo(x, topo, largura, altura);
    for (let y = topo + 4; y < BASE - 5; y += 6)
      for (let j = x + 3; j < x + largura - 4; j += 5)
        if (sorteio() < 0.4) janelas += retangulo(j, y, 2, 2.8);
  } else {
    predios += `M${n(x - 2)} ${n(topo)}L${n(x + largura / 2)} ${n(topo - 5)}L${n(x + largura + 2)} ${n(topo)}V${BASE}H${n(x - 2)}Z`;
  }
  x += largura + (alto ? 1 + sorteio() * 3 : 6 + sorteio() * 14);
}

export const friso = { morro, predios, janelas };
