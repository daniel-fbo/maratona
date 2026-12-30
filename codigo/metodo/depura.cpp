// Imprimir para depurar
// custo: O(n)
// uso: Ver o valor de variáveis e vetores sem sujar a saída.
// cuidado: Escreve em cerr: o juiz só lê o cout, mas cerr demais ainda gasta tempo.
#include "../base.h"

// >>>
template <class T, class... R, template <class...> class C>
void mostra(const C<T, R...> &v);
template <class T> void mostra(const T &x) { cerr << x; }
void mostra(const string &s) { cerr << '"' << s << '"'; }
template <class A, class B> void mostra(const pair<A, B> &p) {
    cerr << '('; mostra(p.first); cerr << ", "; mostra(p.second); cerr << ')';
}
template <class T, class... R, template <class...> class C>
void mostra(const C<T, R...> &v) {
    cerr << '{';
    int i = 0;
    for (auto &x : v) { if (i++) cerr << ", "; mostra(x); }
    cerr << '}';
}
#ifdef LOCAL                             // compile com -DLOCAL em casa
#define dbg(x) cerr << __LINE__ << ": " #x " = ", mostra(x), cerr << '\n'
#else
#define dbg(x)                           // no juiz some
#endif
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    ostringstream os;
    auto *antes = cerr.rdbuf(os.rdbuf());
    mostra(vector<pair<int, string>>{{1, "a"}, {2, "b"}});
    mostra(map<int, vector<int>>{{3, {4, 5}}});
    cerr.rdbuf(antes);
    CHECA(os.str() == "{(1, \"a\"), (2, \"b\")}{(3, {4, 5})}");
    int x = 3;
    dbg(x);
    CHECA(x == 3);
}
#endif
