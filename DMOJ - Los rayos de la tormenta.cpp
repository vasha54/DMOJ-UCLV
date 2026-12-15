/**
 * DMOJ - Los rayos de la tormenta
 * Temática: Simulación por paridad, Búsqueda binaria, Arreglos ordenados
 *
 * Idea:
 *   La cuadrícula es demasiado grande para simularla. Cada rayo cambia el
 *   estado de una región que, para una celda (x,y), se puede expresar con una
 *   desigualdad simple:
 *
 *     - Rayo tipo 1 en fila r: afecta a (x,y) si x >= r.
 *     - Rayo tipo 2 en columna c: afecta a (x,y) si y >= c.
 *     - Rayo tipo 3 en (r,c): afecta a (x,y) si x+y >= r+c.
 *       (La diagonal secundaria de (r,c) tiene suma r+c; las diagonales
 *        "debajo" tienen suma mayor.)
 *
 *   Para cada consulta (x,y), el estado final es el estado inicial XOR la
 *   paridad del número de rayos que la afectan.
 *
 *   El estado inicial es un tablero de ajedrez con (1,1) encendido:
 *       inicial(x,y) = 1 si (x+y) es par, 0 si es impar.
 *
 *   Para contar rápidamente cuántos rayos de cada tipo afectan a (x,y):
 *     - Guardamos las filas de los rayos tipo 1 ordenadas.
 *     - Guardamos las columnas de los rayos tipo 2 ordenadas.
 *     - Guardamos las sumas r+c de los rayos tipo 3 ordenadas.
 *   Con upper_bound obtenemos las cantidades en O(log R).
 *
 * Correctitud:
 *   Cada rayo cambia el estado de exactamente las celdas que cumplen su
 *   desigualdad. Aplicar un rayo dos veces equivale a no aplicarlo, por lo que
 *   solo importa la paridad del número de rayos que afectan a la celda. El
 *   estado final es el inicial con esa paridad. Las consultas son
 *   independientes, por lo que el cálculo por separado es correcto.
 *
 * Complejidad:
 *   - Ordenar los umbrales: O(R log R).
 *   - Cada consulta: O(log R).
 *   - Total: O((R + Q) log R).
 *   - Espacio: O(R + Q).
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
	//OPTIMIZAR_IO
	//PRESICION(0)
	READ_FILE
	//WRITE_FILE

	int L;
	cin >> L;

	int R;
	cin >> R;

	vector<int> filas;
	vector<int> columnas;
	vector<int> diagonales;

	for (int i = 0; i < R; ++i) {
		int tipo;
		cin >> tipo;

		if (tipo == 1) {
			int r;
			cin >> r;
			filas.push_back(r);
		} else if (tipo == 2) {
			int c;
			cin >> c;
			columnas.push_back(c);
		} else {
			int r, c;
			cin >> r >> c;
			diagonales.push_back(r + c);
		}
	}

	sort(filas.begin(), filas.end());
	sort(columnas.begin(), columnas.end());
	sort(diagonales.begin(), diagonales.end());

	int Q;
	cin >> Q;

	vector<int> respuesta(Q, 0);

	for (int i = 0; i < Q; ++i) {
		int x, y;
		cin >> x >> y;


		int cnt1 = upper_bound(filas.begin(), filas.end(), x)
				- filas.begin();
		int cnt2 = upper_bound(columnas.begin(), columnas.end(), y)
				- columnas.begin();
		int cnt3 = upper_bound(diagonales.begin(), diagonales.end(),
				x + y) - diagonales.begin();

		int paridad = (cnt1 + cnt2 + cnt3) & 1LL;

		int inicial = ((x + y) % 2 == 0) ? 1 : 0;

		respuesta[i] = inicial ^ (int) paridad;
	}

	for (int i = 0; i < Q; ++i) {
		if (i > 0)
			cout << ' ';
		cout << respuesta[i];
	}
	cout << ENDL;

	return 0;
}