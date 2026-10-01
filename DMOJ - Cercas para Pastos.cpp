/**
 * DMOJ - Cercas para Pastos
 * Temática: Suma de prefijo, Fuerza bruta
 *
 * Idea: Se busca el subarreglo contiguo más largo cuya suma tenga el menor
 * valor absoluto. Si hay empate, se elige el de mayor longitud; si aún hay
 * empate, el de menor índice de inicio.
 *
 * Con N ≤ 3000, una solución O(N²) es suficiente:
 * 1. Calcular sumas prefijo dp[i] = suma de los primeros i elementos.
 * 2. Para cada par (i, j) con 1 ≤ i ≤ j ≤ N:
 *      suma = |dp[j] - dp[i-1]|
 *      longitud = j - i + 1
 *    Actualizar la mejor respuesta si:
 *      - suma < mejor_suma, o
 *      - suma == mejor_suma y longitud > mejor_longitud, o
 *      - suma == mejor_suma y longitud == mejor_longitud e i < mejor_i.
 * 3. Imprimir i, j y la suma absoluta.
 *
 * Como i recorre de menor a mayor y j también, en caso de empate total se
 * conserva automáticamente el menor i (el primero encontrado). Basta con
 * no actualizar si no se mejora estrictamente.
 *
 * Complejidad: O(N²) tiempo, O(N) espacio. Con N ≤ 3000, ~9·10⁶ operaciones.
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
    //OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    int n, answer= LLONG_MAX, ixd=0, jxd=0, sum;
    cin>>n;
    vector<int> dp(n+1,0), values(n+1);
    for(int i=1;i<=n;i++){
        cin>>values[i];
        dp[i]=values[i]+dp[i-1];
    }

    for(int i=1;i<=n;i++){
        for(int j=i;j<=n;j++){
            sum = llabs(dp[j] - dp[i-1]);
            if(sum < answer){
                answer = sum;
                ixd = i;
                jxd = j;
            }else if(sum == answer && abs(j-i+1) > abs(jxd-ixd+1)) {
                ixd = i;
                jxd = j;
            }
        }
    }

    cout<<ixd<<" "<<jxd<<" "<<answer<<ENDL;
    return 0;
}