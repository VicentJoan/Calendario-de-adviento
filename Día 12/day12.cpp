// Day 12 - Unfathomable Workshop
// Recursion + programacion dinamica (memoizacion por nivel y tipo de sala).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll INF = (ll)4e18;
int M = 1;
int EXPANSIONES = 8;

int B, nt;                  // B = lado de la sala (5), nt = numero de tipos de sala
map<char,int> idOf;
vector<vector<vector<int>>> tmpl;  // tmpl[tipo][fila][col] = tipo hijo
vector<vector<string>> grid;       // grid[tipo] = mapa # / .

vector<char> alc;
struct Mat { int n; vector<ll> d; };  // distancias entre puertas del borde de un bloque

ll pw(int b, int e){ ll r = 1; while(e--) r *= b; return r; }
ll cen(int e){ return (pw(B,e) - 1) / 2; }
int npAt(int k){ return (int)pw(B, min(k, M)); }   // puertas "utiles" por lado en nivel k

void leerEntrada(){
    vector<string> L; string s;
    while(getline(cin, s)){ while(!s.empty() && s.back()=='\r') s.pop_back(); L.push_back(s); }
    vector<char> nm; vector<vector<string>> tp;
    for(size_t i = 0; i < L.size();){
        if(L[i].rfind("Room", 0) == 0){
            char name = L[i][6]; i++;
            vector<string> a, b;
            while(i < L.size() && L[i].empty()) i++;
            while(i < L.size() && !L[i].empty()) a.push_back(L[i++]);
            while(i < L.size() && L[i].empty()) i++;
            while(i < L.size() && !L[i].empty()) b.push_back(L[i++]);
            nm.push_back(name); tp.push_back(a); grid.push_back(b);
        } else i++;
    }
    nt = nm.size(); B = tp[0].size();
    for(int c = 0; c < nt; c++) idOf[nm[c]] = c;
    tmpl.assign(nt, vector<vector<int>>(B, vector<int>(B)));
    for(int c = 0; c < nt; c++)
        for(int a = 0; a < B; a++)
            for(int b = 0; b < B; b++) tmpl[c][a][b] = idOf[tp[c][a][b]];
}

// Caso base (nivel 0): BFS dentro de una sala entre sus 4 puertas (0=arriba,1=dcha,2=abajo,3=izq)
vector<Mat> nivel0(){
    vector<Mat> R(nt);
    int p = B / 2;
    int dr[4] = {0, p, B-1, p}, dc[4] = {p, B-1, p, 0};
    for(int c = 0; c < nt; c++){
        R[c].n = 4; R[c].d.assign(16, INF);
        for(int s = 0; s < 4; s++){
            if(grid[c][dr[s]][dc[s]] != '.') continue;
            vector<vector<ll>> dist(B, vector<ll>(B, INF));
            queue<pair<int,int>> q; q.push({dr[s], dc[s]}); dist[dr[s]][dc[s]] = 0;
            int ar[4] = {1,-1,0,0}, ac[4] = {0,0,1,-1};
            while(!q.empty()){
                auto [r, cc] = q.front(); q.pop();
                for(int t = 0; t < 4; t++){
                    int nr = r + ar[t], nc = cc + ac[t];
                    if(nr<0 || nc<0 || nr>=B || nc>=B || grid[c][nr][nc] != '.' || dist[nr][nc] < INF) continue;
                    dist[nr][nc] = dist[r][cc] + 1; q.push({nr, nc});
                }
            }
            for(int t = 0; t < 4; t++) R[c].d[s*4 + t] = dist[dr[t]][dc[t]];
        }
    }
    return R;
}

// Grafo formado por los BxB hijos (nivel k) de un bloque de nivel k+1
struct Ctx {
    int k, np, n, c; const vector<Mat>* P;
    // puerta J del lado s2 del bloque padre -> nodo del grafo de hijos
    int nodoDe(int s2, ll J, int kp) const {
        int e2 = max(0, kp - M);
        ll I = J * pw(B, e2) + cen(e2);
        ll bk = pw(B, k);
        int a, b, s; ll i;
        if(s2 == 3)      { a = I / bk; i = I % bk; b = 0;   s = 3; }
        else if(s2 == 1) { a = I / bk; i = I % bk; b = B-1; s = 1; }
        else if(s2 == 0) { b = I / bk; i = I % bk; a = 0;   s = 0; }
        else             { b = I / bk; i = I % bk; a = B-1; s = 2; }
        int e = max(0, k - M);
        ll j = (i - cen(e)) / pw(B, e);
        return ((a*B + b)*4 + s)*np + (int)j;
    }
};

