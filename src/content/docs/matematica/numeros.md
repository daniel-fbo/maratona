---
title: Teoria dos números
description: Módulo, primos, fatoração, divisores, MDC e sistemas de restos.
---

## Módulo

| Conta | Escreva |
| --- | --- |
| a + b | `(a + b) % M` |
| a - b | `(a - b + M) % M` |
| a · b | `a * b % M`, com `ll` e M até 3 · 10⁹ |
| a / b | `a * inv(b) % M`, com M primo |
| aᵇ com b enorme | Expoente módulo M - 1 (M primo, a não múltiplo de M) |

<codigo id="matematica/modular" />

M sem ser primo? O inverso só existe se mdc(b, M) = 1: use o [MDC estendido](#mdc-e-equações).

## Primos

<codigo id="matematica/crivo" />

Com o menor fator de cada número, fatorar é dividir repetidamente: O(log n).

| Até | Primos | Maior número de divisores |
| --- | --- | --- |
| 10³ | 168 | 32 |
| 10⁶ | 78 498 | 240 |
| 10⁹ | 50 847 534 | 1344 |
| 10¹² | – | 6720 |
| 10¹⁸ | – | 103 680 |

Regra: perto de n, cerca de 1 em cada ln n é primo.

## Fatorar

<codigo id="matematica/fatoracao" />

<codigo id="matematica/divisores" />

<codigo id="matematica/primo-grande" fechado />

| Tamanho | Use |
| --- | --- |
| Muitos números até 10⁷ | Crivo com menor fator |
| Um número até 10¹⁴ | Divisão até a raiz |
| Muitos números até 10¹² | Só pelos primos até 10⁶ (são 78 498) |
| Até 10¹⁸ | Pollard rho |

**Contar divisores de todos até n:** `for d, for m múltiplo de d: cnt[m]++`. É O(n log n), a soma harmônica.

## MDC e equações

<codigo id="matematica/mdc-estendido" />

| Fato | Uso |
| --- | --- |
| mdc(a, b) = mdc(b, a mod b) | Euclides, O(log) |
| mdc · mmc = a · b | mmc: `a / gcd(a, b) * b`, dividindo antes |
| mdc(a, b, c) = mdc(mdc(a, b), c) | Prefixo de MDC só muda O(log) vezes |
| ax + by = c tem solução se mdc(a, b) divide c | Medir com jarros, saltos |
| a e b coprimos: maior valor que não se forma é ab - a - b | Moedas de dois valores |
| mdc de Fibonacci: mdc(F(a), F(b)) = F(mdc(a, b)) | Questões com Fibonacci |

## Restos combinados

<codigo id="matematica/crt" />

## Fermat e Euler

| Teorema | Diz |
| --- | --- |
| Fermat | a^(p-1) ≡ 1 (mod p), p primo que não divide a |
| Euler | a^φ(m) ≡ 1 (mod m), com a e m coprimos |
| Wilson | (p - 1)! ≡ -1 (mod p) só se p é primo |
| Lucas | C(n, k) mod p pequeno: produto das combinações dos dígitos na base p |

## Treino

<treino cses="1095 1712 1713 1081 1082 2182 2417 3396 2185" />
