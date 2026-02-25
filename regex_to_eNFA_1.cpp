#include <bits/stdc++.h>
using namespace std;
#define nfa vector <pair <int, pair <char, int> > >
#define si set <int>
#define vi vector <int>
#define mii map <int, int>
int max_state;

template <typename T>
T belongs_to(T x, T s){
    return s.find(x) != s.end();
}

void manipulate_regex(string &);
void display_NFA(nfa &);
nfa make_enfa(nfa &, int, int, char, string &);
nfa enfa_e();
nfa enfa_p();
nfa enfa_a(char b);
nfa union_enfa(nfa &, int, int, nfa &, int, int);
nfa concatenation_enfa(nfa &, int, int, nfa &, int, int);
nfa kleen_closeure_enfa(nfa &, int, int);
vi find_symbol(char, string &);
void bracket_map(string &, mii &, mii &);
void insert_symbol(string &, int, char);
void insert_brackets(string &, mii &, mii &, vi &, vi &, vi &);
void remove_brackets(string &, mii &, mii &);
void remove_symbol(string &, int);

int main(){
    // Enter the regex. enter "(" for left bracket, ")" for right bracket,
    // e for epsilon, p for phi, + for union, x for concatenation and
    // * for kleen closure. Spaces will be ignored and all other symbols will
    // be treated as elements of alphabet. Precedence order of operators is
    // * > x > +.
    string regex;
    manipulate_regex(regex);
    cout << regex << endl;
    nfa eNFA;
    max_state = 1;
    // eNFA = make_enfa(eNFA, 1, 1, 'x', regex);
    return 0;
}

void manipulate_regex(string &regex){
    cin >> regex;
    reverse(regex.begin(), regex.end());
    for(char &m:regex){
        if(m == '(') m = ')';
        if(m == ')') m = '(';
    }
    regex.erase(' ');
    cout << regex << endl;
    vi left_bracket, right_bracket, add, multiply, closure;
    add = find_symbol('+', regex);
    multiply = find_symbol('x', regex);
    closure = find_symbol('*', regex);
    mii left_to_right, right_to_left;
    bracket_map(regex, left_to_right, right_to_left);
    insert_brackets(regex, left_to_right, right_to_left, add, multiply, closure);
    bracket_map(regex, left_to_right, right_to_left);
    remove_brackets(regex, left_to_right, right_to_left);
}

void display_nfa(nfa &NFA){
    for(auto &m:NFA){
        cout << m.first << " goes to " << m.second.second;
        cout << " via " << m.second.first << endl;
    }
}

