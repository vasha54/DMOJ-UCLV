/**
 * DMOJ - Vaca Pogo
 * Temática:  Programación Dinámica, Optimización con doble puntero
 *
 * Idea: Se tienen N objetivos en una línea con posiciones X_i y puntuación P_i
 * (aquí asumimos 1 punto por objetivo). Bessie empieza en cualquier objetivo
 * y solo puede saltar en una dirección (izquierda o derecha). Cada salto debe
 * ser al menos tan largo como el anterior. Maximizar la cantidad de objetivos
 * visitados (o la suma de puntuaciones).
 *
 * Solución O(N²):
 * 1. Ordenar los objetivos por posición ascendente.
 * 2. Ejecutar DP para dirección izquierda a derecha:
 *    - dp[i][j] (i > j): máxima puntuación terminando en i, con salto previo
 *      desde j.
 *    - Caso base: dp[i][i] = puntos[i] (empezar y no moverse más).
 *    - Para cada i, iteramos j desde i-1 hasta 0. Para un j fijo, mantenemos
 *      un puntero k que se mueve desde j-1 hacia 0 mientras la distancia
 *      X[j]-X[k] <= X[i]-X[j], acumulando el máximo dp[j][k].
 *      Entonces dp[i][j] = puntos[i] + max(puntos[j], max_acumulado).
 * 3. Ejecutar el mismo DP en dirección contraria (invirtiendo las posiciones).
 * 4. La respuesta es el máximo global entre todos los dp[i][j].
 *
 * Nota: Si todos los objetivos valen 1, la respuesta es el máximo número de
 * objetivos en una secuencia válida. La complejidad O(N²) es adecuada para
 * N ≤ 1000.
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
#define MAX_N 1010
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD 1000000000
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

struct Target {
    int x, val;
    bool operator<(const Target &o) const { return x < o.x; }
};

int n;
vector<Target> targets;
int dp[MAX_N][MAX_N];

int solve_dp() {
    for(int i = 0;i < n; ++i) memset(dp[i], 0, sizeof(dp[i]));
    for (int i = 0; i < n; ++i) dp[i][i] = targets[i].val;

    int best = 0;
    
    for (int j = 0; j < n; ++j) {
        int k = j - 1;
        int max_val = dp[j][j];  
        for (int i = j + 1; i < n; ++i) {
            int d = targets[i].x - targets[j].x;
            while (k >= 0 && targets[j].x - targets[k].x <= d) {
                max_val = max(max_val, dp[j][k]);
                k--;
            }
            dp[i][j] = targets[i].val + max_val;
            best = max(best, dp[i][j]);
        }
    }
    
    for (int i = 0; i < n; ++i) best = max(best, dp[i][i]);
    return best;
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    cin >> n;
    targets.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> targets[i].x >> targets[i].val ;
    }

    sort(targets.begin(), targets.end());

    int ans = 0;
    ans = max(ans, solve_dp());

    reverse(targets.begin(), targets.end());
    for (auto &t : targets) t.x = -t.x;

    sort(targets.begin(), targets.end());
    ans = max(ans, solve_dp());

    cout << ans << ENDL;
    
    return 0; 
}