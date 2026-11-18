/**
 * DMOJ - Competencia en una carrera
 * Temática: Ad-Hoc, Reconstrucción por inserción
 *
 * Idea: Para cada competidor i, a[i] indica cuántos competidores lo
 * sobrepasaron. Un competidor j solo puede sobrepasar a i si j > i.
 *
 * Se reconstruye el orden final procesando los competidores de mayor a menor.
 * Al procesar i, ya están colocados todos los competidores mayores que i en
 * una lista que representa su orden final. El competidor i debe quedar
 * exactamente después de a[i] de ellos, porque esos son los únicos que
 * pudieron adelantarlo. Por eso se inserta i en la posición a[i] de la lista.
 *
 * Complejidad: O(1), pues solo hay 4 competidores.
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

int manhattan(pair<int,int> a, pair<int,int> b) {
    return abs(a.first - b.first) + abs(a.second - b.second);
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int a[5];
    for (int i = 1; i <= 4; ++i) {
        cin >> a[i];
    }

    vector<int> orden;

    
    for (int i = 4; i >= 1; --i) {
        orden.insert(orden.begin() + a[i], i);
    }

    for (int i = 0; i < 4; ++i) {
        if (i) cout << ' ';
        cout << orden[i];
    }
    cout << ENDL;

    return 0;
}