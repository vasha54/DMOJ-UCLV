/**
 * DMOJ - Sliding Window Xor
 * Temática: Sliding Window (Ventana Deslizante), XOR
 *
 * Idea: Dado un arreglo de n enteros generado por la recurrencia
 *   x_1 = x
 *   x_i = (a * x_{i-1} + b) mod c   para i = 2..n
 * se deben calcular los XOR de todas las ventanas de tamaño k, y luego
 * imprimir el XOR de todos esos resultados.
 *
 * Solución con ventana deslizante:
 *   1. Generar los primeros k elementos y calcular su XOR. Ese es el XOR
 *      de la primera ventana. Guardarlo en un contenedor (deque/vector).
 *   2. Para cada nueva posición i (desde k hasta n-1), el XOR de la nueva
 *      ventana se obtiene actualizando el XOR anterior:
 *         nuevo_xor = xor_ventana_anterior ^ x[i] ^ x[i - k]
 *      Es decir, se elimina el elemento que sale de la ventana y se añade
 *      el que entra. El XOR es su propio inverso, por lo que esta operación
 *      es correcta.
 *   3. Acumular el XOR de todos los xors de ventana en una variable global.
 *   4. Imprimir el resultado final.
 *
 * Complejidad: O(n) en tiempo, O(k) o O(n) en espacio según se almacenen
 * todas las ventanas o solo el XOR acumulado. En esta implementación se
 * guardan todas las ventanas en un deque, lo que usa O(n) espacio, pero
 * es aceptable para n <= 1e7 (límite de memoria 512 MB).
 *
 * Nota: Se podría reducir el espacio a O(1) calculando el XOR acumulado
 * directamente sin almacenar todas las ventanas, pero la solución actual
 * es clara y correcta.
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
#define MAX_N 200010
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
    
    int n,k,a,b,c,xors,x;
	deque<int> windows, collections;
	cin>>n>>k;
    cin>>x>>a>>b>>c;
    
    collections.push_back(x);
    for (int i=0;i<n-1;i++){
        x = (a*x + b) % c;
        collections.push_back(x);
    }

    xors = collections[0];
    for (int i = 1; i < k; ++i) {
        xors ^= collections[i];
    }

    windows.push_back(xors);

    for(int i=k;i<n;i++){
        xors= xors ^ collections[i];
        xors = xors ^ collections[i-k];
        windows.push_back(xors);
    }
    xors = 0;
    for(int w : windows) xors = xors ^ w;
    

    cout<<xors<<ENDL;
    
    return 0;
}