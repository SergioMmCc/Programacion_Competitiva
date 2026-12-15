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

vi dy = {-1, 1, 0, 0};
vi dx = {0, 0, 1, -1};

ll calc1(vs& maze, vector<vi>& dis){
    int n = sz(maze), m = sz(maze[0]);
    vii rob;
    queue<pii> q;
    vector<vb> vis(n, vb(m));
    for0(i,n){
        for0(j,m){
            if(maze[i][j] == '@') rob.pb({i, j});
            if(maze[i][j] == 'S'){
                q.push({i, j});
                vis[i][j] = 1;
            }
        }
    }

    while(!q.empty()){
        int uy = q.front().fi, ux = q.front().se; q.pop();
        for0(i,4){
            int vy = uy + dy[i], vx = ux + dx[i];
            if(maze[vy][vx] == '#' || vis[vy][vx]) continue;
            vis[vy][vx] = 1;
            dis[vy][vx] = dis[uy][ux] + 1;
            q.push({vy, vx});
        }
    }

    ll ans = 0;
    for(pii aux : rob) ans += dis[aux.fi][aux.se];
    return ans;
}

string numToStr(int n){
    string ans = "";
    while(n > 0){
        ans += (char)('0' + (n % 10));
        n /= 10;
    }
    reverse(all(ans));
    return ans;
}
int strToNum(string& s){
    int ans = 0;
    for0(i,sz(s)){
        ans *= 10;
        ans += s[i] - '0';
    }

    return ans;
}
vii strToVec(string& s){
    vii ans;
    int idx = 0;
    while(idx < sz(s)){
        string x = "";
        while(s[idx] != ','){
            assert(idx < sz(s));
            x += s[idx];
            idx++;
        }
        idx++;
        string y = "";
        while(s[idx] != ';'){
            assert(idx < sz(s));
            y += s[idx];
            idx++;
        }
        idx++;

        ans.pb({strToNum(x), strToNum(y)});
    }

    return ans;
}

ll calc2(vs& maze, vector<vi>& dis1){
    int n = sz(maze), m = sz(maze[0]);
    string goal = "", st = "";
    map<string, ll> dis;
    pqueue<pair<ll, string>> q;
    int sum = INF;
    for0(j,m){
        for0(i,n){
            if(maze[i][j] == '@'){
                sum = min(sum, dis1[i][j]);
                st += numToStr(j);
                st += ',';
                st += numToStr(i);
                st += ';';
            }
            else if(maze[i][j] == 'S'){
                goal += numToStr(j);
                goal += ',';
                goal += numToStr(i);
                goal += ';';
            }
        }
    }
    // cout<<"st -> "<<st<<endl;
    q.push({-sum, st});
    dis[st] = 0;
    set<string> clo;
    while(!q.empty()){
        string u = q.top().se; q.pop();
        if(clo.find(u) != clo.end()) continue;
        if(u == goal) return dis[u];

        clo.insert(u);
        vii aux = strToVec(u);
        ll disu = dis[u];

        for0(i,4){
            string v = "";
            int sumv = INF;
            for(pii& rob : aux){
                int x = rob.fi + dx[i], y = rob.se + dy[i];
                if(maze[y][x] == '#'){
                    sumv = min(sumv, dis1[rob.se][rob.fi]);
                    v += numToStr(rob.fi);
                    v += ',';
                    v += numToStr(rob.se);
                    v += ';';
                }
                else{
                    sumv = min(sumv, dis1[y][x]);
                    v += numToStr(x);
                    v += ',';
                    v += numToStr(y);
                    v += ';';
                }
            }
            
            if(dis.find(v) != dis.end() && dis[v] <= disu + 1) continue;
            q.push({-sumv - disu, v});
            dis[v] = disu + 1;
        }
    }

    return dis[goal];
}

void solver(){
    int casos; cin>>casos;
    ll ans1 = 1, ans2 = 1;
    for0(i,casos){
        int n; cin>>n;
        vs maze(n);
        for0(i,n) cin>>maze[i];
        int m = sz(maze[0]);
        vector<vi> dis(n, vi(m));
        ans1 *= calc1(maze, dis); // PARTE 1
        ans2 *= calc2(maze, dis); // PARTE 2
    }
    cout<<ans1<<endl<<ans2<<endl;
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
