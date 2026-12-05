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

    const string p = "roygbv";
    const map<char, int> id = [p] {
        map<char, int> tmp;
        for (int i = 0; i < (int)p.size(); ++i)
            tmp.emplace(p[i], i);
        return tmp;
    }();

    string s;   cin >> s;

    int i = 0;
    int ans = 0;
    for (char c : s) {
        int j = id.at(c);
        if (j <= i) {
            i -= p.size();
        }
        ans += j - i;
        i = j;
    }

    cout << ans << endl;

    return 0;
}

