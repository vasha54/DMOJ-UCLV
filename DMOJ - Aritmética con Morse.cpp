/**
 * DMOJ - Aritmética con Morse
 * Temática: Cadenas, Evaluación de expresiones, Pila
 *
 * Idea: Cada número Morse es una secuencia de los caracteres '.', ':', '-', '='
 * con valores 1, 2, 5 y 10 respectivamente. El valor de un número Morse es la
 * suma de los valores de sus caracteres.
 *
 * La expresión Morse intercala números y operadores '+' y '*', con la
 * precedencia habitual: '*' tiene mayor prioridad que '+', y ambos son
 * asociativos por la izquierda.
 *
 * Para evaluar la expresión se usa el algoritmo clásico de dos pilas:
 *   - Una pila para los números (valores de los números Morse).
 *   - Una pila para los operadores.
 *
 * Se recorre la expresión carácter a carácter:
 *   - Si es un carácter de número Morse, se acumula su valor hasta terminar
 *     el token y se apila.
 *   - Si es un operador, mientras el operador en la cima de la pila tenga
 *     prioridad mayor o igual, se aplica; luego se apila el nuevo operador.
 *
 * Al final, se aplican los operadores restantes.
 *
 * Complejidad: O(L), donde L es la longitud de la expresión.
 */

#include <bits/stdc++.h>

#define ENDL '\n'
#define OPTIMIZAR_IO ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define PRESICION(x) cout.setf(ios::fixed,ios::floatfield); cout.precision(x);

#ifdef LOCAL
    #define READ_FILE freopen("Input.txt","r",stdin);
    #define WRITE_FILE freopen("Output.txt","w",stdout);
#else
    #define READ_FILE
    #define WRITE_FILE
#endif
#define int long long
#define REP(x) for(int i=0;i<x;i++)
#define FOR(i,c) for(__typeof((c).begin())i=(c).begin();i!=(c).end();++i)
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define pii pair<int,int>
#define tiii tuple<int,int,int>
#define MAX_N 200005
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

bool delim(char c) { return c == ' '; }
bool is_op(char c) { return c == '+' || c == '*' ;}
bool is_morse(char c){ return (c == '=' || c == '-' || c == '.' || c == ':' );}

int priority(char op) {
    if (op == '+') return 1;
    if (op == '*') return 2;
    return -1;
}

void process_op(stack<int>& st, char op) {
    int r = st.top(); st.pop();
    int l = st.top(); st.pop();
    switch (op) {
        case '+': st.push(l + r); break;
        case '*': st.push(l * r); break;
    }
}

int evaluate(string& s) {
    stack<int> st;
    stack<char> op;
    for (int i = 0; i < (int)s.size(); i++) {
        if (delim(s[i])) continue;
        
        if (s[i] == '(') { op.push('(');} 
        else if (s[i] == ')') {
            while (op.top() != '(') {
                process_op(st, op.top());
                op.pop();
            }
            op.pop();
        } else if (is_op(s[i])) {
            char cur_op = s[i];
            while (!op.empty() && priority(op.top()) >= priority(cur_op)) {
                process_op(st, op.top());
                op.pop();
            }
            op.push(cur_op);
        } else {
            int number = 0;
            while (i < (int)s.size() && is_morse(s[i])){
                char v = s[i++];
                switch (v){
                    case '.': number = number + 1; break;
                    case ':': number = number + 2; break;
                    case '-': number = number + 5; break;
                    case '=': number = number + 10; break;
                }
                
            }
            --i;
            st.push(number);
        }
    }
    while (!op.empty()) {
        process_op(st, op.top());
        op.pop();
    }
    return st.top();
}


signed main() {
    // OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int noperators;
    string expression;
    cin>>noperators;
    getchar();
    getline(cin,expression);
    cout<<evaluate(expression)<<ENDL;
    
    return 0;
}