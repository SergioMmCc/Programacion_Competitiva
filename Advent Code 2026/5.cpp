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

ll change(string s, ll num){
    if(s[1] == '*'){
        num *= s[2] - '0';
    }
    else if(s[1] == '/'){
        num /= s[2] - '0';
    }
    else if(s[2] == '-'){
        ll a = s[1] - '0', b = s[4] - '0';
        if(!a && !num) return b;
        ll aux = 0;
        ll mul = 1;
        while(num > 0){
            if(num % 10 == a) aux += b * mul;
            else aux += (num % 10) *  mul;
            num /= 10;
            mul *= 10;
        }

        num = aux;
    }
    else if(s[1] == 'o'){
        if(num == 0) return 0;
        ll mul = 1;
        while(num >= mul) mul *= 8;
        mul /= 8;

        ll aux = 0;
        while(mul > 0){
            aux *= 10;
            ll add = num / mul;
            aux += add;
            num -= add * mul;
            mul /= 8;
        }

        num = aux;
    }
    else if(s[1] == 'b'){
        num /= 10;
    }
    else{
        num *= 10;
        num += s[1] - '0';
    }

    return num;
}

void solver(){
    vs ops;
    string add;
    while(cin>>add) ops.pb(add);

    int n = sz(ops);

    // PARTE 1
    set<ll> save;
    for0(i,n){
        ll num = change(ops[i], 0);
        save.insert(num);
        for0(j,n){
            ll num1 = change(ops[j], num);
            save.insert(num1);
            for0(k,n){
                ll num2 = change(ops[k], num1);
                save.insert(num2);
            }
        }
    }

    ll ans = 0;
    for(ll x : save) ans += x;
    
    cout<<ans<<endl;

    // PARTE 2
    vb can(10000); can[0] = 1;
    queue<ll> q; q.push(0);
    ll sum = 0;
    while(!q.empty()){
        ll u = q.front(); q.pop();
        for0(i,n){
            ll v = change(ops[i], u);
            if(v > 9999 || can[v]) continue;
            can[v] = 1;
            sum += v;
            q.push(v);
        }
    }

    cout<<sum<<endl;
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
