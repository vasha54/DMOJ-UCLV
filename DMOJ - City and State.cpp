/**
 * DMOJ - City and State
 * Temática: Estructura de Datos mapas
 *
 * Idea: Dados N pares (ciudad, estado), un "par especial" se forma cuando
 * las dos primeras letras de la ciudad A coinciden con el estado de B, y
 * viceversa, y además los estados son diferentes. Es decir, si extraemos
 * el prefijo de cada ciudad (primeras dos letras), dos ciudades (prefA, stA)
 * y (prefB, stB) forman un par especial si prefA == stB, prefB == stA y
 * stA != stB.
 *
 * Solución:
 *   Para cada ciudad, guardamos una clave formada por st + pref (estado
 *   seguido del prefijo). Usamos un mapa (o unordered_map) para contar
 *   cuántas ciudades tienen cada par (st, pref).
 *   Luego, recorremos el mapa: para cada clave "ST PRE", si ST != PRE
 *   formamos la clave inversa "PRE ST". Si existe, el número de pares
 *   especiales entre estas dos clases es cnt[ST PRE] * cnt[PRE ST].
 *   Como cada par se contará dos veces (una por cada dirección), tomamos
 *   solo las claves con ST < PRE lexicográficamente o bien dividimos el
 *   total entre 2 al final (siempre que ST != PRE).
 *
 *   Complejidad: O(N log N) o O(N) con hash. Suficiente para N ≤ 2·10^5.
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
#define MAX_N 510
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



signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    int N;
    cin >> N;

    map<string, int> cnt;          
    for (int i = 0; i < N; ++i) {
        string city, state;
        cin >> city >> state;
        string pref = city.substr(0, 2);
        cnt[state + pref]++;       
    }

    int ans = 0;
    for (auto &[key, val] : cnt) {
        string st = key.substr(0, 2);
        string pref = key.substr(2, 2);
        if (st == pref) continue;               
        string rev = pref + st;
        if (rev > key) {                    
            if (cnt.count(rev))
                ans += 1LL * val * cnt[rev];
        }
    }

    cout << ans << ENDL;
    
    
    return 0; 
}