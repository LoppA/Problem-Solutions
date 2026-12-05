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
   
int main (void) {
    ios_base::sync_with_stdio(false);

    int n = 0;
    while(cin >> g[n++]) {}
    n--;
    int m = g[0].size();

    auto f = [&] (int i, int j, int k) -> bool {
        int ii = i+k;
        int jj = j+k;

        if (i+k >= n)   return false;
        if (j+k >= m)   return false;

        return (g[i][j] == TREE &&
                g[ii][jj] == TREE &&
                g[i][jj] == TREE &&
                g[ii][j] == TREE);
    };

    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] != TREE)    continue;
            for (int k = 1; j+k < m && i+k < n; k++) {
                ans += f(i, j, k);
            }
        }
    }

    cout << ans << endl;

    return 0;
}

