/**
 * DMOJ - Pezuña, papel y tijeras
 * Temática: Programación Dinámica
 *
 * Idea: Bessie conoce los movimientos de FJ en N rondas (H, P, S). Puede
 * cambiar su propio movimiento a lo sumo K veces (0 ≤ K ≤ 20). Se busca
 * la máxima cantidad de victorias que puede conseguir.
 *
 * DP: dp[i][j][m] = máximo de victorias en las primeras i rondas, habiendo
 * cambiado de movimiento exactamente j veces y terminando con el movimiento m
 * (0=H, 1=P, 2=S).
 * - Inicializar todo como -inf (inaccesible).
 * - Para i=1: dp[1][0][m] = victoria(m, oponente[1]).
 * - Para i=2..N:
 *   dp[i][j][m] = max( dp[i-1][j][m] , max_{m' != m} dp[i-1][j-1][m'] )
 *                 + victoria(m, oponente[i]).
 *   (Para j=0 solo se permite la primera opción, sin cambio).
 * Optimización de espacio: se usan dos matrices de tamaño (K+1)×3.
 * Complejidad O(N*K*3). N ≤ 1e5, K ≤ 20 → ~6e6 operaciones.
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
#define MAX_N 310
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD  1234567891LL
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

int win[3][3] = {
    // H=0, P=1, S=2
    //  opponent: H  P  S
    {0, 0, 1},  
    {1, 0, 0},  
    {0, 1, 0} 
};

int to_int(char c) {
    if (c == 'H') return 0;
    if (c == 'P') return 1;
    return 2; // 'S'
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    int N, K;
    cin >> N >> K;
    vector<int> opp(N+1);
    for (int i = 1; i <= N; ++i) {
        char c; cin >> c;
        opp[i] = to_int(c);
    }

    vector<vector<int>> dp(K+1, vector<int>(3, INF_NEG));
    vector<vector<int>> ndp(K+1, vector<int>(3, INF_NEG));

    for (int m = 0; m < 3; ++m) {
        dp[0][m] = win[m][opp[1]]; 
    }

    for (int i = 2; i <= N; ++i) {
        for (int j = 0; j <= K; ++j)
            fill(ndp[j].begin(), ndp[j].end(), INF_NEG);

        for (int j = 0; j <= K; ++j) {
            for (int m = 0; m < 3; ++m) {
                if (dp[j][m] == INF_NEG) continue;
                int val = dp[j][m] + win[m][opp[i]];
                if (val > ndp[j][m]) ndp[j][m] = val;
                if (j < K) {
                    for (int m2 = 0; m2 < 3; ++m2) {
                        if (m2 == m) continue;
                        int val2 = dp[j][m] + win[m2][opp[i]];
                        if (val2 > ndp[j+1][m2]) ndp[j+1][m2] = val2;
                    }
                }
            }
        }
        swap(dp, ndp);
    }

    int ans = 0;
    for (int j = 0; j <= K; ++j)
        for (int m = 0; m < 3; ++m)
            ans = max(ans, dp[j][m]);
    cout << ans << ENDL;

    return 0; 
}