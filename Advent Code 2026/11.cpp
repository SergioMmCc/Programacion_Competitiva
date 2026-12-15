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

void solver(){
    ll ans = 2026;
    string s;
    while(getline(cin,s)){
        int n = sz(s);
        bool op = s[6] == 'a';
        int idx = op ? 12 : 6;
        ll num = 0;
        if(op){
            bool neg = 0;
            if(s[idx] == '-'){
                neg = 1;
                idx++;
            }
            while(idx < n && s[idx] != ' '){
                num *= 10;
                num += s[idx] - '0';
                idx++;
            }
            if(neg) num *= -1;
        }
        else{
            bool neg = 0;
            if(s[idx] == '-'){
                neg = 1;
                idx++;
            }
            while(s[idx] != ' '){
                num *= 10;
                num += s[idx] - '0';
                idx++;
            }
            if(neg) num *= -1;

            idx += 6;
        }

        if(idx >= n){
            if(op) ans += num;
            else ans = num - ans;
            // cout<<ans<<endl;
            continue;
        }

        idx += 8;
        bool more = s[idx] == '>';
        idx += 2;

        bool neg = 0;
        if(s[idx] == '-'){
            neg = 1;
            idx++;
        }
        ll check = 0;
        while(idx < n){
            check *= 10;
            check += s[idx] - '0';
            idx++;
        }
        if(neg) check *= -1;

        if(more){
            if(ans > check){
                if(op) ans += num;
                else ans = num - ans;
            }
        }
        else{
            if(ans < check){
                if(op) ans += num;
                else ans = num - ans;
            }
        }
        // cout<<ans<<endl;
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
