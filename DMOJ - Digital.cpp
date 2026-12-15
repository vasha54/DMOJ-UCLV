/**
 * DMOJ - Digital
 * Temática: Simulación, Arreglos, Manipulación de listas
 *
 * Idea:
 *   Tenemos una lista de N canales y una flecha que inicialmente apunta al
 *   primer canal (índice 0). Los canales objetivo son "BLJTV1" y "BLJTV2",
 *   que deben quedar en las posiciones 1 y 2 (índices 0 y 1).
 *
 *   Las operaciones permitidas son:
 *     1: mover flecha hacia abajo
 *     2: mover flecha hacia arriba
 *     3: intercambiar canal actual con el siguiente y mover flecha abajo
 *     4: intercambiar canal actual con el anterior y mover flecha arriba
 *
 *   Estrategia:
 *     1. Llevar "BLJTV1" a la posición 0:
 *        - Localizar su índice i.
 *        - Mover la flecha hasta i.
 *        - Ejecutar i veces la operación 4 (intercambiar hacia arriba).
 *     2. Llevar "BLJTV2" a la posición 1:
 *        - Localizar su índice j.
 *        - Mover la flecha hasta j.
 *        - Ejecutar j-1 veces la operación 4.
 *
 *   La función moveArrowTo se implementa fuera de main, recibiendo la flecha
 *   y la secuencia de comandos por referencia.
 *
 * Correctitud:
 *   El primer bucle deja "BLJTV1" en la posición 0. El segundo, sin tocar la
 *   posición 0, deja "BLJTV2" en la posición 1. Todas las operaciones son
 *   válidas, pues la flecha se mueve dentro de los límites y los intercambios
 *   usan vecinos existentes.
 *
 * Complejidad:
 *   - Tiempo: O(N) por caso.
 *   - Espacio: O(N) para la lista y la secuencia de comandos.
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

void moveArrowTo(int target, int &arrow, string &ans) {
	while (arrow < target) {
		ans += '1';
		++arrow;
	}
	while (arrow > target) {
		ans += '2';
		--arrow;
	}
}

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	int N;
	cin >> N;

	vector<string> v(N);
	for (int i = 0; i < N; ++i) {
		cin >> v[i];
	}

	int arrow = 0;
	string ans;

	while (v[0] != "BLJTV1") {
		int idx = 0;
		while (v[idx] != "BLJTV1")
			++idx;

		moveArrowTo(idx, arrow, ans);

		for (int i = 0; i < idx; ++i) {
			ans += '4';
			swap(v[arrow], v[arrow - 1]);
			--arrow;
		}
	}

	while (v[1] != "BLJTV2") {
		int idx = 1;
		while (v[idx] != "BLJTV2")
			++idx;

		moveArrowTo(idx, arrow, ans);

		for (int i = 0; i < idx - 1; ++i) {
			ans += '4';
			swap(v[arrow], v[arrow - 1]);
			--arrow;
		}
	}

	cout << ans << ENDL;

	return 0;
}
