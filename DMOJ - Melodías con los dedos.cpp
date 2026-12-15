/**
 * DMOJ - Melodías con los dedos
 * Temática: Simulación, Pilas, Greedy
 *
 * Idea:
 *   Para cada cuerda de la guitarra se mantiene una pila con los frets que
 *   están presionados en ese momento. La pila se mantiene ordenada de menor a
 *   mayor de abajo hacia arriba, de modo que el tope es siempre el fret más
 *   alto presionado en esa cuerda.
 *
 *   Para producir un tono (cuerda s, fret f):
 *
 *     1. Mientras el tope de la pila de la cuerda s sea mayor que f, ese fret
 *        debe liberarse: se hace pop y se suma 1 movimiento.
 *
 *     2. Si después de liberar la pila está vacía o su tope es menor que f,
 *        es necesario presionar el fret f: se hace push y se suma 1 movimiento.
 *
 *     3. Si el tope de la pila es exactamente f, el fret ya estaba presionado
 *        y no se necesita ningún movimiento.
 *
 *   Cada cuerda tiene su propia pila, pues los dedos se mueven de forma
 *   independiente en cada cuerda.
 *
 * Correctitud:
 *   La pila contiene exactamente los frets presionados en la cuerda en orden
 *   creciente. Para que suene el fret f, todos los frets mayores que f deben
 *   liberarse, porque el fret más alto es el que determina el tono. Si después
 *   queda un fret menor que f, se puede presionar f sin liberar los menores,
 *   pues no afectan al tono. Si el tope ya es f, no hay que hacer nada. Por
 *   tanto, cada pop y cada push son movimientos obligatorios, y el algoritmo
 *   realiza exactamente el mínimo número de movimientos.
 *
 * Complejidad:
 *   - Cada fret se apila a lo sumo una vez por tono, por lo que hay O(N)
 *     pushes en total.
 *   - Cada fret se desapila a lo sumo una vez, por lo que hay O(N) pops.
 *   - Tiempo total: O(N), con N <= 500000.
 *   - Espacio: O(N) para las pilas de las 6 cuerdas.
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

	int N, P;
	cin >> N >> P;


	vector<stack<int>> strings(7);

	int moves = 0;

	for (int i = 0; i < N; ++i) {
		int s, f;
		cin >> s >> f;

		while (!strings[s].empty() && strings[s].top() > f) {
			strings[s].pop();
			++moves;
		}

		if (strings[s].empty() || strings[s].top() < f) {
			strings[s].push(f);
			++moves;
		}

	}

	cout << moves << ENDL;

	return 0;
}
