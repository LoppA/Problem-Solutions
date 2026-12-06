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

map<int, set<int>> m;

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
        m[a] = set<int>();
    }
    m[a].insert(b);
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

    queue<int> q;
    set<int> vis;

    for (auto it : m) {
        if (it.se.size() == 2) {
            q.push(it.fi);
            vis.insert(it.fi);
        }
    }

    int curr = 0;
    while(q.size()) {
        curr = q.front();
        q.pop();

        for (int nxt : m[curr]) {
            m[nxt].erase(curr);
            if ((int)m[nxt].size() <= 2 && vis.find(nxt) == vis.end()) {
                vis.insert(nxt);
                q.push(nxt);
            }
        }
    }

    cout << curr << endl;

    return 0;
}

