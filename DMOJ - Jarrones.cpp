/**
 * DMOJ - Jarrones
 * Temática: Matemáticas, Construcción directa
 *
 * Idea: Se tienen n jarrones y tres vitrinas. Cada vitrina debe tener al menos
 * un jarrón y las tres cantidades deben ser diferentes entre sí.
 *
 * La suma mínima que se puede formar con tres enteros positivos distintos es:
 *     1 + 2 + 3 = 6
 * Por tanto, si n < 6, no existe solución y se imprime "0 0 0".
 *
 * Si n >= 6, siempre se puede usar la distribución:
 *     1, 2, n-3
 * Como n >= 6, se tiene n-3 >= 3, por lo que los tres números son positivos
 * y distintos entre sí.
 *
 * Complejidad: O(1).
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
    int n;
    cin >> n;

    if (n < 6) {
        cout << "0 0 0" << ENDL;
    } else {
        cout << 1 << ' ' << 2 << ' ' << n - 3 << ENDL;
    }
    return 0;
}