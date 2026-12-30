// Parênteses e notação pós-fixa
// custo: O(n)
// uso: Casar aberturas com fechamentos; avaliar expressão.
#include "../base.h"

// >>>
bool balanceado(const string &s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);  // abre: empilha
        else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;                  // fecha sem abrir
            char a = st.top(); st.pop();
            if ((c == ')' && a != '(') || (c == ']' && a != '[') || (c == '}' && a != '{'))
                return false;                              // par trocado
        }
    }
    return st.empty();  // sobrou abertura?
}

ll pos_fixa(const string &expr) {  // "3 4 + 2 *" = 14
    stack<ll> st;
    stringstream ss(expr);
    string tok;
    while (ss >> tok) {
        if (isdigit(tok[0])) { st.push(stoll(tok)); continue; }  // número: empilha
        ll b = st.top(); st.pop();  // operador: desempilha 2
        ll a = st.top(); st.pop();  // (a ordem importa em - e /)
        st.push(tok == "+" ? a + b : tok == "-" ? a - b : tok == "*" ? a * b : a / b);
    }
    return st.top();
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(balanceado("([]{})") && !balanceado("(]") && !balanceado("((") &&
          !balanceado(")"));
    CHECA(pos_fixa("3 4 + 2 *") == 14 && pos_fixa("7 2 -") == 5);
}
#endif
