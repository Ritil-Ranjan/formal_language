#include <bits/stdc++.h>
using namespace std;
#define pdb pair<digit, bool>

enum digit {zero, one, two, three, four, five, six, seven, eight, nine};

digit operator++(digit& d){
    d = static_cast<digit>(static_cast<int>(d) + 1);
    return d;
}

digit operator++(digit& d, int) {
    digit old = d;
    d = static_cast<digit>(static_cast<int>(d) + 1);
    return old;
}



int main(){
    digit x = one;
    ++x;
    cout << x;
    return 0;
}