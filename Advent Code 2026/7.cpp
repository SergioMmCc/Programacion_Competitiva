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
typedef pair<string, pll> psll;
typedef pair<string, string> pss;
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
const ll MOD = 1e9 + 7;

pll strToNum(string s){
    ll num = 0;
    int idx = 0;
    ll mul = 1;
    if(s[idx] == '-'){
        mul = -1;
        idx++;
    }
    else if(s[idx] == '+'){
        idx++;
    }

    while(s[idx] != ','){
        num *= 10;
        num += s[idx] - '0';
        idx++;
    }

    ll ans1 = mul * num;

    num = 0;
    idx++;
    mul = 1;
    if(s[idx] == '-'){
        mul = -1;
        idx++;
    }
    else if(s[idx] == '+'){
        idx++;
    }

    while(idx < sz(s)){
        num *= 10;
        num += s[idx] - '0';
        idx++;
    }

    ll ans2 = mul * num;
    return {ans1, ans2};
}

vector<pair<string, pss>> bet;
vector<pair<string, psll>> add;
vector<pair<string, pll>> loc;

const ld eps = 1e-6;

int gauss(vector<vector<ld>> &a, vector<ld> &ans){
    int n = sz(a), m = sz(a[0]) - 1;
    vi where(m, -1);
    for(int col=0, row=0; col<m && row<n; ++col){
        int sel = row;
        forlr(i,row,n-1)
            if(abs(a[i][col]) > abs(a[sel][col])) sel = i;
        if(abs(a[sel][col]) < eps) continue;

        forlr(i,col,m) swap(a[sel][i], a[row][i]);
        where[col] = row;

        for0(i,n){
            if(i != row){
                ld c = a[i][col] / a[row][col];
                for(int j=col; j<=m; ++j) a[i][j] -= a[row][j] * c;
            }
        }
        ++row;
    }

    ans.assign(m, 0);
    for0(i,m){
        if(where[i] != -1) ans[i] = a[where[i]][m] / a[where[i]][i];
    }
    for0(i,n){
        ld sum = 0;
        for0(j,m) sum += ans[j] * a[i][j];
        if(abs(sum - a[i][m]) > eps) return 0;
    }

    for0(i,m) if(where[i] == -1) return INF; // infinitas soluciones
    return 1;
}

void solver(){
    int idx = 0;
    map<string, int> mape;
    string u;
    set<string> nodes;
    while(cin>>u){
        if(mape.find(u) == mape.end()){
            mape[u] = idx;
            idx++;
        }
        nodes.insert(u);
        string trash; cin>>trash; cin>>trash;
        if(trash[0] == 'a'){
            cin>>trash;
            loc.pb({u, strToNum(trash)});
        }
        else if(trash[0] == 'b'){
            // cout<<"bet -> "<<u<<endl;
            string v, w;
            cin>>v>>trash>>w;

            if(mape.find(v) == mape.end()){
                mape[v] = idx;
                idx++;
            }
            if(mape.find(w) == mape.end()){
                mape[w] = idx;
                idx++;
            }
            nodes.insert(v);
            nodes.insert(w);
            bet.pb({u, {v, w}});
        }
        else{
            pll aux = strToNum(trash);
            string v;
            cin>>trash>>v;
            if(mape.find(v) == mape.end()){
                mape[v] = idx;
                idx++;
            }
            nodes.insert(v);
            add.pb({u, {v, aux}});
        }
    }
    
    // PARTE 2
    int n = sz(loc) + sz(add) + sz(bet), m = idx;
    vector<vector<ld>> ec1(n, vector<ld>(m+1)), ec2(n, vector<ld>(m+1));
    vector<ld> ans1, ans2;

    int cnt = 0;
    for(auto& x : loc){
        int u = mape[x.fi];
        ec1[cnt][u] = ec2[cnt][u] = 1;
        ec1[cnt][m] = x.se.fi;
        ec2[cnt][m] = x.se.se;
        cnt++;
    }
    for(auto& x : add){
        int u = mape[x.fi];
        ec1[cnt][u] = ec2[cnt][u] = 1;
        int v = mape[x.se.fi];
        ec1[cnt][v] = ec2[cnt][v] = -1;

        ec1[cnt][m] = x.se.se.fi;
        ec2[cnt][m] = x.se.se.se;

        cnt++;
    }
    for(auto& x : bet){
        int u = mape[x.fi];
        ec1[cnt][u] = ec2[cnt][u] = 2;
        int v = mape[x.se.fi], w = mape[x.se.se];
        ec1[cnt][v] = ec2[cnt][v] = ec1[cnt][w] = ec2[cnt][w] = -1;

        cnt++;
    }

    cout<<gauss(ec1, ans1)<<endl;
    cout<<gauss(ec2, ans2)<<endl;

    cout<<ans1[mape["SHOVEL"]]<<','<<ans2[mape["SHOVEL"]]<<endl;
    cout<<ans1[mape["X"]]<<','<<ans2[mape["X"]]<<endl;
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
