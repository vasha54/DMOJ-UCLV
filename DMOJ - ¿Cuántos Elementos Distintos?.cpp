/**
 * DMOJ - ¿Cuántos Elementos Distintos?
 * Temática: Contribución por posición, Última ocurrencia
 *
 * Idea: Se desea calcular
 *      sum_{1 <= l <= r <= n} distinct(l, r)
 * donde distinct(l, r) es la cantidad de valores diferentes en a[l..r].
 *
 * En lugar de recorrer todos los subarreglos, contamos cuántas veces
 * contribuye cada posición i al total. Si consideramos que cada valor
 * se cuenta por su primera aparición dentro del subarreglo, entonces la
 * posición i aporta 1 a todos los subarreglos [l, r] tales que:
 *      l <= i <= r
 *      l > prev[i]
 * donde prev[i] es la posición anterior en la que aparece el mismo valor
 * (0 si no existe).
 *
 * Por lo tanto, el número de subarreglos en los que i es la primera
 * aparición de su valor es:
 *      (i - prev[i]) * (n - i + 1)
 *
 * La respuesta es la suma de esta cantidad sobre todos los i.
 *
 * Complejidad: O(n) esperado usando unordered_map para guardar la última
 * posición de cada valor. Espacio O(n).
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
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int n;
    cin >> n;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    unordered_map<long long, int> last;
    last.reserve(n * 2);

    long long ans = 0;

    for (int i = 1; i <= n; ++i) {
        int prev = 0;
        auto it = last.find(a[i]);
        if (it != last.end()) prev = it->second;

        ans += 1LL * (i - prev) * (n - i + 1);

        last[a[i]] = i;
    }

    cout << ans << ENDL;
    
    return 0;
}