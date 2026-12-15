#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define db(x) cerr<< #x<<" "<<x<<endl
#define for0(i,n) for(int i = 0; i < (int)n; i++)
#define for1(i,n) for(int i = 1; i <= (int)n; i++)
#define forlr(i,l,r) for(int i = (int)l; i <= (int)r; i++)
#define forn1(i,n) for(int i = (int)n; i > 0; i--)
#define forn0(i,n) for(int i = (int)(n) - 1; i >= 0; i--)
#define forrl(i,l,r) for(int i = (int)r; i >= (int)l; i--)
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(), a.end()
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pqueue priority_queue
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
typedef vector<string> vs;
typedef vector<bool> vb;
typedef vector<pii> vii;
typedef vector<pll> vll;
// #include<ext/pb_ds/assoc_container.hpp> // Poner arriba de #define int long long si lo hay
// using namespace __gnu_pbds;
// using indexed_set = tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INFL = 1000000000000000001;
const int INF = 1e9 + 1;
// const ll MOD = 1e9 + 7;

map<char, ll> cost = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};

vs a;
int n, m;

ll getCost(){
    ll ans = 0;
    for0(i,n){
        for0(j,m){
            ll fact = 1 + i + 1000*(ll)j;
            ans += fact * cost[a[i][j]];
        }
    }

    return ans;
}

void printA(){
    for0(i,n){
        for0(j,m){
            cout<<a[i][j];
        }
        cout<<endl;
    }
}

bool goLeft(int i, int j){
    return j > 0 && (a[i][j-1] == 'F' || a[i][j-1] == 'L' || a[i][j-1] == '-');
}
bool goRight(int i, int j){
    return j < m-1 && (a[i][j+1] == '7' || a[i][j+1] == 'J' || a[i][j+1] == '-');
}
bool goUp(int i, int j){
    return i > 0 && (a[i-1][j] == 'F' || a[i-1][j] == '7' || a[i-1][j] == '|');
}
bool goDown(int i, int j){
    return i < n-1 && (a[i+1][j] == 'L' || a[i+1][j] == 'J' || a[i+1][j] == '|');
}

bool blockLeft(int i, int j){
    return j == 0 || a[i][j-1] == '7' || a[i][j-1] == 'J' || a[i][j-1] == '|' || a[i][j-1] == '#';
}
bool blockRight(int i, int j){
    return j == m-1 || a[i][j+1] == 'L' || a[i][j+1] == 'F' || a[i][j+1] == '|' || a[i][j+1] == '#';
}
bool blockUp(int i, int j){
    return i == 0 || a[i-1][j] == 'L' || a[i-1][j] == 'J' || a[i-1][j] == '-' || a[i-1][j] == '#';
}
bool blockDown(int i, int j){
    return i == n-1 || a[i+1][j] == 'F' || a[i+1][j] == '7' || a[i+1][j] == '-' || a[i+1][j] == '#';
}

struct DSURollback {
    vi p, len;
    stack<pii> st; stack<int> save;
    int comps;

    DSURollback(int n) : p(n), len(n, 1), comps(n) { iota(all(p), 0); }
    int find(int x){
        while(p[x] != x) x = p[x];
        return x;
    }
    bool join(int a, int b){
        a = find(a); b = find(b);
        if(a == b) return 0;
        if(len[a] < len[b]) swap(a, b);
        p[b] = a; len[a] += len[b]; comps--;
        st.push({a, b});
        return 1;
    }
    void checkpoint() { save.push(sz(st)); }
    void rollback(){ // Deshace hasta el ultimo checkpoint
        if(save.empty()) save.push(0); // Si no habia checkpoint, borrar todo
        while(sz(st) > save.top()){
            auto [a, b] = st.top(); st.pop();
            len[a] -= len[b]; p[b] = b; comps++;
        }
        save.pop();
    }
};

int cnt = 0;
pii next(int y, int x){
    if(x == m-1) return {y+1, 0};
    return {y, x+1};
}

