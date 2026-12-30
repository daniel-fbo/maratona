// Essencial de string.h
// custo: O(n)
// uso: Copiar, comparar, concatenar e procurar em C.
// cuidado: strlen dentro da condição do for torna o laço O(n²).
#include "../base.h"

// >>>
void demo_strings(void) {
    char a[32] = "algoritmo";            // editável, cabe até 31 letras + '\0'
    const char *lit = "grafo";           // literal: NÃO escreva em lit[0]
    size_t n = strlen(a);                // 9 (não conta o '\0'); O(n), não chame no for!
    char b[32];
    strcpy(b, a);                        // copia (b precisa caber!)
    strncpy(b, lit, sizeof b - 1);       // versão com limite...
    b[sizeof b - 1] = '\0';              // ...que pode não pôr '\0': garanta
    strcat(b, "s");                      // concatena: "grafos"
    int c = strcmp(a, b);                // <0, 0, >0 (ordem lexicográfica); == compara ENDEREÇO
    char *p = strchr(a, 'r');            // 1ª ocorrência do char (ou NULL)
    char *q = strstr(a, "rit");          // 1ª ocorrência da substring (ou NULL)
    for (char *t = a; *t; t++)           // percorrer até o '\0'
        if (*t >= 'a' && *t <= 'z') *t -= 'a' - 'A';  // maiúscula (ou use toupper)
    (void)n; (void)c; (void)p; (void)q;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    demo_strings();
}
#endif
