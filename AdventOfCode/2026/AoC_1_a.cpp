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

int main (void) {
    ios_base::sync_with_stdio(false);

    int x;
    map<int, int> freq;

    while(cin >> x) {
        freq[x]++;
    }

    vector<ii> v;
    for (const auto &it : freq) {
        v.emplace_back(it.second, it.first);
    }
    sort(v.rbegin(), v.rend());

    ll ans = v[0].second * v[1].second;
    ans *= v[2].second;

    cout << ans << endl;

    return 0;
}

