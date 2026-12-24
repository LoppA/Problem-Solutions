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

char get(int i, int j) {
    if (!inside(i, j)) {
        return '#';
    }
    return g[i][j];
}

char check(int i, int j) {
    if (g[i][j] != '.') {
        return g[i][j];
    }

    char top = get(i-1, j);
    char bot = get(i+1, j);
    char left = get(i, j-1);
    char right = get(i, j+1);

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

int main (void) {
    ios_base::sync_with_stdio(false);

    for (n = 0; cin >> g[n]; n++) {}
    cout << n << endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int c = check(i, j);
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
                check(ii, jj) != '.') {
                g[ii][jj] = check(ii, jj);
                q.emplace(ii, jj);
            }
        }
    }

    ll ans = 0;
    for (int i = 0; i < n; i++) {
        cout << g[i] << endl;
        for (int j = 0; j < n; j++) {
            ans += secs[g[i][j]] * (1 + i + j*1000);
        }
    }

    cout << ans << endl;

    return 0;
}

