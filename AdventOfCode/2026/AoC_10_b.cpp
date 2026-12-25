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
    {1,0},
    {0,1},
    {-1,0},
    {0,-1}
};

// const int mod = 1e9 + 7;
const int mod = 50000389;
const int N = 55, M = 105;
string g[N];
int n, m;
// map<ll, int> dist;
int dist[mod+10];

int getValue(const ii &p) {
    return p.first * m + p.second + 1;
}

ll getHash(const vector<ii> &v) {
    ll h = 0;
    ll b = n*m+1;
    for (const ii &it : v) {
        h *= b;
        h += getValue(it);
        h %= mod;
    }
    return h;
}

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
    return true;
}

bool isDone(const vector<ii> &v) {
    for (const ii &it : v) {
        if (g[it.fi][it.se] != 'S') {
            return false;
        }
    }
    return true;
}

int go() {
    // dist.clear();
    memset(dist, -1, sizeof dist);
    m = g[0].size();
    queue<pair<vector<ii>, int>> q;

    vector<ii> v;
    for (int i = 0; i < n; i++) {
        cout << g[i] << endl;
        for (int j = 0; j < m; j++) {
            if(g[i][j] == '@') {
                v.emplace_back(i, j);
            }
        }
    }

    q.emplace(v, 0);
    dist[getHash(v)] = 0;

    while(q.size()) {
        const vector<ii> v = q.front().first;
        int last = q.front().second;
        ll h = getHash(v);
        q.pop();

        if (isDone(v)) {
            cout << dist[h] << endl;
            return dist[h];
        }

        for (int k = 0; k < 4; k++) {
            if (last == (k+2)%4) {
                continue;
            }
            vector<ii> vv;
            bool f = false;

            for (const auto &it : v) {
                int i = it.fi;
                int j = it.se;

                int ii = i + dir[k][0];
                int jj = j + dir[k][1];

                if (!check(ii, jj)) {
                    vv.emplace_back(i, j);
                } else {
                    f = true;
                    vv.emplace_back(ii, jj);
                }
            }

            if (f) {
                ll hh = getHash(vv);
                // if (dist.find(hh) == dist.end()) {
                if (dist[hh] == -1) {
                    dist[hh] = dist[h] + 1;
                    q.emplace(vv, k);
                }
            }
        }
    }

    assert(0);
    return -1;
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
