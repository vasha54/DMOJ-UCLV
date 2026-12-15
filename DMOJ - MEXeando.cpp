/**
 * DMOJ - MEXeando
 * Temática: Arreglos, Conteo de frecuencias, MEX de prefijos
 *
 * Idea:
 *   Para cada prefijo del arreglo se debe calcular su MEX, es decir, el menor
 *   entero no negativo que no aparece en dicho prefijo.
 *
 *   Se mantiene un arreglo booleano `mark` donde mark[x] = true indica que el
 *   valor x ya apareció en el prefijo actual. Como los valores del arreglo
 *   están acotados por 10^5, el arreglo mark de tamaño MAX_N = 100010 es
 *   suficiente para marcar todos los valores posibles.
 *
 *   También se mantiene un puntero `pointer` que representa el menor candidato
 *   a MEX. La clave es que el MEX de un prefijo nunca puede disminuir: a
 *   medida que se añaden elementos, el MEX solo puede quedarse igual o
 *   aumentar. Por eso `pointer` solo avanza.
 *
 *   Para el primer elemento:
 *      - Si values[1] != 0, el 0 no aparece, luego mex[1] = 0.
 *      - Si values[1] == 0, el 0 sí aparece, luego mex[1] = 1.
 *      - Se marca values[1] en mark.
 *
 *   Para cada posición i >= 2:
 *      - Si values[i] > mex[i-1], el nuevo valor no puede rellenar el hueco
 *        del MEX actual, pues es mayor que él. Entonces mex[i] = mex[i-1].
 *      - En caso contrario, se marca values[i] y se avanza `pointer` mientras
 *        mark[pointer] sea true. Al terminar, pointer es el nuevo MEX.
 *      - Se marca values[i] (en el caso anterior ya se marcó; repetirlo no
 *        afecta).
 *
 * Correctitud:
 *   El arreglo mark contiene exactamente los valores que han aparecido en el
 *   prefijo procesado. La variable pointer se mantiene en el menor entero no
 *   marcado, es decir, en el MEX actual. Cuando llega un valor mayor que el
 *   MEX, no puede afectar al MEX. Cuando llega un valor menor o igual, se
 *   marca y se avanza pointer hasta el primer valor no marcado. Como pointer
 *   nunca retrocede, el proceso es correcto y lineal.
 *
 * Complejidad:
 *   - Tiempo: O(n) por caso de prueba. Cada elemento se procesa una vez y
 *     pointer avanza a lo sumo n veces en total.
 *   - Espacio: O(MAX_N) para mark y O(n) para values/mex.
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

	int cases, n;
	cin>>cases;
	while(cases--){
		cin>>n;
		vector<int> values(n+1);
		vector<int> mex(n+1,0);
		vector<bool> mark(MAX_N,false);
		for(int i=1;i<=n;i++) cin>>values[i];

		int pointer = 0;

		mex[1] = (values[1] != 0 ? 0 : 1) ;

		mark[values[1]] = true;

		for(int i=2;i<=n;i++){
			mark[values[i]] = true;
			if(values[i] > mex[i-1]){
				mex[i] = mex[i-1];
			}else{
				while(mark[pointer]){
					pointer++;
				}
				mex[i] = pointer;
			}

		}

		for(int i=1;i<=n;i++){
			if(i>1)cout<<" ";
			cout<<mex[i];
		}
		cout<<ENDL;
	}
	return 0;
}
