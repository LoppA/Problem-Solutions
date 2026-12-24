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

template<class T>
T read (int n) {
    string trash;
    while (n--) {
        cin >> trash;
    }

    T val;
    cin >> val;
    return val;
}

void go(string &s, int i) {
    int n = i;

    while(n >= 0) {
        s += s[i+n];
        n--;
    }
}

int main (void) {
    ios_base::sync_with_stdio(false);

    string s;
    int beg, len;

    s = read<string>(1);
    beg = read<int>(2);
    len = read<int>(2);

    int i = 0;
    while((int)s.size() < beg + len) {
        go(s, i++);
        // cout << s << endl;
    }

    cout << s.substr(beg-1, len) << endl;

    return 0;
}

