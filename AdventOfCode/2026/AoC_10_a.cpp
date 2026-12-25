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

const int dir[4][2] = {
    {0,1},
    {0,-1},
    {1,0},
    {-1,0}
};

const int N = 55, M = 105;
string g[N];
int n, m;
int dist[N][M];

bool inside(int i, int j) {
    return i >= 0 && j >= 0 && i < n && j < m;
}

bool check(int i, int j) {
    if (!inside(i, j)) {
        return false;
    }
    if (g[i][j] == '#') {
        return false;
    }
    return dist[i][j] == -1;
}

int go() {
    memset(dist, -1, sizeof dist);
    m = g[0].size();
    queue<ii> q;

    for (int i = 0; i < n; i++) {
        cout << g[i] << endl;
        for (int j = 0; j < m; j++) {
            if(g[i][j] == '@') {
                q.emplace(i, j);
                dist[i][j] = 0;
            }
        }
    }

    int ans = 0;
    while(q.size()) {
        int i = q.front().first;
        int j = q.front().second;
        q.pop();

        if (g[i][j] == 'S') {
            ans += dist[i][j];
            continue;
        }

        for (int k = 0; k < 4; k++) {
            int ii = i + dir[k][0];
            int jj = j + dir[k][1];

            if (check(ii, jj)) {
                dist[ii][jj] = dist[i][j]+1;
                q.emplace(ii, jj);
            }
        }
    }

    cout << ans << endl;

    return ans;
}

int main (void) {
	ios_base::sync_with_stdio(false);

    n = 0;
    ll ans = 1;
    while(getline(cin, g[n])) {
        if (g[n].size() == 0) {
            ans *= go();
            n = 0;
        } else {
            n++;
        }
    }
    ans *= go();

    cout << ans << endl;

	return 0;
}
