/**
 * DMOJ - Maximum Xor Subset
 * Temática: Álgebra lineal sobre GF(2), Base lineal (XOR basis), Greedy
 *
 * Idea:
 *   Se desea el máximo valor posible de:
 *       a_i1 XOR a_i2 XOR ... XOR a_ik
 *   sobre todos los subconjuntos del arreglo.
 *
 *   El conjunto de todos los XOR de subconjuntos forma un espacio vectorial
 *   sobre GF(2). Para representarlo se construye una base lineal:
 *
 *       basis[b] = vector de la base cuyo bit más significativo es b
 *
 *   Inserción de un número x:
 *       para b desde LOG-1 hasta 0:
 *           si x no tiene el bit b: continuar
 *           si basis[b] está vacío: basis[b] = x; terminar
 *           si no: x = x XOR basis[b]
 *
 *   Una vez construida la base, para maximizar el XOR se recorre de mayor a
 *   menor bit y se toma basis[b] si al hacerlo el valor aumenta:
 *
 *       ans = 0
 *       para b desde LOG-1 hasta 0:
 *           si (ans XOR basis[b]) > ans:
 *               ans = ans XOR basis[b]
 *
 *   Esto funciona porque basis[b] tiene su bit más alto en b, por lo que
 *   al procesar bits de mayor a menor se decide de forma óptima cada bit.
 *
 *   El subconjunto vacío produce XOR 0. Como todo XOR es no negativo, el
 *   máximo calculado ya considera ese caso.
 *
 * Complejidad:
 *   O(n * LOG) en tiempo y O(LOG) en memoria, con LOG ≈ 60 para long long.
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
#define MAX_N 2000
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAXN << 2
#define MOD  100999
#define MID (right+left)/2
#define OO 4000000000000000000
#define LOG 64

using namespace std;


signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int bits[LOG] = {0};

    int n, answer = 0 , x;
    cin >> n;
    
    for (int i = 0; i < n; ++i) {
        cin >> x;
        for (int b = LOG - 1; b >= 0; --b) {
            if (((x >> b) & 1LL) == 0) continue;

            if (bits[b] == 0) {
                bits[b] = x;
                break;
            }
            x ^= bits[b];
        }
    }

    for (int b = LOG - 1; b >= 0; --b) {
        if ((answer ^ bits[b]) > answer) {
            answer ^= bits[b];
        }
    }

    cout << answer << ENDL;
    return 0;
}