#include <bits/stdc++.h>

using namespace std;

#define pb push_back
#define eb emplace_back
#define mk make_pair
#define fi first
#define se second

typedef long long ll;
typedef __int128 LL;
typedef pair<int, int> ii;
const int INF = 0x3f3f3f3f;
const double PI = acos(-1.0);

template<class T>
T read (int n) {
    string trash;
    while (n--) {
        cin >> trash;
    }

    T val;
    cin >> val;
    return val;
}

string s;
ll n;

ll len(ll i) {
    ll k = (i * (i+1LL))>>1;
    return n + k;
}

void go(string &s, int i) {
    int n = i;

    while(n >= 0) {
        s += s[i+n];
        n--;
    }
}

char get(int i, ll j) {
    // cout << i << " " << j << endl;
    if (i == 0) {
        return s[j];
    }
    // cout << "A " << len(i-1) << endl;
    if (j < len(i-1)) {
        return get(i-1, j);
    }
    // cout << "B" << endl;

    ll m = i-1 + i;
    ll k = j - len(i-1);

    // cout << len(i-1) << endl;
    // cout << m << " " << k << endl;

    // exit(0);
    return get(i-1, m-k-1);
}

int main (void) {
    ios_base::sync_with_stdio(false);

    ll S;
    int L;

    s = read<string>(1);
    n = s.size();
    // S = read<ll>(2);
    S = 100000000000000LL + read<int>(2);
    L = read<int>(2);

    ll bot = 0, top = 100000000LL;
    ll iter = -1;
    while(bot <= top) {
        ll mid = (bot+top)>>1;
        if (len(mid) < S+L) {
            bot = mid+1;
        } else {
            iter = mid;
            top = mid-1;
        }
    }

    cout << iter << endl;

    // cout << get(11, 59) << endl;
    // cout << get(11, 60) << endl;
    // exit(0);

    for (int i = 0; i < L; i++) {
        cout << get(iter, S-1+i);
    }
    cout << endl;

    return 0;
}

