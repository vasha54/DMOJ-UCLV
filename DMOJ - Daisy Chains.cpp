/**
 * DMOJ - Daisy Chains
 * Temática: Búsqueda completa (fuerza bruta)
 *
 * Idea: Dado un arreglo de N flores con número de pétalos a_i, una foto
 * corresponde a un subarreglo [i, j]. Decimos que la foto tiene una
 * "flor promedio" si existe un índice k (i ≤ k ≤ j) tal que a_k es
 * igual al promedio entero de los valores en [i, j].
 * Debemos contar cuántos subarreglos cumplen esta propiedad.
 *
 * Solución: N ≤ 100 (típicamente) permite O(N^3) o O(N^2 * N) = O(N^3).
 * - Precalculamos sumas prefijo para obtener la suma de cualquier
 *   subarreglo en O(1).
 * - Para cada posible par (i, j) con i ≤ j:
 *      suma = pref[j] - pref[i-1]
 *      longitud = j - i + 1
 *      Si suma es divisible por longitud (promedio entero):
 *          promedio = suma / longitud
 *          Recorremos k de i a j buscando un a_k igual al promedio.
 *          Si encontramos alguno, incrementamos la respuesta y
 *          pasamos al siguiente subarreglo (break).
 * - Imprimir la respuesta total.
 *
 * Complejidad: O(N^2) para los pares de extremos, y O(N) para la
 * búsqueda interna en el peor caso, total O(N^3). Para N hasta 100 es
 * más que suficiente.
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
#define MAX_N 1000010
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

int MATRIX [MAX_N];


signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    int nflowers;
    cin>>nflowers;
    vector<int> flowers(nflowers+10,0);
    vector<int> dp_flowers(nflowers+10,0);

    for(int i=1;i<=nflowers;i++){
        cin>>flowers[i];
        dp_flowers[i] = flowers[i] + dp_flowers[i-1];
    }

    int answer = 0;

    for(int i=1;i<=nflowers;i++){
        for(int j=i;j<=nflowers;j++){

            int sum = dp_flowers[j] - dp_flowers[i-1];
            int x = j - i + 1;
            int mean = sum / x;

            if(mean * x == sum){
                for (int k=i; k<=j; k++){
                    if(flowers[k] == mean){
                        answer++;
                        break;
                    }
                }
            }

        }
    }

    cout<<answer<<ENDL;
    
    return 0; 
}