/**
 * DMOJ - La secuencia correcta
 * Temática: Matemáticas, Conteo por bloques
 *
 * Idea: La secuencia se forma concatenando 1, 2, 3, ..., N. No es necesario
 * construirla. Se agrupan los números según la cantidad de dígitos que tienen:
 *
 *   - Números de 1 dígito:     1 .. 9           (9 números)
 *   - Números de 2 dígitos:   10 .. 99          (90 números)
 *   - Números de 3 dígitos:  100 .. 999         (900 números)
 *   - ...
 *
 * Para un bloque de números con d dígitos, el rango es:
 *      [10^(d-1), 10^d - 1]
 *
 * Si N cae dentro de ese bloque, se toman solo hasta N.
 * La cantidad de números del bloque es:
 *      cnt = min(N, 10^d - 1) - 10^(d-1) + 1
 *
 * Cada uno aporta d dígitos, por lo que se suma cnt * d al total.
 *
 * Complejidad: O(log10 N), pues se recorre un bloque por cada cantidad de
 * dígitos de N. Con N <= 10^8, son a lo sumo 9 iteraciones.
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

int countDigits(int N) {
    int total = 0;
    int start = 1;   
    int len = 1;           

    while (start <= N) {
        int end = start * 10 - 1;  
        if (end > N) end = N;

        long long cnt = end - start + 1; 
        total += cnt * len;          

        start *= 10;
        ++len;
    }

    return total;
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int N;
    cin >> N;
    cout << countDigits(N) << ENDL;

    return 0;
}