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

int main (void) {
	ios_base::sync_with_stdio(false);

    string s;
    ll acc = 2026;
    while(getline(cin, s)) {
        int i;
        ll x;
        int op = -1;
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

        bool f = true;
        if (s.find("if") != string::npos) {
            if (s.find(">") != string::npos) {
                int i = s.find(">");
                ll y = getInt(s, ++i);
                f = acc > y;
            } else {
                int i = s.find("<");
                ll y = getInt(s, ++i);
                f = acc < y;
            }
        }

        if (!f) {
            continue;
        }

        if (op == 0) {
            acc = x + acc;
        } else {
            acc = x - acc;
        }

        cout << acc << endl;
    }

    cout << acc << endl;

	return 0;
}
