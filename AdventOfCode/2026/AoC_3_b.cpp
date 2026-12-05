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

const int N = 150;
const char TREE = '#';
string g[N];
int n, m;

bool check(int i, int j) {
    if (i < 0 || j < 0) return false;
    if (i >= n || j >= m)   return false;
    return g[i][j] == TREE;
}
   
int main (void) {
    ios_base::sync_with_stdio(false);

    n = 0;
    while(cin >> g[n++]) {}
    n--;
    m = g[0].size();

    auto f = [&] (int i, int j, int a, int b) -> bool {
        int x = a + b - i - j;
        if (x%2)    return false;

        x /= 2;
        int y = x + i - a;

        return check(i-y, j+x) && check(i+x, j+y);
    };

    vector<ii> v;

    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] == TREE) {
                for (const auto &p : v) {
                    ans += f(i, j, p.first, p.second);
                    /*
                    if (f(i, j, p.first, p.second)) {
                        cout << i << "," << j << " - " << p.first << "," << p.second << endl;
                    }
                    */
                }
                v.emplace_back(i, j);
            }
        }
    }

    assert(ans%2 == 0);
    cout << (ans>>1) << endl;

    return 0;
}

