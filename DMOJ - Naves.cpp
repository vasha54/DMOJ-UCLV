/**
 * DMOJ - Naves
 * Temática: Greedy, Cadenas en un poset, Best Fit con multiset
 *
 * Idea: Dos naves A (exterior) y B (interior) pueden compartir una bahía si y
 * solo si t_A >= t_B + 2. Por tanto, cada bahía es una cadena de tiempos
 * estrictamente decreciente donde cada paso baja al menos 2.
 *
 * Algoritmo greedy "Best Fit":
 *   1. Ordenar los tiempos de mayor a menor.
 *   2. Mantener un multiset con el ÚLTIMO valor de cada cadena (bahía).
 *   3. Para cada tiempo v en ese orden:
 *        - Si el MAYOR último del multiset cumple último >= v + 2, colocar v
 *          en esa cadena (borrar ese último e insertar v).
 *        - En caso contrario, no existe ningún último válido, por lo que se
 *          crea una nueva cadena con último = v.
 *   4. La respuesta es el tamaño final del multiset (número de bahías).
 *
 * Justificación del Best Fit:
 *   Al procesar de mayor a menor, cada v nuevo es más restrictivo (necesita
 *   un último aún mayor). Si existe al menos un último válido (>= v+2),
 *   entonces el mayor de todos ellos también es válido. Elegirlo y eliminarlo
 *   preserva los últimos más pequeños (que también son válidos para este v)
 *   para los v futuros, que serán aún más pequeños. Esto evita desperdiciar
 *   cadenas y minimiza el número total creado.
 *
 * Equivalencia con Dilworth:
 *   El greedy implementa una descomposición en cadenas del poset definido por
 *   A <= B si t_A >= t_B + 2. Por el teorema de Dilworth, el mínimo número de
 *   cadenas coincide con el tamaño máximo de una anticadena:
 *        max_v ( freq[v] + freq[v + 1] ).
 *   Por eso la respuesta también puede calcularse con esa fórmula, pero el
 *   greedy además permite reconstruir las asignaciones.
 *
 * Complejidad: O(n log n) por el ordenamiento y las operaciones en multiset.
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

signed main() {
    // OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int n;
    cin >> n;

    vector<int> t(n);
    for (int i = 0; i < n; ++i) cin >> t[i];

    sort(t.rbegin(), t.rend());

    multiset<int> chains; 

    for (long long v : t) {
        if (!chains.empty() && *chains.rbegin() >= v + 2) {
            chains.erase(prev(chains.end()));
            chains.insert(v);
        } else {
            chains.insert(v);
        }
    }

    cout << chains.size() << ENDL;
    
    return 0;
}