bool backtracking(int y, int x, DSURollback& uf){
    if(y == n-1 && x == m-1){
        assert(a[y][x] == 'J');
        uf.join(m*n - 1, m*n - 2);
        uf.join(m*n - 1, m*n - 1 - m);
        return uf.comps == cnt+1;
    }

    pii wh = next(y, x);
    int u = wh.fi, v = wh.se;
    if(a[y][x] == '#'){
        return backtracking(u, v, uf);
    }
    if(a[y][x] == '|'){
        if(uf.find((y-1)*m + x) == uf.find((y+1)*m + x)) return 0;

        uf.checkpoint();
        uf.join((y-1)*m + x, y*m + x);
        if(backtracking(u, v, uf)) return 1;
        uf.rollback();
        return 0;
    }
    if(a[y][x] == '-'){
        if(uf.find(y*m + x - 1) == uf.find(y*m + x + 1)) return 0;

        uf.checkpoint();
        uf.join(y*m + x - 1, y*m + x);
        if(backtracking(u, v, uf)) return 1;
        uf.rollback();
        return 0;
    }
    if(a[y][x] == 'F'){
        if(uf.find((y+1)*m + x) == uf.find(y*m + x + 1)) return 0;

        uf.checkpoint();
        if(backtracking(u, v, uf)) return 1;
        uf.rollback();
        return 0;
    }
    if(a[y][x] == '7'){
        if(uf.find((y+1)*m + x) == uf.find(y*m + x - 1)) return 0;
        
        uf.checkpoint();
        uf.join(y*m + x, y*m + x - 1);
        if(backtracking(u, v, uf)) return 1;
        uf.rollback();
        return 0;
    }
    if(a[y][x] == 'L'){
        if(uf.find((y-1)*m + x) == uf.find(y*m + x + 1)) return 0;

        uf.checkpoint();
        uf.join(y*m + x, (y-1)*m + x);
        if(backtracking(u, v, uf)) return 1;
        uf.rollback();
        return 0;
    }
    if(a[y][x] == 'J'){
        if(uf.find((y-1)*m + x) == uf.find(y*m + x - 1)) return 0;

        uf.checkpoint();
        uf.join(y*m + x, (y-1)*m + x);
        uf.join(y*m + x, y*m + x - 1);
        if(backtracking(u, v, uf)) return 1;
        uf.rollback();
        return 0;
    }
    
    if(!blockUp(y, x) && !blockDown(y, x) && !goLeft(y, x) && !goRight(y, x) && 
       uf.find((y-1)*m + x) != uf.find((y+1)*m + x)){ // Probar |

        uf.checkpoint();
        a[y][x] = '|';
        uf.join(y*m + x, (y-1)*m + x);
        if(backtracking(u, v, uf)) return 1;
        a[y][x] = '.';
        uf.rollback();
    }
    if(!blockLeft(y, x) && !blockRight(y, x) && !goUp(y, x) && !goDown(y, x) && 
       uf.find(y*m + x - 1) != uf.find(y*m + x + 1)){ // Probar -

        uf.checkpoint();
        a[y][x] = '-';
        uf.join(y*m + x, y*m + x - 1);
        if(backtracking(u, v, uf)) return 1;
        a[y][x] = '.';
        uf.rollback();
       }
    if(!blockRight(y, x) && !blockDown(y, x) && !goUp(y, x) && !goLeft(y, x) && 
       uf.find((y+1)*m + x) != uf.find(y*m + x + 1)){ // Probar F
        
        uf.checkpoint();
        a[y][x] = 'F';
        if(backtracking(u, v, uf)) return 1;
        a[y][x] = '.';
        uf.rollback();
    }
    if(!blockLeft(y, x) && !blockDown(y, x) && !goUp(y, x) && !goRight(y, x) && 
       uf.find((y+1)*m + x) != uf.find(y*m + x - 1)){ // Probar 7
        
        uf.checkpoint();
        a[y][x] = '7';
        uf.join(y*m + x, y*m + x - 1);
        if(backtracking(u, v, uf)) return 1;
        a[y][x] = '.';
        uf.rollback();
    }
    if(!blockRight(y, x) && !blockUp(y, x) && !goDown(y, x) && !goLeft(y, x) && 
       uf.find((y-1)*m + x) != uf.find(y*m + x + 1)){ // Probar L
        
        uf.checkpoint();
        a[y][x] = 'L';
        uf.join(y*m + x, (y-1)*m + x);
        if(backtracking(u, v, uf)) return 1;
        a[y][x] = '.';
        uf.rollback();
    }
    if(!blockLeft(y, x) && !blockUp(y, x) && !goDown(y, x) && !goRight(y, x) && 
       uf.find((y-1)*m + x) != uf.find(y*m + x - 1)){ // Probar J
        
        uf.checkpoint();
        a[y][x] = 'J';
        uf.join(y*m + x, (y-1)*m + x);
        uf.join(y*m + x, y*m + x - 1);
        if(backtracking(u, v, uf)) return 1;
        a[y][x] = '.';
        uf.rollback();
    }

    return 0;
}

void solver(){
    string s;
    while(cin>>s) a.pb(s);

    n = sz(a), m = sz(a[0]);

    // PARTE 1
    bool add = 1;
    int iter = 0;
    while(add && iter < 1000){
        add = 0;
        iter++;

        for0(i,n){
            for0(j,m){
                if(a[i][j] != '.') continue;

                // Agregar |
                if((blockLeft(i,j) && blockRight(i,j) && !blockUp(i,j) && !blockDown(i,j)) || 
                   (goUp(i,j) && goDown(i,j))){
                    a[i][j] = '|';
                    add = 1;
                   }

                // Agregar -
                else if((blockUp(i,j) && blockDown(i,j) && !blockLeft(i,j) && !blockRight(i,j)) ||
                   (goLeft(i,j) && goRight(i,j))){
                    a[i][j] = '-';
                    add = 1;
                   }

                // Agregar F
                else if((blockUp(i,j) && blockLeft(i,j) && !blockDown(i,j) && ! blockRight(i,j)) || 
                   (goRight(i,j) && goDown(i,j))){
                    a[i][j] = 'F';
                    add = 1;
                   }
                // Agregar 7
                else if((blockUp(i,j) && blockRight(i,j) && !blockDown(i,j) && !blockLeft(i,j)) || 
                   (goLeft(i,j) && goDown(i,j))){
                    a[i][j] = '7';
                    add = 1;
                   }
                // Agregar L
                else if((blockDown(i,j) && blockLeft(i,j) && !blockUp(i,j) && !blockRight(i,j)) || 
                   (goRight(i,j) && goUp(i,j))){
                    a[i][j] = 'L';
                    add = 1;
                   }
                // Agregar J
                else if((blockDown(i,j) && blockRight(i,j) && !blockUp(i,j) && !blockLeft(i,j)) || 
                  (goLeft(i,j) && goUp(i,j))){
                    a[i][j] = 'J';
                    add = 1;
                  }
            }
        }
    }

    cout<<getCost()<<endl;

    // PARTE 2
    for0(i,n){
        for0(j,m){
            if(a[i][j] == '#') cnt++;
        }
    }

    DSURollback uf(n*m);
    backtracking(0, 0, uf);

    cout<<getCost()<<endl;
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // freopen("name.in", "r", stdin);
	// freopen("name.out", "w", stdout);
    int t = 1;
    // cin>>t;
    while(t--){
        solver();
    }

    return 0;
}
