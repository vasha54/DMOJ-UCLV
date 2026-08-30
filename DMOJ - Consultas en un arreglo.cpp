/**
 * DMOJ - Consultas en un arreglo
 * Temática: Segment Tree + Números primos
 *
 * Idea: Dado un arreglo de N enteros, se deben procesar Q operaciones:
 *   1) update(i, x): reemplazar la posición i por x.
 *   2) count(a, b): contar cuántos números primos hay en [a, b].
 *   3) find(a, b): retornar el mayor número no primo en [a, b],
 *      o "NO ANSWER" si no existe.
 *
 * Se precalcula una criba lineal hasta 2,000,000 para detectar rápidamente
 * si un valor es primo usando búsqueda binaria sobre el vector de primos.
 *
 * Cada nodo del segment tree guarda:
 *   countPrime  : cantidad de primos en su rango.
 *   maxNotPrime : mayor valor no primo en su rango (0 si no hay).
 *   numero      : no se usa en las operaciones, solo en hojas.
 *
 * La combinación de dos nodos es aditiva para countPrime y toma el máximo
 * para maxNotPrime. Las actualizaciones son puntuales y las consultas se
 * responden en O(log N).
 *
 * Complejidad: O(MAX_PRIMES + N + Q log N), suficiente para N, Q ≤ 100000.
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
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define pii pair<int,int>
#define tiii tuple<int,int,int>
#define MAX_N 100005
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2

using namespace std;

struct Node {
    int numero;
    int maxNotPrime;
    int countPrime;
};

int n, Q, operation;
int arr[MAX_N];
Node tree_[MAX_TREE];

vector<int> lp(MAX_PRIMES+1);
vector<int> primes;

inline void cribe_lineal(){
    for(int i=2; i <= MAX_PRIMES; ++i) {
        if(lp[i] == 0) {
            lp[i] = i;
            primes.push_back(i);
        }
        for(int j=0; j < (int)primes.size() && primes[j] <= lp[i] && i*primes[j] <= MAX_PRIMES; ++j) {
            lp[i * primes[j]] = primes[j];
        }
    }
}

inline Node merge(const Node &a, const Node &b) {
    Node r;
    r.countPrime = a.countPrime + b.countPrime;
    r.maxNotPrime = max(a.maxNotPrime,b.maxNotPrime);
    return r;
}

void build(int node, int left, int right) {
    if (left == right) {
        bool is_prime = binary_search(primes.begin(),primes.end(),arr[left]);
        tree_[node] = is_prime ? Node{arr[left], 0, 1} : Node{arr[left], arr[left], 0};
        return;
    }
    build(2 * node, left, MID);
    build(2 * node + 1, MID + 1, right);
    tree_[node] = merge(tree_[2 * node], tree_[2 * node + 1]);
}

void update(int node, int left, int right, int pos, int value) {
    if (left == right) {
        arr[pos] = value;
        bool is_prime = binary_search(primes.begin(),primes.end(),arr[left]);
        tree_[node] = is_prime ? Node{arr[left], 0, 1} : Node{arr[left], arr[left], 0};
        return;
    }
    if (pos <= MID) update(2 * node, left, MID, pos, value);
    else update(2 * node + 1, MID + 1, right, pos, value);
    tree_[node] = merge(tree_[2 * node], tree_[2 * node + 1]);
}

Node query(int node, int left, int right, int ql, int qr) {
    if (qr < left || right < ql) return Node{0, 0, 0};
    if (ql <= left && right <= qr) return tree_[node];
    Node l = query(2 * node, left, MID, ql, qr);
    Node r = query(2 * node + 1, MID + 1, right, ql, qr);
    return merge(l, r);
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    cribe_lineal();
    cin>>n>>Q;
    for(int i=1;i<=n;i++) cin>>arr[i];

    build(1,1,n);
    int i, x, a, b;
    Node answer;
    for(int q=0;q<Q;q++){
        cin>>operation;
        switch (operation)
        {
        case 1:
            cin>>i>>x;
            update(1,1,n,i,x); 
            break;
        case 2:
            cin>>a>>b;
            a = max(a,1LL);
            b = max(b,1LL);
            answer = query(1,1,n,min(a,b),max(a,b));
            cout<<answer.countPrime<<ENDL;
            break;
        case 3:
            cin>>a>>b;
            a = max(a,1LL);
            b = max(b,1LL);
            answer = query(1,1,n,min(a,b),max(a,b));
            if(answer.maxNotPrime==0) cout<<"NO ANSWER"<<ENDL;
            else cout<<answer.maxNotPrime<<ENDL;
            break;
        
        }
    }

    return 0;
}