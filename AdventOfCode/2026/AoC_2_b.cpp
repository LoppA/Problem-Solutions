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
   
const string p = "roygbv";

ll solve(const string &s) {
    const map<char, int> id = [] {
        map<char, int> tmp;
        for (int i = 0; i < (int)p.size(); ++i)
            tmp.emplace(p[i], i);
        return tmp;
    }();

    int i = 0;
    int ans = 0;
    for (char c : s) {
        int j = id.at(c);
        if (j <= i) {
            i -= p.size();
        }
        ans += j - i;
        i = j;
    }

    return ans;
}

int main (void) {
    ios_base::sync_with_stdio(false);

    string s;   cin >> s;

    map<char, int> freq;
    for (char c : s) {
        freq[c]++;
    }

    s = "";
    auto build = [&](char c) {
        while(freq[c]--) {
            s += c;
        }
    };
    build(p[0]);
    for (int i = (int)p.size(); --i > 0;)  {
        build(p[i]);
    }

    cout << solve(s) << endl;

    return 0;
}

