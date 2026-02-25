#include "bits/stdc++.h"
using namespace std;
#define ui unsigned int

class c1{
    public:
    void f1(){
        ui x = 3;
        assert(x > 4);
    }
};

int main(){
    // Set the streams for Unicode (UTF-8) support
    // locale::global(locale(""));
    // cout.imbue(locale());
    
    // Demonstrate outputting all the symbols using their Unicode escapes
    cout << "--- Logical and Set Symbols ---\n";
    cout << "AND: \u2227 ^\n";
    cout << "OR: \u2228 v\n";
    cout << "NOT: \u00AC\n";
    cout << "IMPLIES: \u21D2\n";
    cout << "IFF: \u21D4\n";
    cout << "FOR ALL: \u2200\n";
    cout << "THERE EXISTS: \u2203\n";
    cout << "BELONGS TO: \u2208\n";
    cout << "NOT BELONGS TO: \u2209\n";
    cout << "UNION: \u222a\n";
    cout << "SUBSET: \u2286\n";
    cout << "NOT EQUAL: \u2260\n";
    c1 o1;
    o1.f1();
    // You can also use the symbols directly as variable/function names 
    // if your C++ source file is saved as UTF-8 (which VS Code does by default)
    // double \alpha = 1.0; // using the VS Code extension here
    // cout << colour_print("f(x, g(y, h(z)))") << endl;

    return 0;
}