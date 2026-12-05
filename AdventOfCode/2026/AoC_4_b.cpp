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

const char FLEX = '?';

bool check(char a, char b) {
    if (b == FLEX)  return true;
    assert(a != FLEX);
    return a == b;
}

bool check(string p, const string &s, int n) {
    for (int i = 0; i < (int)p.size(); i++) {
        for (int j = i+p.size(); p[i] == FLEX && j < (int)s.size(); j += p.size()) {
            if (s[j] != FLEX) p[i] = s[j];
        }
    }

    int i = 0;
    while(i < n) {
        for (int j = 0; j < (int)p.size(); j++, i++) {
            if (!check(p[j], s[i])) {
                return false;
            }
        }
    }

    return true;
}

int solve(string s) {
    int n = s.size();
    for (int i = 0; i < n; i++) {
        s += FLEX;
    }

    string p;
    for (int i = 0; i < n; i++) {
        p += s[i];
        if (check(p, s, n)) {
            // cout << i+1 << endl;
            return i+1;
        }
    }

    assert(0);
    return -1;
}

int main (void) {
    ios_base::sync_with_stdio(false);

    string s;
    int ans = 0;
    string tmp;
    while(cin >> tmp) {
        s += tmp;
    }
    cout << solve(s) << endl;

    return 0;
}

