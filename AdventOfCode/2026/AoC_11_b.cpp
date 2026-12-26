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

bool isDig(char c) {
    if (c == '-')   return true;
    return '0' <= c && c <= '9';
}

ll getInt(const string &s, int &i) {
    ll x = 0;
    ll sig = 1;

    while(!isDig(s[i])) {
        i++;
    }

    while(isDig(s[i])) {
        char c = s[i++];

        if (c == '-') {
            sig = -1;
        } else {
            x = x*10 + c-'0';
        }
    }

    return x*sig;
}

class Line {
public:
    int op;
    ll x;
    int cond;
    ll y;
    string str;

    Line(const string &s) {
        str = s;
        int i;
        op = -1;
        if (s.substr(6, 3) == "acc") {
            op = 0;
            i = 12;
            x = getInt(s, i);
            i++;
        } else {
            op = 1;
            i = 6;
            x = getInt(s, i);
            i++;
        }

        cond = -1;
        if (s.find("if") != string::npos) {
            if (s.find("<") != string::npos) {
                cond = 0;
                int i = s.find("<");
                y = getInt(s, ++i);
            } else {
                cond = 1;
                int i = s.find(">");
                y = getInt(s, ++i);
            }
        }
    }

    ll reverse(ll A) const {
        if (op == 0) {
            return A-x;
        } else {
            return x-A;
        }
    }

    bool compare(ll A) const {
        if (cond == -1) return false;
        else if (cond == 0)  return A < y;
        else return A > y;
    }
};

vector<Line> v;
set<ll> s;

const int N = 200;
set<ll> vis[200];

void go(int i, ll A) {
    if (i < 0) {
        s.insert(A);
        return;
    }

    if (vis[i].find(A) != vis[i].end()) {
        return;
    }
    vis[i].insert(A);

    const Line &l = v[i];

    if (l.cond == -1) {
        go(i-1, l.reverse(A));
        return;
    }

    ll B = l.reverse(A);

    if (l.compare(B)) {
        go(i-1, B);
    }
    if (!l.compare(A)) {
        go(i-1, A);
    }
}

int main (void) {
	ios_base::sync_with_stdio(false);

    string str;
    while(getline(cin, str)) {
        v.emplace_back(str);
    }

    go(v.size()-1, 2026);

    cout << s.size() << endl;

	return 0;
}
