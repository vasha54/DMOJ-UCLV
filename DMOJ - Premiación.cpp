/**
 * DMOJ - Premiación
 * Temática: Ordenamiento y Búsqueda
 *
 * Idea:
 *   Se tienen N notas y se conoce el índice K (1-indexado) de la nota de
 *   Adolfo en el arreglo original. Se pide:
 *     1. Imprimir todas las notas ordenadas de mayor a menor.
 *     2. Indicar la posición (1-indexada) que ocupa la nota de Adolfo después
 *        de ordenar.
 *
 *   Para resolverlo se guarda cada nota junto con su índice original:
 *
 *          pair<nota, indice_original>
 *
 *   Luego se ordenan los pares de mayor a menor por la nota. Como la nota de
 *   Adolfo es única, su posición final queda determinada sin ambigüedad.
 *
 *   Al recorrer el arreglo ordenado se imprime cada nota y, cuando se
 *   encuentra el par cuyo índice original es K, se guarda la posición actual
 *   como la posición final de Adolfo.
 *
 * Correctitud:
 *   El ordenamiento descendente por nota coloca las notas de mayor a menor.
 *   Como no hay otra nota igual a la de Adolfo, el par correspondiente a K
 *   aparece en una única posición del arreglo ordenado. Esa posición es
 *   exactamente la que se busca. Por tanto, la impresión de las notas y de la
 *   posición de Adolfo es correcta.
 *
 * Complejidad:
 *   - Ordenamiento: O(N log N).
 *   - Recorrido e impresión: O(N).
 *   - Tiempo total: O(N log N).
 *   - Espacio: O(N) para el arreglo de pares.
 */
#include <bits/stdc++.h>

#define ENDL '\n'
#define OPTIMIZAR_IO ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define PRESICION(x) cout.setf(ios::fixed,ios::floatfield); cout.precision(x);

#define READ_FILE freopen("Input.txt","r",stdin);
#define WRITE_FILE freopen("Output.txt","w",stdout);
#define int long long
#define REP(x) for(int i=0;i<x;i++)
#define FOR(i,c) for(__typeof((c).begin())i=(c).begin();i!=(c).end();++i)
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define pii pair<int,int>
#define tiii tuple<int,int,int>
#define MAX_N 2010
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAXN << 2
#define MOD  100999
#define MAX_ROW 10
#define MAX_COLUMN MAX_ROW
#define MID (right+left)/2
#define OO 4000000000000000000
#define LOG 64

using namespace std;

int mov_r[] = { 0, 0, 1, -1 };
int mov_c[] = { 1, -1, 0, 0 };


signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	int N, K, n;
	cin>>N>>K;
	vector<pii> notas;
	for(int i=0;i<N;i++){
		cin>>n;
		notas.push_back(make_pair(n,i+1));
	}
	sort(notas.rbegin(), notas.rend());
	for(int i=0;i<N;i++){
		if(i)cout<<" ";
		cout<<notas[i].first;
		if(notas[i].second==K) n=i+1;
	}
	cout<<ENDL<<n<<ENDL;
	return 0;
}