nfa make_enfa(nfa &eNFA, int start_state, int accepting_state,
char last_symbol, string &remaining){
    nfa eNFA1;
    char temp;
    switch(remaining.back()){
        case '(':
        max_state++;
        remaining.pop_back();
        eNFA1 = make_enfa(eNFA1, max_state, max_state, '(', remaining);
        
        default:
        temp = remaining.back();
        eNFA1 = enfa_a(temp);
        remaining.pop_back();
        switch(last_symbol){
            case '(':
            eNFA1 = make_enfa(eNFA1, max_state - 1, max_state, temp, remaining);
            return eNFA1;
            
            case '+':
            eNFA = union_enfa(eNFA, start_state, accepting_state,
            eNFA1, max_state - 1, max_state);
            eNFA = make_enfa(eNFA, max_state - 1, max_state, temp, remaining);
            return eNFA;

            case '*':
            eNFA = concatenation_enfa(eNFA, start_state, accepting_state,
            eNFA1, max_state - 1, max_state);
            eNFA = make_enfa(eNFA, start_state, max_state, temp, remaining);
            return eNFA;
        }

        case 'e':
        temp = remaining.back();
        max_state++;
        remaining.pop_back();
        switch(last_symbol){
            case '(':
            eNFA1 = make_enfa(eNFA1, max_state, max_state, temp, remaining);
            return eNFA1;
            
            case '+':
            eNFA = union_enfa(eNFA, start_state, accepting_state,
            eNFA1, max_state, max_state);
            eNFA = make_enfa(eNFA, max_state - 1, max_state, temp, remaining);
            return eNFA;

            case '*':
            eNFA = concatenation_enfa(eNFA, start_state, accepting_state,
            eNFA1, max_state, max_state);
            eNFA = make_enfa(eNFA, start_state, max_state, temp, remaining);
            return eNFA;
        }

        case 'p':
        temp = remaining.back();
        max_state += 2;
        remaining.pop_back();
        switch(last_symbol){
            case '(':
            eNFA1 = make_enfa(eNFA1, max_state - 1, max_state, temp, remaining);
            return eNFA1;
            
            case '+':
            eNFA = union_enfa(eNFA, start_state, accepting_state,
            eNFA1, max_state - 1, max_state);
            eNFA = make_enfa(eNFA, max_state - 1, max_state, temp, remaining);
            return eNFA;

            case '*':
            eNFA = concatenation_enfa(eNFA, start_state, accepting_state,
            eNFA1, max_state - 1, max_state);
            eNFA = make_enfa(eNFA, start_state, max_state, temp, remaining);
            return eNFA;
        }

        case '+':
        remaining.pop_back();
        eNFA = make_enfa(eNFA, start_state, accepting_state, '+', remaining);
        return eNFA;

        case 'x':
        remaining.pop_back();
        eNFA = make_enfa(eNFA, start_state, accepting_state, '*', remaining);
        return eNFA;

        case ')':
        return eNFA;
    }
    // if(remaining.back() == '*'){
    //     eNFA = kleen_closeure_enfa(eNFA, start_state, accepting_state);
    //     remaining.pop_back();
    //     last_symbol = 'n';
    // }
    // nfa eNFA1; // last symbol will be n for no symbol
    // if(remaining.back() == '(') {
    //     max_state++;
    //     remaining.pop_back();
    //     eNFA1 = make_enfa(eNFA1, max_state, max_state, 'n', remaining);
    // }
    // if(remaining.back() == ')') {
    //     remaining.pop_back();
    //     return eNFA;
    // }
    // if(last_symbol == '+'){

    // }
    // if(last_symbol == 'n'){
    //     last_symbol = remaining.back();
    //     remaining.pop_back();
    //     return make_enfa(eNFA, start_state, accepting_state, last_symbol, remaining);
    // }
}

nfa enfa_e(){// starting state is max_state and accepting state is {max_state}
    nfa eNFA;
    max_state++;
    eNFA.push_back(make_pair(max_state, make_pair('e', max_state)));
    return eNFA;
}

nfa enfa_p(){// starting state is max_state and accepting state is {max_state + 1}
    nfa eNFA;
    max_state++;
    eNFA.push_back(make_pair(max_state, make_pair('e', max_state)));
    max_state++;
    eNFA.push_back(make_pair(max_state, make_pair('e', max_state)));
    return eNFA;
}

nfa enfa_a(char b){
    nfa eNFA;
    max_state += 2;
    eNFA.push_back(make_pair(max_state - 1, make_pair(b, max_state)));
}

nfa union_enfa(nfa &eNFA1, int start_state1, int accepting_state1,
nfa &eNFA2, int start_state2, int accepting_state2){
    max_state++;
    nfa eNFA;
    eNFA.push_back(make_pair(max_state, make_pair('e', start_state1)));
    eNFA.push_back(make_pair(max_state, make_pair('e', start_state2)));
    max_state++;
    eNFA.push_back(make_pair(accepting_state1, make_pair('e', max_state)));
    eNFA.push_back(make_pair(accepting_state2, make_pair('e', max_state)));
    for(auto &m:eNFA1){
        eNFA.push_back(m);
    }
    for(auto &m:eNFA2){
        eNFA.push_back(m);
    }
    return eNFA;
}

nfa concatenation_enfa(nfa &eNFA1, int start_state1, int accepting_state1,
nfa &eNFA2, int start_state2, int accepting_state2){
    nfa eNFA;
    for(auto &m:eNFA1){
        eNFA.push_back(m);
    }
    for(auto &m:eNFA2){
        eNFA.push_back(m);
    }
    eNFA.push_back(make_pair(accepting_state1, make_pair('e', start_state2)));
    return eNFA;
}

