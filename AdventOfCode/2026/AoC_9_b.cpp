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

int dir[4][2] = {
    {0,1},
    {0,-1},
    {1,0},
    {-1,0},
};

map<char, int> secs = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13},
};

const int N = 150;
int n;
string g[N];
string s[N];

queue<ii> q;

bool hasBot(char c) {
    return c == '|' || c == 'F' || c == '7';
}

bool hasTop(char c) {
    return c == '|' || c == 'J' || c == 'L';
}

bool hasLeft(char c) {
    return c == '-' || c == 'J' || c == '7';
}

bool hasRight(char c) {
    return c == '-' || c == 'F' || c == 'L';
}

bool inside(int i, int j) {
    if (i < 0 || i >= n) {
        return false;
    }
    if (j < 0 || j >= (int)g[0].size()) {
        return false;
    }
    return true;
}

char get(const string mat[], int i, int j) {
    if (!inside(i, j)) {
        return '#';
    }
    return mat[i][j];
}

char check(const string mat[], int i, int j) {
    if (mat[i][j] != '.') {
        return mat[i][j];
    }

    char top = get(mat, i-1, j);
    char bot = get(mat, i+1, j);
    char left = get(mat, i, j-1);
    char right = get(mat, i, j+1);

    int t = hasBot(top);
    int b = hasTop(bot);
    int l = hasRight(left);
    int r = hasLeft(right);

    if(t+b+l+r == 2) {
        if (t) {
            if (b) {
                return '|';
            } else if (l) {
                return 'J';
            } else {
                return 'L';
            }
        } else if (b) {
            if (l) {
                return '7';
            } else {
                return 'F';
            }
        } else {
            return '-';
        }
    }

    t = !(hasBot(top) || top == '.');
    b = !(hasTop(bot) || bot == '.');
    l = !(hasRight(left) || left == '.');
    r = !(hasLeft(right) || right == '.');

    if(t+b+l+r == 2) {
        if (t) {
            if (b) {
                return '-';
            } else if (l) {
                return 'F';
            } else {
                return '7';
            }
        } else if (b) {
            if (l) {
                return 'L';
            } else {
                return 'J';
            }
        } else {
            return '|';
        }
    }

    return '.';
}

bool vis[N][N];

bool go(int i, int j, int m, int depth) {
    if (i == 0 && j == 0 && !m && !depth) {
        return true;
    }
    if (vis[i][j]) {
        return false;
    }
    if (depth < 0) {
        return false;
    }

    char c = s[i][j];
    if (c == '#') {
        return false;
    }

    if (c != '.') {
        vis[i][j] = true;
        bool ret = false;
        if (hasRight(c)) {
            ret = go(i, j+1, m, depth-1);
            if (ret) {
                vis[i][j] = false;
                return true;
            }
        }
        if (hasBot(c)) {
            ret = go(i+1, j, m, depth-1);
            if (ret) {
                vis[i][j] = false;
                return true;
            }
        }
        if (hasLeft(c)) {
            ret = go(i, j-1, m, depth-1);
            if (ret) {
                vis[i][j] = false;
                return true;
            }
        }
        if (hasTop(c)) {
            ret = go(i-1, j, m, depth-1);
            if (ret) {
                vis[i][j] = false;
                return true;
            }
        }
        vis[i][j] = false;
        return false;
    } else {
        char top = get(s, i-1, j);
        char bot = get(s, i+1, j);
        char left = get(s, i, j-1);
        char right = get(s, i, j+1);

        bool _t = hasBot(top); 
        bool _b = hasTop(bot);
        bool _l = hasRight(left);
        bool _r = hasLeft(right);

        bool t = hasBot(top) || top == '.';
        bool b = hasTop(bot) || bot == '.';
        bool l = hasRight(left) || left == '.';
        bool r = hasLeft(right) || right == '.';

        if (t && b && !_l && !_r) {
            s[i][j] =  '|';
            bool ret = go(i, j, m-1, depth);
            if (ret) {
                return true;
            }
        }
        if (t && l && !_b && !_r) {
            s[i][j] =  'J';
            bool ret = go(i, j, m-1, depth);
            if (ret) {
                return true;
            }
        }
        if (t && r && !_b && !_l) {
            s[i][j] =  'L';
            bool ret = go(i, j, m-1, depth);
            if (ret) {
                return true;
            }
        }
        if (b && l && !_t && !_r) {
            s[i][j] =  '7';
            bool ret = go(i, j, m-1, depth);
            if (ret) {
                return true;
            }
        }
        if (b && r && !_t && !_l) {
            s[i][j] =  'F';
            bool ret = go(i, j, m-1, depth);
            if (ret) {
                return true;
            }
        }
        if (l && r && !_t && !_b) {
            s[i][j] =  '-';
            bool ret = go(i, j, m-1, depth);
            if (ret) {
                return true;
            }
        }
    }

    s[i][j] = g[i][j];
    return false;
}

void go() {
    int m = 0;
    int depth = 0;

    for (int i = 0; i < n; i++) {
        s[i] = g[i];
        for (int j = 0; j < n; j++) {
            m += g[i][j] == '.';
            depth += g[i][j] != '#';
        }
    }

    cout << m << " " << depth << endl;
    go(0,0,m, depth);
}

int main (void) {
    ios_base::sync_with_stdio(false);

    for (n = 0; cin >> g[n]; n++) {}
    cout << n << endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int c = check(g, i, j);
            if (g[i][j] == '.' && c != '.') {
                g[i][j] = c;
                q.emplace(i, j);
            }
        }
    }

    while(q.size()) {
        int i = q.front().first;
        int j = q.front().second;
        q.pop();


        for (int d = 0; d < 4; d++) {
            int ii = i + dir[d][0];
            int jj = j + dir[d][1];

            if (inside(ii, jj) &&
                g[ii][jj] == '.' &&
                check(g, ii, jj) != '.') {
                g[ii][jj] = check(g, ii, jj);
                q.emplace(ii, jj);
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << g[i] << endl;
    }

    go();

    cout << endl;
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        cout << s[i] << endl;
        for (int j = 0; j < n; j++) {
            ans += secs[s[i][j]] * (1 + i + j*1000);
        }
    }

    cout << ans << endl;

    return 0;
}

