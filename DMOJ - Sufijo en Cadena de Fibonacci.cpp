/**
 * COJ - Sufijo en Cadena de Fibonacci
 * Temática: String, Generación de Fibonacci, Comparación de sufijos
 *
 * Idea:
 *   Se definen las cadenas de Fibonacci con F1 = f0, F2 = f1 y, para k >= 3:
 *          F_k = F_{k-1} + F_{k-2}.
 *   Se debe encontrar el mayor k tal que F_k sea sufijo de la cadena S.
 *
 *   Como las longitudes de F_k crecen exponencialmente (F_k ~ φ^k), solo hay
 *   O(log |S|) términos con longitud menor o igual a |S|. Por tanto, se pueden
 *   generar las cadenas una a una hasta que su longitud supere |S|, y en cada
 *   paso comprobar si la cadena generada es sufijo de S.
 *
 *   La comprobación de sufijo se hace comparando los últimos |F_k| caracteres
 *   de S con F_k. Para evitar copias innecesarias, se puede usar
 *   S.compare(pos, len, F_k) == 0, donde pos = |S| - |F_k|.
 *
 *   Si ninguna cadena (incluyendo F1 y F2) es sufijo, la respuesta es 0.
 *
 * Complejidad:
 *   - Generación de cadenas: O(|S|) en total, pues la suma de longitudes de
 *     los términos generados hasta superar |S| es geométrica.
 *   - Comprobación de sufijos: O(|S|) en total por el mismo motivo.
 *   - Espacio: O(|S|) para almacenar S y las dos últimas cadenas de Fibonacci.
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

using namespace std;


signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    string f0,f1,S,f2;
    cin>>f0>>f1;
    int N, K, answer=0;
    cin>>N;
    for(int i=0;i<N;i++){
        char t;
        cin>>t;
        S.push_back(t);
    }

    reverse(S.begin(), S.end());

    f2 = f0 + f1;

    if(f0==S.substr(0, f0.size())) 
        answer=1;
    if(f1==S.substr(0, f1.size())) 
        answer=2;
    K = 3;
    do{
        if (f2==S.substr(0, f2.size())) {
            answer=max(answer, K);
        }
        K++;
        f0 = f1;
        f1 = f2;
        f2 = f0 + f1;
    }while(f2.size()<=S.size());

    cout<<answer<<ENDL;

    return 0;
}