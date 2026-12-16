/**
 * DMOJ - Maximo divisor primo común
 * Temática: Teoría de números, factorización, ventanas consecutivas
 *
 * Idea:
 * Para cada primo p, necesitamos saber si existe un bloque de K posiciones
 * consecutivas donde p divide a todos los números. Recorremos el arreglo y
 * factorizamos cada número. Para cada primo p mantenemos la última posición
 * donde apareció y la longitud de la racha consecutiva actual. Si la racha
 * alcanza K, p es candidato. La respuesta es el mayor primo candidato, o 1
 * si ninguno cumple.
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
#define MAX_N 100010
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

int mov_r[] = { 0, 0, 1, -1 };
int mov_c[] = { 1, -1, 0, 0 };

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	unordered_map<int, int> lastPos;
	unordered_map<int, int> runs;
	set<int> candidates;
	vector<bool> is_primes(MAX_PRIMES, true);
	vector<int> primes;

	int root = sqrt(MAX_PRIMES);
	int i = 2;
	for (; i <= root; i++) {
		if (!is_primes[i])
			continue;
		primes.push_back(i);
		for (int j = i * i; j < MAX_PRIMES; j += i)
			is_primes[j] = false;
	}

	for (; i < MAX_PRIMES; i++)
		if (is_primes[i])
			primes.push_back(i);

	int N, K;
	cin >> N >> K;

	vector<int> numbers(N);
	for (int k = 0; k < N; k++)
		cin >> numbers[k];

	candidates.insert(1);
	for (int pos = 0; pos < N; pos++) {

		int n = numbers[pos];

		for (int e = 0; e < primes.size() && primes[e] * primes[e] <= n; e++) {

			if (n % primes[e] != 0)
				continue;

			auto it = lastPos.find(primes[e]);

			if (it != lastPos.end()) {

				if (pos - lastPos[primes[e]] == 1) {
					runs[primes[e]]++;
				} else {
					runs[primes[e]] = 1;
				}

			} else {
				runs[primes[e]] = 1;
			}
			lastPos[primes[e]] = pos;

			if (runs[primes[e]] >= K)
				candidates.insert(primes[e]);

			while (n % primes[e] == 0)
				n /= primes[e];
		}

		if (is_primes[n] && n != 1) {
			auto it = lastPos.find(n);

			if (it != lastPos.end()) {

				if (pos - lastPos[n] == 1) {
					runs[n]++;
				} else {
					runs[n] = 1;
				}

			} else {
				runs[n] = 1;
			}
			lastPos[n] = pos;

			if (runs[n] >= K)
				candidates.insert(n);
		}

	}

	cout << *candidates.rbegin() << ENDL;

	return 0;
}
