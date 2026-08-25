/**
 * DMOJ - Escógelo
 * Temática: Programación Dinámica de intervalos
 *
 * Idea: Dada una lista de N enteros positivos, se puede eliminar cualquier
 * número que no sea el primero ni el último. Al eliminar un número, la
 * puntuación aumenta en (número eliminado + sus vecinos actuales). El juego
 * termina cuando solo quedan dos números (los extremos originales).
 *
 * Este problema es una variante de "Burst Balloons". Definimos:
 *   dp[i][j] = máxima puntuación que se puede obtener al eliminar todos los
 *              elementos entre los índices i y j (excluyendo i y j),
 *              considerando que i y j permanecen como límites.
 *
 * Para un intervalo (i, j), el último elemento en ser eliminado, digamos k
 * (i < k < j), tendrá como vecinos a i y j en ese momento. Por tanto, su
 * aportación final será nums[i] + nums[k] + nums[j].
 * Antes de eliminar k, ya se habrán eliminado todos los elementos entre i y
 * k, y entre k y j, con puntuaciones dp[i][k] y dp[k][j].
 *
 * Recurrencia:
 *   dp[i][j] = max_{i<k<j} (dp[i][k] + dp[k][j] + nums[i] + nums[k] + nums[j])
 *
 * Caso base: dp[i][i+1] = 0 (no hay elementos entre índices consecutivos).
 *
 * La respuesta se encuentra en dp[1][N] si usamos índices 1..N.
 * Si N ≤ 2, la respuesta es 0.
 *
 * Complejidad: O(N³) en tiempo, O(N²) en espacio. Con N ≤ 300 es aceptable.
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



signed main()
{
    PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int N;
    cin >> N;
    vector<int> nums(N + 1); 

    for (int i = 1; i <= N; i++) {
        cin >> nums[i];
    }

    if(N<= 2) cout<<0<<ENDL;
    else{
        vector<vector<int>> dp(N + 1, vector<int>(N + 1, 0));

        for (int len = 2; len <= N; len++) {
            for (int i = 1; i + len <= N; i++) {
                int j = i + len;
                for (int k = i + 1; k < j; k++) {
                    int score = dp[i][k] + dp[k][j] + nums[i] + nums[k] + nums[j];
                    dp[i][j] = max(dp[i][j], score);
                }
            }
        }

        cout << dp[1][N] << ENDL;
    }
    
    return 0; 
}