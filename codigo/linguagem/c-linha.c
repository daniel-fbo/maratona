// Linha de tamanho desconhecido
// custo: O(n)
// uso: Linha sem limite, sem getline.
#include "../base.h"

// >>>
char *le_linha(FILE *f) {
    size_t cap = 64, n = 0;
    char *s = malloc(cap);
    int c;
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (n + 1 == cap) s = realloc(s, cap *= 2);  // dobra quando encher
        s[n++] = (char)c;
    }
    if (c == EOF && n == 0) { free(s); return NULL; }  // nada lido: fim
    s[n] = '\0';
    return s;                                          // quem chama dá free
}

char *duplica(const char *s) {        // = strdup (padrão só a partir do C23)
    char *d = malloc(strlen(s) + 1);  // +1 pelo '\0'
    return strcpy(d, s);
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    FILE* f = tmpfile();
    fputs("uma linha\nfim", f);
    rewind(f);
    char *a = le_linha(f), *b = le_linha(f), *d = duplica(a);
    CHECA(!strcmp(a, "uma linha") && !strcmp(b, "fim") && le_linha(f) == NULL &&
          !strcmp(d, a));
    free(a);
    free(b);
    free(d);
    fclose(f);
}
#endif
