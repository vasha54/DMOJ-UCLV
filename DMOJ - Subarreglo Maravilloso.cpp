/**
 * DMOJ - Subarreglo Maravilloso
 * Temática: Observación + Barrido offline, BIT, Intervalos disjuntos (Chtholly)
 *
 * Idea: El intervalo [l,r] es maravilloso si y solo si todo entero v que
 * pertenezca a algún [A_i, B_i - 1] (i en [l,r]) aparece como algún B_k con
 * k en [l,r]. Como B_i siempre pertenece a [A_i, B_i], esto equivale a:
 *
 *        |U| == |S|
 *
 *   U = unión (como conjunto de enteros) de los intervalos [A_i, B_i], i en [l,r]
 *   S = conjunto de valores distintos de B[l..r]
 *
 * Necesidad: el ÚLTIMO elemento que cruza v necesita un compañero en v, que ya
 *   nunca podrá subir, por lo que termina en v => existe B_k = v.
 * Suficiencia: se procesan los valores de menor a mayor; el elemento con
 *   B_k = v actúa de ancla y todos los demás que están en v suben usándolo.
 *
 * Algoritmo (offline, barrido por R creciente):
 *   - |S|: BIT sobre la última aparición de cada valor de B.
 *   - |U|: mapa de intervalos disjuntos con "last" = mayor índice i <= R que
 *     cubre ese tramo (asignación por rango). Un BIT indexado por "last"
 *     guarda las longitudes; |U| de [L,R] = suma de longitudes con last >= L.
 *
 * Complejidad: O((N + Q) log N) amortizado.
 */

#include <bits/stdc++.h>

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
#define int long long
#define REP(x) for(int i=0;i<x;i++)
#define FOR(i,c) for(__typeof((c).begin())i=(c).begin();i!=(c).end();++i)
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define pii pair<int,int>
#define tiii tuple<int,int,int>
#define MAX_N 250005
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

struct BIT {
    int n;
    vector<int> t;
    void init(int n_) { n = n_; t.assign(n + 1, 0); }
    void add(int i, int v) { for (++i; i <= n; i += i & -i) t[i] += v; }
    int sum(int i) { 
        int s = 0;
        for (++i; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

map<int, pii> iv;

void split(int pos) {
    auto it = iv.upper_bound(pos);
    if (it == iv.begin()) return;
    --it;
    if (it->first < pos && it->second.first >= pos) {
        int e = it->second.first, lst = it->second.second;
        it->second.first = pos - 1;
        iv[pos] = {e, lst};
    }
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int n, q;
    cin >> n >> q;

    vector<int> A(n), B(n);
    for (int i = 0; i < n; ++i) cin >> A[i] >> B[i];
    
    
    vector<int> L(q), R(q);
    vector<vector<int>> porR(n);
    for (int i = 0; i < q; ++i) {
        cin >> L[i] >> R[i];               
        porR[R[i]].push_back(i);
    }

    
    vector<int> vals(B.begin(), B.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> ultimo(vals.size(), -1);

    BIT bitD, bitU;
    bitD.init(n);
    bitU.init(n);

    vector<bool> ans(q);

    for (int r = 0; r < n; ++r) {
        
        int id = lower_bound(vals.begin(), vals.end(), B[r]) - vals.begin();
        if (ultimo[id] != -1) bitD.add(ultimo[id], -1);
        bitD.add(r, 1);
        ultimo[id] = r;

        
        int l = A[r], rr = B[r];
        split(l);
        split(rr + 1);
        auto it = iv.lower_bound(l);
        while (it != iv.end() && it->first <= rr) {
            bitU.add(it->second.second, -(it->second.first - it->first + 1));
            it = iv.erase(it);
        }
        iv[l] = {rr, r};
        bitU.add(r, rr - l + 1);

        
        int totalU = bitU.sum(n - 1);
        int totalD = bitD.sum(n - 1);
        for (int qi : porR[r]) {
            int lo = L[qi];
            int uni  = totalU - (lo > 0 ? bitU.sum(lo - 1) : 0);
            int dist = totalD - (lo > 0 ? bitD.sum(lo - 1) : 0);
            ans[qi] = (uni == dist);
        }
    }

    for (int i = 0; i < q; ++i) cout << (ans[i] ? 1 : 0) << " ";

    return 0;
}