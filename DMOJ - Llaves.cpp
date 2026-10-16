/**
 * DMOJ - Llaves
 * Temática: Pila monótona (Greedy)
 *
 * Idea: Dado un número de N dígitos y un entero K, se deben eliminar
 * exactamente K dígitos para obtener el mayor número posible. La longitud
 * del resultado será N - K.
 *
 * Para maximizar el número, los dígitos más significativos (los de la
 * izquierda) deben ser lo más grandes posible. Se utiliza una pila monótona
 * decreciente:
 *   - Se recorre cada dígito c del número original.
 *   - Mientras la pila no esté vacía, aún queden eliminaciones (K > 0) y
 *     el tope de la pila sea menor que c, se extrae el tope (se elimina ese
 *     dígito) y se decrementa K.
 *   - Se apila c.
 *   - Si al final del recorrido aún K > 0, se eliminan los últimos K dígitos
 *     (los menos significativos que quedaron al final).
 *
 * La pila contendrá los dígitos del número máximo, en orden. Se imprime
 * la secuencia resultante.
 *
 * Complejidad: O(N), ya que cada dígito se inserta y se extrae a lo sumo
 * una vez. N y K hasta 5·10^5.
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
#define MAX_N 1010
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int N, K;
    cin >> N >> K;
    string s;
    cin >> s;

    string res;
    for (char c : s) {
        while (K > 0 && !res.empty() && res.back() < c) {
            res.pop_back();
            --K;
        }
        res.push_back(c);
    }

    while (K > 0 && !res.empty()) {
        res.pop_back();
        --K;
    }

    cout << res << ENDL;
    return 0;
}