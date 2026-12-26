#include <bits/stdc++.h>

using namespace std;

#define pb push_back
#define eb emplace_back
#define mk make_pair
#define fi first
#define se second

typedef long long ll;
typedef __int128 LL;
typedef pair<ll, ll> ii;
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

    ll resolve(ll acc) const {
        if (op == 0) {
            return x+acc;
        } else {
            return x-acc;
        }
    }


    ll reverse(ll A) const {
        if (op == 0) {
            return A-x;
        } else {
            return x-A;
        }
    }

    ii reverse(const ii& p) const {
        ii q = make_pair(
            this->reverse(p.first),
            this->reverse(p.second));
        if (q.first > q.second) {
            swap(q.first, q.second);
        }
        return q;
    }

    vector<ii> reverse(const vector<ii> &r) const {
        vector<ii> rr;
        for (const auto &it : r) {
            rr.push_back(this->reverse(it));
        }
        sort(rr.begin(), rr.end());
        return rr;
    }
};

vector<Line> v;

vector<ii> r;

void go(int i) {
    if (i < 0) {
        return;
    }

    const Line &l = v[i];

    cout << i << " " << r.size() << endl;

    if (l.cond == -1) {
        r = l.reverse(r);
        go(i-1);
        return;
    }

    vector<ii> rr;
    if (l.cond == 0) {
        for (const ii &p : r) {
            if (p.first >= l.y) {
                rr.push_back(p);
            } else if (p.second >= l.y) {
                rr.emplace_back(l.y, p.second);
            }
        }
    } else {
        for (const ii &p : r) {
            if (p.second <= l.y) {
                rr.push_back(p);
            } else if (p.first <= l.y) {
                rr.emplace_back(p.first, l.y);
            }
        }
    }

    for (const ii &p : r) {
        ii pp = l.reverse(p);

        if (l.cond == 0) {
            if (pp.second < l.y) {
                rr.push_back(pp);
            } else if (pp.first < l.y) {
                rr.emplace_back(pp.first, l.y-1);
            }
        } else {
            if (pp.first > l.y) {
                rr.push_back(pp);
            } else if (pp.second > l.y) {
                rr.emplace_back(l.y+1, pp.second);
            }
        }
    }

    sort(rr.begin(), rr.end());

    r.clear();
    r.push_back(rr[0]);
    int n = rr.size();
    for (int i = 1; i < n; i++) {
        if (rr[i].first - 1 <= r.back().second) {
            r.back().second = rr[i].second;
        } else {
            r.push_back(rr[i]);
        }
    }

    go(i-1);
}

int main (void) {
	ios_base::sync_with_stdio(false);

    string str;
    while(getline(cin, str)) {
        v.emplace_back(str);
    }

    r.emplace_back(2026, 2026);
    go(v.size()-1);

    ll ans = 0;
    for (auto it : r) {
        // cout << it.fi << " " << it.se << endl;
        ans += it.se - it.fi + 1;
    }
    cout << ans << endl;

	return 0;
}
