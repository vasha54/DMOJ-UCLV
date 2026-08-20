/**
 * DMOJ - Cuadrando el Asunto
 * Temática: Conteo de frecuencias + combinatoria
 *
 * Idea: Dada una secuencia de N números (1 ≤ N ≤ 3·10⁵) con valores en
 * [-200, 200], calcular la suma de (a_i - a_j)² para todo par i < j.
 *
 * Como el rango de valores es muy pequeño (401 valores posibles), agrupamos
 * por frecuencias usando un mapa o un arreglo de tamaño 401.
 * Para dos valores distintos x e y, cada aparición de x con cada aparición
 * de y contribuye (y - x)². El total de contribuciones entre esos dos
 * valores es freq[x] * freq[y] * (y - x)².
 *
 * Recorremos todos los pares de valores distintos (x < y) y acumulamos.
 * La complejidad es O(N + U²), donde U ≤ 401 es el número de valores
 * distintos, prácticamente constante.
 *
 * Nota: en C++ los iteradores de std::map no permiten `i + 1`; se debe usar
 * std::next(i) o un bucle con un segundo iterador avanzado manualmente.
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
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int n;
    cin >> n;
    map<int, int> freq;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        freq[x]++;
    }

    int ans = 0;
    for (auto it1 = freq.begin(); it1 != freq.end(); ++it1) {
        auto it2 = std::next(it1); 
        for (; it2 != freq.end(); ++it2) {
            int diff = it1->first - it2->first;
            int count = it1->second * it2->second;
            ans += count * diff * diff;
        }
    }

    cout << ans << ENDL;
    
    return 0; 
}