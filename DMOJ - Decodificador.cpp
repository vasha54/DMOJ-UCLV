/**
 * DMOJ - Decodificador
 * Temática: Estructuras de datos, Fenwick Tree, Búsqueda por orden estadístico
 *
 * Idea:
 *   Se define b_i como la cantidad de elementos anteriores a i que son mayores
 *   que a_i:
 *
 *          b_i = # { j < i : a_j > a_i }
 *
 *   Se debe reconstruir la permutación a_1, ..., a_n de los números 1..n.
 *
 *   Se procesa la permutación de derecha a izquierda, desde i = n hasta 1.
 *   Al procesar i, los valores aún no asignados son exactamente los que
 *   ocuparán las posiciones 1..i. Entre esos valores, b_i de ellos son mayores
 *   que a_i. Por tanto, a_i es el (b_i + 1)-ésimo mayor entre los valores
 *   restantes.
 *
 *   Como en ese momento quedan i valores, el (b_i+1)-ésimo mayor equivale al
 *   (i - b_i)-ésimo menor. Se usa un Fenwick Tree sobre los valores 1..n para:
 *
 *      - encontrar el k-ésimo menor valor aún disponible en O(log n);
 *      - eliminar el valor asignado en O(log n).
 *
 * Correctitud:
 *   Al procesar i de derecha a izquierda, todos los valores de las posiciones
 *   > i ya fueron asignados y eliminados del Fenwick. Los valores restantes
 *   son exactamente los de las posiciones 1..i. De esos, exactamente b_i son
 *   mayores que a_i, porque cualquier valor mayor que a_i en posiciones
 *   anteriores a i está entre los restantes, y no hay valores mayores que a_i
 *   ya asignados a posiciones > i que se cuenten en b_i. Por tanto, a_i es el
 *   (b_i+1)-ésimo mayor de los restantes, y el algoritmo lo selecciona
 *   correctamente.
 *
 * Complejidad:
 *   - Inicialización del Fenwick: O(n).
 *   - Para cada i, una búsqueda k-ésimo y una actualización: O(log n).
 *   - Total: O(n log n).
 *   - Espacio: O(n).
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

struct Fenwick {
	int n;
	vector<int> bit;

	Fenwick(int n) :
			n(n), bit(n + 1, 0) {
	}

	void add(int idx, int delta) {
		for (; idx <= n; idx += idx & -idx) {
			bit[idx] += delta;
		}
	}

	int kth(int k) {
		int idx = 0;
		int mask = 1;
		while ((mask << 1) <= n)
			mask <<= 1;

		for (int d = mask; d > 0; d >>= 1) {
			int nxt = idx + d;
			if (nxt <= n && bit[nxt] < k) {
				idx = nxt;
				k -= bit[nxt];
			}
		}
		return idx + 1;
	}
};

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	int n;
	cin >> n;

	vector<int> b(n + 1);
	for (int i = 1; i <= n; ++i) {
		cin >> b[i];
	}

	Fenwick fw(n);

	for (int i = 1; i <= n; ++i) {
		fw.bit[i] = i & -i;
	}

	vector<int> a(n + 1);

	for (int i = n; i >= 1; --i) {
		int k = i - b[i];
		int val = fw.kth(k);
		a[i] = val;
		fw.add(val, -1);
	}

	for (int i = 1; i <= n; ++i) {
		cout << a[i] << ENDL;
	}

	return 0;
}
