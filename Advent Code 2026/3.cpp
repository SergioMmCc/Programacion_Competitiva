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
// #include<ext/pb_ds/assoc_container.hpp>
// using namespace __gnu_pbds;
// using indexed_set = tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INFL = 1000000000000000001;
const int INF = 1e9 + 1;
// const ll MOD = 1e9 + 7;

void solver(){
    vs a;
    string s;
    while(cin>>s) a.pb(s);

    int n = sz(a), m = sz(a[0]);

    // PARTE 1
    int ans = 0;
    for0(i,n){
        for0(j,m){
            if(a[i][j] != '#') continue;
            for(int k = 1; i + k < n && j + k < m; k++){
                if(a[i+k][j] == '#' && a[i][j+k] == '#' && a[i+k][j+k] == '#') ans++;
            }
        }
    }

    cout<<ans<<endl;


    // PARTE 2, sumando al resultado de la parte 1
    for0(i,n){
        for0(j,m){
            if(a[i][j] != '#') continue;
            for1(k,n-1){
                for1(l,m-1){
                    if(i-l >= 0 && i-l < n && j+k >= 0 && j+k < m &&
                       i+k-l >= 0 && i+k-l < n && j+l+k >= 0 && j+l+k < m &&
                       i+k >= 0 && i+k < n && j+l >= 0 && j+l < m &&
                       a[i-l][j+k] == '#' && a[i+k-l][j+l+k] == '#' && a[i+k][j+l] == '#')
                    ans++;
                }
            }
        }
    }

    cout<<ans<<endl;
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