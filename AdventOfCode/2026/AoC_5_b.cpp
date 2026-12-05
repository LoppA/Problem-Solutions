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

bool isNum(char c) {
    return c >= '0' && c <= '9';
}

class Operation {
public:
    virtual ~Operation() = default;

    virtual int apply(int i) const = 0;
    virtual void print() const = 0;

    static unique_ptr<Operation> parse(const string &s, int &i);
};

class Append : public Operation {
public:
    int a;
    Append(int a) : a(a) {}

    int apply(int i) const override {
        return i*10 + a;
    }
    
    void print () const override {
        cout << typeid(this).name() << " " << a << endl;
    }
};

class Mult : public Operation {
public:
    int a;
    Mult(int a) : a(a) {}

    int apply(int i) const override{
        return i*a;
    }

    void print () const override {
        cout << typeid(this).name() << " " << a << endl;
    }
};

class Div : public Operation {
public:
    int a;
    Div(int a) : a(a) {}

    int apply(int i) const override {
        return i/a;
    }

    void print () const override {
        cout << typeid(this).name() << " " << a << endl;
    }
};

class Replace : public Operation {
public:
    int a, b;
    Replace(int a, int b) : a(a) , b(b) {}

    int apply (int i) const override {
        if (i == 0 && a == 0) {
            return b;
        }

        vector<int> v;

        while (i) {
            int d = i%10;
            if (d == a) {
                v.pb(b);
            } else {
                v.pb(d);
            }
            i /= 10;
        }

        int r = 0;
        for (auto it = v.rbegin(); it != v.rend(); ++it) {
            r *= 10;
            r += (*it);
        }
        
        return r;
    }

    void print () const override {
        cout << typeid(this).name() << " " << a << " " << b << endl;
    }
};

class Octv : public Operation {
public:
    Octv() {}

    int apply (int i) const override {

        vector<int> v;

        while (i) {
            v.pb(i%8);
            i /= 8;
        }

        int r = 0;
        for (auto it = v.rbegin(); it != v.rend(); ++it) {
            r *= 10;
            r += (*it);
        }

        return r;
    }

    void print () const override {
        cout << typeid(this).name() << endl;
    }
};

class Bksp : public Operation {
public:
    Bksp() {}

    int apply (int i) const override {
        return i/10;
    }

    void print () const override {
        cout << typeid(this).name() << endl;
    }
};

unique_ptr<Operation> Operation::parse(const string &s, int &i) {
    int a = -1;
    int b = -1;

    while(i < (int)s.size() && s[i] != '[') {
        i++;
    }
    i++;

    if (i >= (int)s.size()) {
        return nullptr;
    }

    if (s[i] == 'o') {
        return make_unique<Octv>();
    }

    if (s[i] == 'b') {
        return make_unique<Bksp>();
    }

    auto f = [] (const string &s, int &i) -> int {
        int x = 0;
        while (isNum(s[i])) {
            x *= 10;
            x += s[i]-'0';
            i++;
        }
        return x;
    };

    if (s[i] == '*') {
        i++;
        a = f(s, i);
        return make_unique<Mult>(a);
    }

    if (s[i] == '/') {
        i++;
        a = f(s, i);
        return make_unique<Div>(a);
    }


    a = f(s, i);

    if (s[i] != '-') {
        return make_unique<Append>(a);
    }

    i+=2;
    b = f(s, i);
    return make_unique<Replace>(a, b);
}

vector<unique_ptr<Operation>> v;

void build(const string &s) {
    int i = 0;
    while(i < (int)s.size()) {
        unique_ptr<Operation> op = Operation::parse(s, i);

        if (op != nullptr) {
            v.push_back(move(op));
        }
    }
}

set<int> ans;
ll sum;

void go(int x, int i) {
    if (x >= 10000) {
        return;
    }
    if (ans.find(x) != ans.end()) {
        return;
    }

    ans.insert(x);

    for (const auto &op : v) {
        go(op->apply(x), i+1);
    }
}

int main (void) {
    ios_base::sync_with_stdio(false);

    string s;
    getline(cin, s);

    build(s);

    /*
    for (const auto &op : v) {
        op->print();
    }
    */

    go(0, 0);

    ll sum = 0;
    for (int x : ans) {
        sum += x;
    }
    cout << sum << endl;

    return 0;
}

