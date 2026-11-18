/**
 * DMOJ - Fotografías
 * Temática: Greedy, Cobertura de intervalos, Minimum Points to Stab Intervals
 *
 * Idea: Se tienen N fanáticos en una fila y K pares hostiles que no pueden
 * aparecer juntos en una foto. Cada par (a,b) con a<b obliga a que exista al
 * menos un corte en [a, b-1]. Necesitamos el mínimo número de cortes que
 * intersecten todos esos intervalos. Ordenando por extremo derecho ascendente
 * y eligiendo el extremo derecho del primer intervalo no cubierto, se obtiene
 * el mínimo. Si hay C cortes, se necesitan C+1 fotos.
 *
 * Truco para evitar comparador personalizado:
 *   Se almacena cada intervalo como (r, l) en lugar de (l, r). El orden
 *   natural de std::pair ordena por el primer elemento (r) y luego por el
 *   segundo (l), que es exactamente lo que se necesita: extremo derecho
 *   ascendente y, a igual derecho, extremo izquierdo ascendente.
 *
 * Complejidad: O(K log K) por el ordenamiento. Con K <= 1000 es inmediato.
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
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int N, K, a, b;
    cin >> N >> K;

    vector<pii> intervals;
    intervals.reserve(K);

    for (int i = 0; i < K; ++i) {
        cin >> a >> b;
        if (a > b) swap(a, b);
        intervals.push_back({b - 1, a}); 
    }

    sort(intervals.begin(), intervals.end());

    int lastCut = -1;
    int cuts = 0;

    for (auto &p : intervals) {
        int r = p.first;   
        int l = p.second;  

        if (lastCut < l || lastCut > r) {
            lastCut = r;      
            ++cuts;
        }
    }

    cout << cuts + 1 << ENDL;

    return 0;
}