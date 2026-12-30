// string no dia a dia
// custo: O(n)
// uso: Recortar, procurar, converter e ordenar letras.
#include "../base.h"

int main() {
    // >>>
    string s = "algoritmo";
    char primeiro = s[0];                 // 'a'
    s += "s";                             // concatena: "algoritmos"
    string sub = s.substr(2, 4);          // a partir da posição 2, 4 chars: "gori"
    size_t p = s.find("rit");             // posição ou string::npos
    bool tem = s.find("xyz") != string::npos;
    int n = stoi("123");                  // string -> int (stoll para ll)
    string t = to_string(456);            // int -> string
    for (char &ch : s) ch = toupper(ch);  // percorre alterando (&)
    int dig = '7' - '0';                  // char dígito -> número
    char letra = 'a' + 3;                 // 'd'
    string r(s.rbegin(), s.rend());       // invertida
    bool pal = (s == r);                  // == compara o conteúdo (diferente do C!)
    sort(s.begin(), s.end());             // letras em ordem
    string rep(3, 'x');                   // "xxx"
    // <<<
    CHECA(primeiro == 'a' && sub == "gori" && p == 4 && !tem && n == 123 && t == "456");
    CHECA(dig == 7 && letra == 'd' && !pal && rep == "xxx");
}
