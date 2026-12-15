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

void reflex(vector<vi>& maze){
    vector<vi> aux = maze;
    int n = sz(maze);
    for0(i,n){
        for0(j,n){
            maze[i][j] = aux[n-i-1][j];
        }
    }
}

void rotate(vector<vi>& maze){
    vector<vi> aux = maze;
    int n = sz(maze);
    for0(i,n){
        for0(j,n){
            maze[j][n-i-1] = aux[i][j];
        }
    }
}

void solver(){
    vector<set<int>> graf(10000);
    string s;
    set<int> nums;
    while(cin>>s){
        int u = 0;
        int idx = 0;
        while(s[idx] != '-'){
            u *= 10;
            u += s[idx] - '0';
            idx++;
        }
        nums.insert(u);

        idx++;
        while(idx < sz(s)){
            int v = 0;
            while(idx < sz(s) && s[idx] != ','){
                v *= 10;
                v += s[idx] - '0';
                idx++;
            }

            nums.insert(v);
            graf[u].insert(v);
            graf[v].insert(u);
            idx++;
        }
    }

    // PARTE 1
    int r = sqrt(sz(nums));
    vector<vb> pos(4, vb(10000));
    int wh = 0;
    for1(i,9999){
        if(sz(graf[i]) != 2) continue;
        vi dis(10000);
        vb vis(10000); vis[i] = 1;
        queue<int> q; q.push(i);
        int cnt = 0;
        while(!q.empty()){
            int u = q.front(); q.pop();
            for(int v : graf[u]){
                if(vis[v]) continue;
                vis[v] = 1;
                dis[v] = dis[u] + 1;
                q.push(v);
                
                if(dis[v] == r - 1){
                    pos[wh][v] = 1;
                    cnt++;
                }
            }
        }

        wh++;
    }

    for0(i,10000){
        if(pos[0][i] && pos[1][i] && pos[2][i] && pos[3][i]){
            cout<<i<<endl;
        }
    }

    // PARTE 2
    int sou = 0;
    for1(i,2026) if(sz(graf[i]) == 2) sou = i;
    vector<vi> maze(41, vi(41)); maze[0][0] = sou;
    vii coords(2027); coords[sou] = {0,0};
    vb vis(2027); vis[sou] = 1;
    queue<int> q; q.push(sou);
    int lev = -1;
    while(!q.empty()){
        int u = q.front(); q.pop();
        int y = coords[u].fi, x = coords[u].se;
        if(x + y < r - 1){
            if(x+y > lev){
                lev = x+y;
                for(int v : graf[u]){
                    if(!vis[v] && sz(graf[v]) < 4){
                        vis[v] = 1;
                        q.push(v);
                        maze[y+1][x] = v;
                        coords[v] = {y+1, x};
                        break;
                    }
                }
            }
            for(int v : graf[u]){
                if(!vis[v]){
                    vis[v] = 1;
                    q.push(v);
                    maze[y][x+1] = v;
                    coords[v] = {y, x+1};
                    break;
                }
            }
        }
        else{
            if(!y) continue;
            for(int v : graf[u]){
                if(!vis[v]){
                    vis[v] = 1;
                    q.push(v);
                    maze[y][x+1] = v;
                    coords[v] = {y, x+1};
                    break;
                }
            }
        }
    }

    for0(i,4){
        pii p1, p2, p3, px;
        for0(i,r){
            for0(j,r){
                if(maze[i][j] == 1) p1 = {i, j};
                if(maze[i][j] == 2) p2 = {i, j};
                if(maze[i][j] == 3) p3 = {i, j};
                if(maze[i][j] == 2026) px = {i, j};
            }
        }

        if(p2.fi - p1.fi == -18 && p2.se - p1.se ==  29 && 
           p3.fi - p1.fi ==   9 && p3.se - p1.se ==   5 && 
           p3.fi - p2.fi ==  27 && p3.se - p2.se == -24){
            cout<<47 + px.fi - p1.fi<<' '<<30 + px.se - p1.se<<endl;
            return;
        }

        reflex(maze);
        for0(i,r){
            for0(j,r){
                if(maze[i][j] == 1) p1 = {i, j};
                if(maze[i][j] == 2) p2 = {i, j};
                if(maze[i][j] == 3) p3 = {i, j};
                if(maze[i][j] == 2026) px = {i, j};
            }
        }

        if(p2.fi - p1.fi == -18 && p2.se - p1.se ==  29 && 
           p3.fi - p1.fi ==   9 && p3.se - p1.se ==   5 && 
           p3.fi - p2.fi ==  27 && p3.se - p2.se == -24){
            cout<<47 + px.fi - p1.fi<<' '<<30 + px.se - p1.se<<endl;
            return;
        }

        reflex(maze);
        rotate(maze);
    }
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