void dijkstra(const Ctx& cx, vector<ll>& dist, const vector<int>& srcs){
    int np = cx.np, n = cx.n;
    dist.assign(B*B*n, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
    for(int s : srcs){ dist[s] = 0; pq.push({0, s}); }
    while(!pq.empty()){
        auto [d, u] = pq.top(); pq.pop();
        if(d > dist[u]) continue;
        int ch = u / n, lu = u % n, a = ch / B, b = ch % B;
        const Mat& m = (*cx.P)[tmpl[cx.c][a][b]];
        const ll* fila = &m.d[(size_t)lu * n];
        int base = ch * n;
        for(int lv = 0; lv < n; lv++){          // moverse dentro del hijo
            if(fila[lv] >= INF) continue;
            ll nd = d + fila[lv];
            if(nd < dist[base + lv]){ dist[base + lv] = nd; pq.push({nd, base + lv}); }
        }
        int s = lu / np, j = lu % np, v = -1;   // saltar al hijo vecino (1 paso)
        if(s == 1 && b + 1 < B)      v = (ch + 1)*n + 3*np + j;
        else if(s == 3 && b > 0)     v = (ch - 1)*n + 1*np + j;
        else if(s == 2 && a + 1 < B) v = (ch + B)*n + 0*np + j;
        else if(s == 0 && a > 0)     v = (ch - B)*n + 2*np + j;
        if(v >= 0 && d + 1 < dist[v]){ dist[v] = d + 1; pq.push({d + 1, v}); }
    }
}

// Paso recursivo: matrices del nivel k+1 a partir de las del nivel k
vector<Mat> siguienteNivel(const vector<Mat>& P, int k){
    int np = npAt(k), n = 4*np, npp = npAt(k+1), nn = 4*npp;
    vector<Mat> R(nt);
    for(int c = 0; c < nt; c++){
        if(!alc[c]) continue;
        Ctx cx{k, np, n, c, &P};
        R[c].n = nn; R[c].d.assign((size_t)nn*nn, INF);
        vector<int> nodos(nn); vector<ll> dist;
        for(int s2 = 0; s2 < 4; s2++)
            for(int J = 0; J < npp; J++) nodos[s2*npp + J] = cx.nodoDe(s2, J, k+1);
        for(int u = 0; u < nn; u++){
            dijkstra(cx, dist, {nodos[u]});
            for(int v = 0; v < nn; v++) R[c].d[(size_t)u*nn + v] = dist[nodos[v]];
        }
    }
    return R;
}

int main(int argc,char**argv){
    if(argc>1) M=atoi(argv[1]);
    if(argc>2) EXPANSIONES=atoi(argv[2]);
    leerEntrada();
    int K = EXPANSIONES + 1, raiz = idOf['T'];
    alc.assign(nt,0); { vector<int> st={raiz}; alc[raiz]=1; while(!st.empty()){int c=st.back(); st.pop_back(); for(auto&r:tmpl[c]) for(int x:r) if(!alc[x]){alc[x]=1; st.push_back(x);} } }
    vector<Mat> P = nivel0();
    for(int k = 0; k < K - 1; k++) P = siguienteNivel(P, k);   // memoizado nivel a nivel

    // Ultimo nivel: Dijkstra multi-origen (toda la columna izquierda) hasta la derecha
    int k = K - 1, np = npAt(k), n = 4*np, npp = npAt(K);
    Ctx cx{k, np, n, raiz, &P};
    vector<int> srcs, dest; vector<ll> dist;
    for(int J = 0; J < npp; J++){ srcs.push_back(cx.nodoDe(3, J, K)); dest.push_back(cx.nodoDe(1, J, K)); }
    dijkstra(cx, dist, srcs);
    ll mejor = INF;
    for(int t : dest) mejor = min(mejor, dist[t]);
    printf("%lld\n", mejor);
}
