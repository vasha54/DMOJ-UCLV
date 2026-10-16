/**
 * DMOJ - K-ésimo excluido
 * Temática: Búsqueda Binaria sobre la respuesta
 *
 * Idea: Dado un conjunto de números positivos (posiblemente con duplicados),
 * se debe encontrar el k-ésimo entero positivo que NO pertenece al conjunto.
 *
 * Para un valor x, la cantidad de enteros positivos ≤ x que NO están en el
 * conjunto es: f(x) = x - count_present_leq(x). Esta función es no decreciente.
 * El k-ésimo faltante es el menor x tal que f(x) >= k.
 *
 * Se ordenan y eliminan duplicados los números del conjunto. Para cada consulta
 * k, se hace búsqueda binaria en x ∈ [1, k + |conjunto|]. En cada paso se
 * calcula count_present_leq(mid) con upper_bound.
 *
 * Complejidad: O((n + q) log n).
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
#define MAX_N 200010
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;


signed main() {
    //OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int n, m, q, k, x, low, high, midle, cnt, missing;
    cin >> n >> q;

    set<int> s;
    for (int i = 0; i < n; ++i) {
        cin >> x;
        s.insert(x);
    }

    vector<int> vals(s.begin(), s.end());
    m = vals.size();

    while (q--) {
        cin >> k;

        low = 1;
        high = k + m;  

        while (low < high) {
            midle = (low + high) / 2;
            cnt = upper_bound(vals.begin(), vals.end(), midle) - vals.begin();
            missing = midle - cnt;

            if (missing >= k) {
                high = midle;
            } else {
                low = midle + 1;
            }
        }

        cout << low << ENDL;
    }
    
    return 0;
}