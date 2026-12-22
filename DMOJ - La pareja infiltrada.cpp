/**
 * DMOJ - La pareja infiltrada
 * Temática: Arreglos, conteo de frecuencias
 *
 * Idea:
 *   Después de eliminar la pareja añadida, todos los participantes aparecen
 *   exactamente una vez. Por tanto, en la lista completa (con la pareja extra)
 *   ocurre lo siguiente:
 *
 *     - Exactamente dos participantes aparecen dos veces.
 *     - Todos los demás aparecen una sola vez.
 *
 *   Esos dos participantes con frecuencia 2 son precisamente los extremos de
 *   la pareja añadida. Por tanto, basta con:
 *
 *     1. Contar la frecuencia de aparición de cada participante.
 *     2. Identificar los dos participantes cuya frecuencia es 2.
 *     3. Buscar en la lista de parejas la línea que contiene a ambos.
 *     4. Imprimir esa pareja en el mismo orden en que aparece en la entrada.
 *
 * Correctitud:
 *   La pareja extra está formada por dos participantes que ya pertenecían a
 *   parejas originales. Al añadirla, cada uno de esos dos participantes pasa
 *   de frecuencia 1 a frecuencia 2. Ningún otro participante cambia de
 *   frecuencia. Por tanto, los únicos con frecuencia 2 son los extremos de la
 *   pareja añadida. La búsqueda de la línea que contiene a ambos encuentra
 *   exactamente la pareja infiltrada, y se imprime en el orden original.
 *
 * Complejidad:
 *   - Tiempo: O(N) para contar frecuencias y recorrer las parejas.
 *   - Espacio: O(N) para el arreglo de frecuencias y las parejas.
 *
 * Nota:
 *   El arreglo `countings` debe tener tamaño al menos N+1, pues los
 *   participantes están numerados de 1 a N. Si N puede superar el tamaño
 *   fijo MAX_N, se debe usar `vector<int> countings(N+1,0)`.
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
#define MAX_N 100005
#define MAXD 31
#define MAX_PRIMES 1000010
#define MAX_TREE MAXN << 2
#define MOD  100999
#define MAX_ROW 10
#define MAX_COLUMN MAX_ROW
#define MID (right+left)/2
#define OO 4000000000000000000
#define LOG 64

using namespace std;
using Mask = unsigned long long;

int mov_r[] = { 0, 0, 1, -1 };
int mov_c[] = { 1, -1, 0, 0 };

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	int N, a, b;
	vector<int> countings(MAX_N, 0), extra(2, -1);
	cin >> N;
	vector<pii> couples(N/2 +1);
	for (int i = 0; i <= N/2; i++) {
		cin >> a >> b;

		countings[a]++;
		countings[b]++;

		couples[i] = make_pair(a, b);

		if (countings[a] == 2 && extra[0] == -1)
			extra[0] = a;
		else if (countings[a] == 2 && extra[0] != -1)
			extra[1] = a;

		if (countings[b] == 2 && extra[0] == -1)
			extra[0] = b;
		else if (countings[b] == 2 && extra[0] != -1)
			extra[1] = b;
	}

	for (pii couple : couples) {
		if ((couple.first == extra[0] && couple.second == extra[1])
				|| (couple.first == extra[1] && couple.second == extra[0])) {
			cout << couple.first << " " << couple.second << ENDL;
			break;
		}
	}

	return 0;
}
