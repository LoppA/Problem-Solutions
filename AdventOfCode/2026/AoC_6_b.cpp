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

map<int, vector<int>> m;

bool isNum(char c) {
    return c >= '0' && c <= '9';
}

int parse(const string &s, int &i) {
    while (i < (int)s.size() && !isNum(s[i])) {
        i++;
    }

    if (i >= (int)s.size()) {
        return -1;
    }

    int x = 0;
    while (i < (int)s.size() && isNum(s[i])) {
        int d = s[i]-'0';
        x = x*10 + d;
        i++;
    }

    return x;
}

void add(int a, int b) {
    if (m.find(a) == m.end()) { 
        m[a] = vector<int>();
    }
    m[a].push_back(b);
}

int path(int a, int b, vector<int> &v) {
    v.clear();
    queue<int> q;
    map<int, int> vis;
    q.push(a);
    vis[a] = -1;

    while(q.size()) {
        int curr = q.front();
        q.pop();

        if (curr == b) {
            break;
        }

        for(int nxt : m[curr]) {
            if (vis.find(nxt) == vis.end()) {
                vis[nxt] = curr;
                q.emplace(nxt);
            }
        }
    }

    assert(vis.find(b) != vis.end());

    int dist = 0;
    int curr = b;
    while(curr != a) {
        dist++;
        v.push_back(curr);
        curr = vis[curr];
    }
    v.push_back(curr);
    reverse(v.begin(), v.end());

    return dist;
}

int main (void) {
    ios_base::sync_with_stdio(false);

    string s;
    while(cin >> s) {
        int i = 0;
        int a = parse(s, i);
        while(i < (int)s.size()) {
            int b = parse(s, i);
            if (b != -1) {
                add(a, b);
                add(b, a);
            }
        }
    }

    vector<int> edg;
    for (auto it : m) {
        if (it.se.size() == 2) {
            edg.push_back(it.fi);
        }
    }

    vector<int> tmp;
    if (path(edg[0], edg[1], tmp) > path(edg[0], edg[2], tmp)) {
        swap(edg[1], edg[2]);
    }

    int a = edg[0], b = edg[1];
    set<int> vis;

    map<int, pair<int, int>> coord;

    int i = 0;
    while(a != -1) {
        path(a, b, tmp);
        int j = 0;
        for (auto u : tmp) {
            vis.insert(u);
            coord[u] = make_pair(i, j++);
            // cout << u << " " << coord[u].fi << "," << coord[u].se << endl;
        }

        auto f = [&](int curr) {
            for (int nxt : m[curr]) {
                if (vis.find(nxt) == vis.end()) {
                    return nxt;
                }
            }
            return -1;
        };

        a = f(a);
        b = f(b);
        i++;
    }

    cout << 1 << " " << coord[1].fi << "," << coord[1].se << endl;
    cout << 2 << " " << coord[2].fi << "," << coord[2].se << endl;
    cout << 3 << " " << coord[3].fi << "," << coord[3].se << endl;

    cout << 2026 << " " << coord[2026].fi << "," << coord[2026].se << endl;

    // This is not a closed solution, with this data you can solve by hand

    return 0;
}

