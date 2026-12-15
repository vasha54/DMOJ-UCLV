/**
 * DMOJ - Juego limpio
 * Temática: Tablas hash, conteo de frecuencias, emparejamiento por complemento
 *
 * Idea:
 *   Cada compañero es un punto (x, y) = (habilidad en billar, habilidad en pool).
 *   Queremos emparejar a todos en equipos de dos de modo que todos los equipos
 *   tengan exactamente la misma suma de habilidades en billar y en pool.
 *
 *   Si todos los equipos deben sumar (A, B), entonces al sumar las habilidades
 *   de todos los compañeros se obtiene:
 *
 *          totalX = (n / 2) * A   =>   A = 2 * totalX / n
 *          totalY = (n / 2) * B   =>   B = 2 * totalY / n
 *
 *   Por tanto, la suma objetivo de cada equipo queda fijada:
 *
 *          targetX = (2 * totalX) / n
 *          targetY = (2 * totalY) / n
 *
 *   Si n es impar, o si 2*totalX no es divisible entre n, o si 2*totalY no es
 *   divisible entre n, entonces es imposible.
 *
 *   Para cada compañero (x, y), su pareja obligatoria debe ser:
 *
 *          (targetX - x, targetY - y)
 *
 *   Por tanto, contamos cuántas veces aparece cada punto. Para cada punto con
 *   frecuencia c, su complemento debe aparecer exactamente c veces. Si el punto
 *   es igual a su complemento, entonces c debe ser par (cada pareja usa dos
 *   copias de ese mismo punto).
 *
 * Correctitud:
 *   Si todos los equipos suman (targetX, targetY), cada punto (x,y) solo puede
 *   emparejarse con (targetX-x, targetY-y). Por tanto, las frecuencias de un
 *   punto y de su complemento deben coincidir. Recíprocamente, si se cumple esa
 *   condición para todos los puntos, se pueden formar las parejas tomando cada
 *   punto con su complemento, y todas las parejas suman el mismo objetivo.
 *
 * Complejidad:
 *   - Tiempo: O(n log n) usando std::map, u O(n) esperado con unordered_map.
 *   - Espacio: O(n) para el mapa de frecuencias.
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

	int n;
	cin >> n;

	vector<pii> points(n);
	int totalX = 0, totalY = 0;

	for (int i = 0; i < n; ++i) {
		int x, y;
		cin >> x >> y;
		points[i] = { x, y };
		totalX += x;
		totalY += y;
	}

	if (n % 2 != 0) {
		cout << "impossible"<<ENDL;
		return 0;
	}

	if ((2 * totalX) % n != 0 || (2 * totalY) % n != 0) {
		cout << "impossible"<<ENDL;
		return 0;
	}

	int targetX = (2 * totalX) / n;
	int targetY = (2 * totalY) / n;

	map<pii, int> freq;

	for (const pii &p : points) {
		++freq[p];
	}

	for (const auto &it : freq) {
		pii p = it.first;
		int c = it.second;

		pii complement = { targetX - p.first, targetY - p.second };

		auto it2 = freq.find(complement);

		if (complement == p) {
			if (c % 2 != 0) {
				cout << "impossible"<<ENDL;
				return 0;
			}
		} else {
			if (it2 == freq.end() || it2->second != c) {
				cout << "impossible"<<ENDL;
				return 0;
			}
		}
	}

	cout << "possible"<<ENDL;

	return 0;
}
