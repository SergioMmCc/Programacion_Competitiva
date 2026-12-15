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

int getpos(string s){
    for0(i,sz(s)) if(s[i] == '#') return i;
    return 0;
}

int getnum(){
    int n; cin>>n;
    string s; cin>>s;
    int num = 1, cur = getpos(s);

    for1(i,n-1){
        cin>>s;
        int next = getpos(s);
        num <<= 1;
        if(next == cur-1) num |= 1;
        cur = next;
    }

    // cout<<"num -> "<<num<<endl;
    return num;
}

void solver(){
    int ans = getnum() + getnum();

    int st = 0;
    int mini = 0, maxi = 0;
    vi save(1);
    // cout<<"ans -> "<<ans<<endl;
    while(ans > 1){
        if(ans & 1) st++;
        else st--;
        ans >>= 1;

        mini = min(mini, st);
        maxi = max(maxi, st);
        save.pb(st);
    }

    for0(i,sz(save)) save[i] -= mini;
    maxi -= mini;


    // cout<<maxi<<' '<<mini<<endl;
    cout<<sz(save)<<endl;
    forn0(i,sz(save)){
        string aux = "";
        for0(i,maxi + 1) aux += '.';
        aux[save[i]] = '#';
        cout<<aux<<endl;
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
