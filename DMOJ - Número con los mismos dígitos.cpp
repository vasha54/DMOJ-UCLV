/**
 * DMOJ - Número con los mismos dígitos
 * Temática: Cadenas, Siguiente permutación lexicográfica
 *
 * Idea:
 *   Se recibe un número N como cadena de dígitos. Se desea el menor número
 *   mayor que N que use exactamente los mismos dígitos.
 *
 *   Basta con aplicar std::next_permutation sobre la cadena de dígitos:
 *
 *     - Si devuelve true, la cadena queda con la siguiente permutación
 *       lexicográfica, que es exactamente el menor número mayor que N con
 *       los mismos dígitos.
 *     - Si devuelve false, no existe ninguna permutación mayor y se imprime 0.
 *
 *   No se debe generar todas las permutaciones, pues el costo sería L! y
 *   además se pueden producir desbordamientos al convertir a entero.
 *
 * Correctitud:
 *   El orden lexicográfico de las cadenas de igual longitud coincide con el
 *   orden numérico. La siguiente permutación lexicográfica es, por definición,
 *   la menor cadena mayor que la actual. Por tanto, si existe, es la respuesta;
 *   si no existe, no hay ningún número mayor con esos dígitos.
 *
 * Complejidad:
 *   - next_permutation: O(L) amortizado.
 *   - Espacio: O(L) para la cadena.
 *   Con L = número de dígitos de N.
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

	string s;
	cin >> s;

	if (next_permutation(s.begin(), s.end()))
		cout << s << ENDL;
	else
		cout << 0 << ENDL;

	return 0;
}
