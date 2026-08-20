/**
 * DMOJ - Compre Uno Obtenga Uno Gratis
 * Temática: Greedy
 *
 * Idea: Se tienen N fardos de alta calidad (A) y M de baja calidad (B).
 * Por cada fardo de alta que se compre, se puede llevar uno de baja gratis
 * si el fardo de alta es *estrictamente mayor* que el de baja. No se pueden
 * comprar fardos de baja directamente. Se busca maximizar la cantidad total
 * de fardos adquiridos (comprados + gratis).
 *
 * Enfoque voraz:
 *  1. Ordenar ambos arreglos de mayor a menor.
 *  2. Mientras haya fardos en ambas listas:
 *      - Si el mayor fardo de alta NO es estrictamente mayor que el mayor
 *        de baja (A.front() <= B.front()), el fardo de baja es demasiado
 *        grande para ser obtenido gratis con ningún fardo de alta (porque
 *        todos los demás A son aún más pequeños). Se descarta ese B.
 *      - Si es estrictamente mayor (A.front() > B.front()), se realiza la
 *        oferta: se compra el de alta y se obtiene gratis el de baja.
 *        Se incrementa la respuesta en 2 y se eliminan ambos fardos.
 *  3. Al final, si quedan fardos de alta, se compran individualmente sin
 *     ningún fardo gratis. Se suman a la respuesta.
 *
 * La estrategia es óptima: siempre empareja los fardos más grandes posibles
 * para no desperdiciar fardos de alta valiosos.
 *
 * Complejidad: O((N+M) log (N+M)) por el ordenamiento, el resto O(N+M).
 */

#include <bits/stdc++.h>
#include <bitset>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

#define ENDL '\n'
#define OPTIMIZAR_IO ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define PRESICION(x) cout.setf(ios::fixed,ios::floatfield); cout.precision(x);

#ifdef LOCAL
    #define READ_FILE freopen("Input.txt","r",stdin);
    #define WRITE_FILE freopen("Output.txt","w",stdout);
#else
    #define READ_FILE 
    #define WRITE_FILE 
#endif
#define REP(x) for(int i=1;i<=x;i++)
#define int long long
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define MAX_N 310
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD  1234567891LL
#define INF 1e18
#define INF_NEG -1e18
#define pii pair<int,int>
#define tiib tuple<int,int,bool>
#define tiii tuple<int,int,int>
#define midle (left+right)/2   

using namespace std;
using namespace __gnu_pbds;

int mov_r[] = { 0, 0, 1,-1};
int mov_c[] = { 1,-1, 0, 0};





signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    int answer=0, nA,nB;
    cin>>nA>>nB;
    deque<int> A(nA),B(nB);
    for(int i=0;i<nA;i++) cin>>A[i];
    for(int i=0;i<nB;i++) cin>>B[i];
    
    sort(B.rbegin(),B.rend());
    sort(A.rbegin(),A.rend());


    while(!A.empty() && !B.empty()){
        if(A.front() > B.front()){
            answer+=2;
            A.pop_front();
            B.pop_front();
        }else{
            B.pop_front();
        }
    }

    answer+= A.size();

    cout<<answer<<ENDL;
    
    return 0; 
}