// freopen e arquivos
// custo: O(n)
// uso: Testar local com in.txt ou problema que exige arquivo.
#include "../base.h"
#pragma GCC diagnostic ignored "-Wunused-result"

// >>>
void abre_local(void) {
#ifdef LOCAL                        // compile com -DLOCAL em casa
    freopen("in.txt", "r", stdin);  // stdin passa a ser o arquivo
    freopen("out.txt", "w", stdout);
#endif
}

int copia_numeros(const char *de, const char *para) {
    // "r" ler, "w" sobrescrever, "a" anexar
    FILE *in = fopen(de, "r"), *out = fopen(para, "w");
    if (!in || !out) return -1;          // arquivo não existe / sem permissão
    int x, n = 0;
    while (fscanf(in, "%d", &x) == 1) {  // fscanf = scanf de um FILE*
        fprintf(out, "%d\n", 2 * x);     // fprintf = printf para um FILE*
        n++;
    }
    fclose(in); fclose(out);  // fecha (e descarrega o buffer)
    return n;
}

int salva_bin(const char *nome, const int *v, int n) {  // binário: grava os bytes crus
    FILE *f = fopen(nome, "wb");
    size_t ok = fwrite(v, sizeof *v, n, f);             // fwrite(ptr, tam, qtd, f)
    fclose(f);
    return (int)ok;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    abre_local();
    FILE* f = fopen("/tmp/maratona_a.txt", "w");
    fputs("1 2 3", f);
    fclose(f);
    CHECA(copia_numeros("/tmp/maratona_a.txt", "/tmp/maratona_b.txt") == 3);
    int v[] = {1, 2};
    CHECA(salva_bin("/tmp/maratona_c.bin", v, 2) == 2);
    remove("/tmp/maratona_a.txt");
    remove("/tmp/maratona_b.txt");
    remove("/tmp/maratona_c.bin");
}
#endif
