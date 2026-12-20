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

string getName(const string &s, int &i) {
    string name = "";
    while(i < (int)s.size() && s[i] != ' ') {
        name += s[i++];
    }
    return name;
}

bool isNumeric(char c) {
    if (c == '+' || c == '-') {
        return true;
    }
    return '0' <= c && c <= '9';
}

int getNumber(const string &s, int &i) {
    int x = 0;
    int sig = 1;

    while(i < (int)s.size() && !isNumeric(s[i])) {
        i++;
    }

    while(i < (int)s.size() && isNumeric(s[i])) {
        char c = s[i];
        if (c == '+') {
            sig = 1;
        } else if (c == '-') {
            sig = -1;
        } else {
            x = x*10;
            x += c-'0';
        }
        i++;
    }

    return sig * x;
}

class Point {
public:
    int x, y;

    Point () {}
    
    Point (int x, int y) : x(x), y(y) {}

    void revert() {
        x *= -1;
        y *= -1;
    }

    Point operator + (const Point &b) const {
        return Point(x+b.x, y+b.y);
    }

    Point operator - (const Point &b) const {
        return Point(x-b.x, y-b.y);
    }

    Point operator / (int val) const {
        return Point(x/val, y/val);
    }

    Point operator * (int val) const {
        return Point(x*val, x*val);
    }
};

class Location { 
public:
    virtual ~Location() = default;

    static unique_ptr<Location> parse(const string &s);
};

class Exact : public Location {
public:
    string name;
    Point p;
    Exact (const string &s) {
        int i = 0;

        name = getName(s, i);

        p.x = getNumber(s, i);
        p.y = getNumber(s, i);

        cout << name << " " << p.x << " " << p.y << endl;
    }
};

class Relative : public Location {
public:
    string a, b;
    Point d;

    Relative (const string &s) {
        int i = 0;

        b = getName(s, i);

        d.x = getNumber(s, i);
        d.y = getNumber(s, i);

        i = s.find("from ") + 5;
        a = getName(s, i);

        cout << a << " " << d.x << " " << d.y << " " << b << endl;
    }

    Point move (const string &start, const Point &startP) {
        if (start == b) {
            swap(a, b);
            d.revert();
        }

        return startP + d;
    }
};

class Between : public Location {
public:
    string a, b, mid;

    Between (const string &s) {
        int i = 0;
        mid = getName(s, i);

        i = s.find("between ") + 8;
        a = getName(s, i);

        i = s.find("and ") + 4;
        b = getName(s, i);

        cout << mid << " " << a << " " << b << endl;
    }

    Point findMid (const Point &A, const Point &B) {
        Point d = B-A;
        d = d/2;

        return A + d;
    }

    Point find (const Point &A, const Point &M) {
        Point d = M-A;
        d = d*2;

        return A + d;
    }
};

unique_ptr<Location> Location::parse(const string &s) {

    if (s.find(" is at ") != string::npos) {
        return make_unique<Exact>(s);
    }

    if (s.find(" is between ") != string::npos) {
        return make_unique<Between>(s);
    }

    return make_unique<Relative>(s);
}

set<unique_ptr<Location>> locs;
map<string, Point> m;

int main (void) {
    ios_base::sync_with_stdio(false);

    string s;
    while(getline(cin, s)) {
        unique_ptr<Location> loc = Location::parse(s);
        if (auto *exact = dynamic_cast<Exact*>(loc.get())) {
            m[exact->name] = exact->p;
        } else {
            locs.insert(move(loc));
        }
    }

    while(m.find("SHOVEL") == m.end()) {
        for (const auto &loc : locs) {
            if (auto *relative = dynamic_cast<Relative*>(loc.get())) {
                bool hasA = m.find(relative->a) != m.end();
                bool hasB = m.find(relative->b) != m.end();

                if (hasA && !hasB) {
                    m[relative->b] = relative->move(relative->a, m[relative->a]);
                } else if (!hasA && hasB) {
                    m[relative->a] = relative->move(relative->b, m[relative->b]);
                }
            }
            if (auto *between = dynamic_cast<Between*>(loc.get())) {
                int hasA = m.find(between->a) != m.end();
                int hasB = m.find(between->b) != m.end();
                int hasMid = m.find(between->mid) != m.end();

                if (hasA + hasB + hasMid == 2) {
                    if (!hasMid) {
                        m[between->mid] = between->findMid(m[between->a], m[between->b]);
                    } else if (!hasB) {
                        m[between->b] = between->find(m[between->a], m[between->mid]);
                    } else {
                        m[between->a] = between->find(m[between->b], m[between->mid]);
                    }

                }
            }

        }
    }

    Point ans = m["SHOVEL"];
    cout << ans.x << "," << ans.y << endl;

    return 0;
}

