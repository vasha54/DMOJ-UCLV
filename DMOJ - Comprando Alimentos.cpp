/**
 * DMOJ - Comprando Alimentos
 * Temática: Programación Dinámica, Mochila 0-1
 *
 * Idea:
 *   Se tienen paquetes de pan con ciertas cantidades y paquetes de salchichas
 *   con ciertas cantidades. Cada paquete se puede comprar a lo sumo una vez.
 *   Se desea comprar una cantidad exactamente igual de panes y de salchichas,
 *   minimizando la cantidad total de paquetes comprados.
 *
 *   Se resuelven dos mochilas 0-1 independientes:
 *
 *     - whotdogs[s] = mínimo número de paquetes de pan para obtener
 *                     exactamente s panes.
 *     - wbreads[s]  = mínimo número de paquetes de salchichas para obtener
 *                     exactamente s salchichas.
 *
 *   Para cada paquete de tamaño v:
 *       para s desde maxSum hasta v (orden descendente):
 *           si se puede alcanzar s-v:
 *               dp[s] = min(dp[s], dp[s-v] + 1)
 *
 *   El recorrido descendente garantiza que cada paquete se use como máximo
 *   una vez (mochila 0-1).
 *
 *   Luego se busca la mayor cantidad común positiva s tal que ambas dp[s]
 *   sean alcanzables y se minimiza whotdogs[s] + wbreads[s].
 *
 *   Si no existe ninguna cantidad común positiva, se imprime "imposible".
 *
 * Complejidad:
 *   - Tiempo: O(N * SP + M * SB), donde SP y SB son las sumas totales de
 *     tamaños de panes y salchichas respectivamente.
 *   - Espacio: O(SP + SB).
 *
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
#define MAX_N 2000
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAXN << 2
#define MOD  100999
#define MID (right+left)/2
#define OO 4000000000000000000
#define LOG 64

using namespace std;



signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int nhotdog, nbread, max_dogs = 0, max_breads=0, max_lunch, answer;
    
    cin>>nhotdog;
    vector<int> hotdogs(nhotdog);
    for(int i=0;i<nhotdog;i++){
    	cin>>hotdogs[i];
    	max_dogs += hotdogs[i];
    }

    cin>>nbread;
    vector<int> breads(nbread);
    for(int i=0;i<nbread;i++) {
    	cin>>breads[i];
    	max_breads += breads[i];
    }

    vector<int> whotdogs(max_dogs+1,LONG_LONG_MAX), wbreads(max_breads+1, LONG_LONG_MAX);

    whotdogs[0] = 0;
    wbreads[0] = 0;

    for(int hotdog: hotdogs){
    	for(int i=max_dogs;i>=hotdog;i--){
    		if(whotdogs[i-hotdog] != LONG_LONG_MAX){
    			whotdogs[i] = min(whotdogs[i],whotdogs[i-hotdog]+1LL);
    		}
    	}
    }

    for(int bread: breads){
        for(int i=max_breads;i>=bread;i--){
        	if(wbreads[i-bread] != LONG_LONG_MAX){
        		wbreads[i] = min(wbreads[i],wbreads[i-bread]+1LL);
        	}
        }
    }

    max_lunch = min(max_dogs,max_breads);
    answer = LONG_LONG_MAX;

    for(int i=1;i<=max_lunch;i++){
    	if(whotdogs[i] != LONG_LONG_MAX && wbreads[i] != LONG_LONG_MAX){
    		answer = min(answer, whotdogs[i]+ wbreads[i]);
    	}
    }
    if(answer != LONG_LONG_MAX) cout<<answer<<ENDL;
    else cout<<"imposible"<<ENDL;
    

    return 0;
}
