/**
 * DMOJ - Secuencias 1 2 1 3 1 2 1
 * Recursión / Construcción de secuencias
 *
 * Idea: La secuencia S se define recursivamente:
 *   S(1) = [1]
 *   S(n) = S(n-1)  +  [n]  +  S(n-1)   para n ≥ 2
 *
 * Es decir, para obtener S(n) se imprime S(n-1), luego el valor n, y de
 * nuevo S(n-1). Esto genera una secuencia tipo in-orden de un árbol binario
 * completo simétrico.
 *
 * La función solve(n) implementa directamente esta recursión:
 *   - Si n == 1: imprime 1 (sin espacios adicionales alrededor).
 *   - Si n > 1:
 *         solve(n-1)          // primera copia de S(n-1)
 *         cout << " " << n << " "  // valor central n
 *         solve(n-1)          // segunda copia de S(n-1)
 *
 * De esta forma, los espacios quedan correctamente ubicados entre todos los
 * números. La longitud de S(n) es 2^n - 1, por lo que la complejidad temporal
 * y el tamaño de salida son O(2^n). Para los límites habituales de este
 * problema (n ≤ 20 aproximadamente) es suficiente.
 */

#include <bits/stdc++.h>
#include <bitset>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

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
#define REP(x) for(int i=1;i<=x;i++)
#define int long long
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define MAX_N 110
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD 1000000007
#define OFFSET 200
#define INF 1e18
#define INF_NEG -1e18
#define pii pair<int,int>
#define tiib tuple<int,int,bool>
#define tiii tuple<int,int,int>
#define midle (left+right)/2   

using namespace std;
using namespace __gnu_pbds;


int mov_r[] = { 0, 0, 1,-1};
int mov_c[] = { 1,-1, 0, 0};

void solve(int n){
    if(n==1){
        cout<<1;
    }
    else{
        solve(n-1);
        cout<<" "<<n<<" ";
        solve(n-1);
    }
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int n;
    cin >> n;
    solve(n);
    cout<<ENDL;
    
    return 0; 
}