nfa kleen_closeure_enfa(nfa &eNFA1, int start_state, int accepting_state){
    nfa eNFA;
    for(auto &m:eNFA1){
        eNFA.push_back(m);
    }
    eNFA.push_back(make_pair(accepting_state, make_pair('e', start_state)));
    max_state++;
    eNFA.push_back(make_pair(max_state, make_pair('e', start_state)));
    eNFA.push_back(make_pair(max_state, make_pair('e', max_state + 1)));
    max_state++;
    eNFA.push_back(make_pair(accepting_state, make_pair('e', max_state)));
    return eNFA;
}

vi find_symbol(char b, string &regex){
    vi positions;
    for(int i=0; i<regex.size(); i++){
        if (regex[i] == b) positions.push_back(i);
    }
    return positions; // it develops bijection between position in regex
} // and position among same symbols

void bracket_map(string &regex, mii &left_to_right, mii &right_to_left){
    left_to_right.clear();
    right_to_left.clear();
    stack <int> s;
    for(int i=0; i<regex.size(); i++){
        if(regex[i] == '(') s.push(i);
        if(regex[i] == ')'){
            left_to_right.insert(make_pair(s.top(), i));
            right_to_left.insert(make_pair(i, s.top()));
            s.pop();
        }
    }
} // it develops bijection between positon of left and right bracket

void insert_symbol(string &regex, int position, char symbol){
    for(int i = regex.size(); i > position - 1; i--){
        regex[i] = regex[i - 1];
    }
    regex[position] = symbol;
}

void insert_brackets(string &regex, mii &left_to_right, mii &right_to_left
, vi &add, vi &multiply, vi &closure){
    for(int i=0; i<add.size(); i++){
        int j = add[i];
        if(regex[j - 1] != ')') insert_symbol(regex, j, '(');
        else{
            int k = right_to_left[j - 1];
            insert_symbol(regex, k, '(');
        }
        
        if(regex[j + 1] != '(') insert_symbol(regex, j + 2, ')');
        else{
            int k = left_to_right[j + 1];
            insert_symbol(regex, k + 1, ')');
        }
    }
    for(int i=0; i<multiply.size(); i++){
        int j = multiply[i];
        if(regex[j - 1] != ')') insert_symbol(regex, j, '(');
        else{
            int k = right_to_left[j - 1];
            insert_symbol(regex, k, '(');
        }
        if(regex[j + 1] != '(') insert_symbol(regex, j + 2, ')');
        else{
            int k = left_to_right[j + 1];
            insert_symbol(regex, k + 1, ')');
        }
    }
    for(int i=0; i<closure.size(); i++){
        int j = closure[i];
        if(regex[j - 1] != ')') insert_symbol(regex, j, '(');
        else{
            int k = right_to_left[j - 1];
            insert_symbol(regex, k, '(');
        }
        insert_symbol(regex, j + 1, ')');
    }
}

void remove_brackets(string &regex, mii &left_to_right, mii &right_to_left){
    vi remove;
    for(int i=0; i<regex.size() - 2; i++){
        if((regex[i] == '(') && (regex[i + 2] == ')')){
            remove.push_back(i);
            remove.push_back(i + 2);
        }
    }
    for(int i=0; i<regex.size() - 1; i++){
        if((regex[i] == '(') && (regex[i + 1] == ')')){
            remove.push_back(i);
            remove.push_back(i + 1);
        }
    }
    for(int i=0; i<regex.size() - 3; i++){
        if((regex[i] == '(') && (regex[i + 1] == '(')){
            int j = left_to_right[i];
            int k = left_to_right[i+1];
            if(j == k+1){
                remove.push_back(i);
                remove.push_back(i + 1);
                remove.push_back(j);
                remove.push_back(k);
            }
        }
    }
    sort(remove.begin(), remove.end());
    for(int i=remove.size()-1; i>=0; i--){
        remove_symbol(regex, i);
    }
}

void remove_symbol(string &regex, int position){
    for(int i = position; i < regex.size() - 1; i++){
        regex[i] = regex[i + 1];
    }
    regex[regex.size() - 1] = ' ';
    regex.pop_back();
}