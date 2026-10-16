/**
 * DMOJ - Festival de Comida en los Cayos de Cuba
 * Temática: Greedy, Ordenamiento
 *
 * Idea: Se deben comprar N platos. Por cada 3 platos, el más barato es gratis.
 * Se busca maximizar el descuento total, es decir, la suma de los platos que
 * se obtienen gratis.
 *
 * Para maximizar esa suma, conviene que los platos gratis sean lo más caros
 * posible. Si ordenamos los precios de mayor a menor y agrupamos en tripletas
 * consecutivas: (1º,2º,3º), (4º,5º,6º), etc., en cada tripleta el tercer plato
 * (el más barato de esa tripleta) será gratis. Al estar ordenados de mayor a
 * menor, ese tercer plato es el mayor valor posible que puede ser gratis sin
 * desperdiciar platos más caros.
 *
 * Por tanto, el descuento máximo se obtiene sumando los elementos en las
 * posiciones 2, 5, 8, ... (0-indexado) del arreglo ordenado descendentemente.
 *
 * Complejidad: O(N log N) por el ordenamiento, O(N) para la suma.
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
    //OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    int n, disscount=0;
    cin>>n;
    vector<int> dish(n);
    for(int i=0;i<n;i++) cin>>dish[i];

    sort(dish.rbegin(),dish.rend());
    for(int i=2;i<n;i+=3) disscount+= dish[i];

    cout<<disscount<<ENDL;
    
    return 0;
}