#include <bits/stdc++.h>
using namespace std;
#define nfa vector <pair <int, pair <char, int> > >
#define pii pair <int, int>
int max_state;
char useless;

template <typename T>
T belongs_to(T x, T s){
    return s.find(x) != s.end();
}

void manipulate_regex(string &regex);
void remove_symbol(string &, int);
void add_brackets_closure(string &regex);
void add_brackets_multiply(string &regex);
void add_brackets_add(string &regex);
void insert_symbol(string &regex, int position, char symbol);
pii make_enfa(nfa &, int , int , string &);
int find_most_prior(string &);
void display_nfa(nfa &NFA);
string cut_string(string &, int, int);

int main(){
    string regex;
    cout << "Enter the regex. enter ( for left bracket, ) for right";
    cout << " bracket, e for epsilon, p for phi, + for union, x or nothing";
    cout << " for concatenation and * for kleen closure. Spaces will be";
    cout << " ignored and all other symbols will be treated as elements of";
    cout << " alphabet. Precedence order of operators is * > x > +." << endl;
    manipulate_regex(regex);
    nfa eNFA;
    pii states;
    states = make_enfa(eNFA, max_state, max_state, regex);
    display_nfa(eNFA);
    cout << "start state is " << states.first << endl;
    cout << "accepting state is " << states.second << endl;
    return 0;
}

void manipulate_regex(string &regex){
    getline(cin, regex);
    if(regex[0] != '('){
        insert_symbol(regex, 0, '(');
        insert_symbol(regex, regex.size(), ')');
    }
    if(regex[regex.size()-1] != ')'){
        insert_symbol(regex, 0, '(');
        insert_symbol(regex, regex.size(), ')');
    } 
    for(int i=0; i<regex.size(); i++){
        if(regex[i] == ' '){
            remove_symbol(regex, i);
            i--;
        }
    }
    for(int i=0; i<regex.size() - 1; i++){
        if((regex[i]!='+')&&(regex[i]!='x')&&(regex[i]!='(')){
            if((regex[i+1]!='+')&&(regex[i+1]!='x')&&(regex[i+1]!='*')&&(regex[i+1]!=')')){
                insert_symbol(regex, i + 1, 'x');
            }
        }
    }
    cout << regex << endl; 
    add_brackets_closure(regex);
    // cout << regex << endl; 
    add_brackets_multiply(regex);
    add_brackets_add(regex);
    cout << "rectified regex is ";
    cout << regex << endl;    
}

void remove_symbol(string &regex, int position){
    for(int i = position; i < regex.size() - 1; i++){
        regex[i] = regex[i + 1];
    }
    regex[regex.size() - 1] = ' ';
    regex.pop_back();
}

void add_brackets_closure(string &regex){
    int i = 1;
    while(i < regex.size() - 1){
        int j, counter = 0, counter1 = 0;
        if(regex[i] == '*'){
            counter = 0;
            if(regex[i+1] != ')'){
                insert_symbol(regex, i+1, ')');
                counter1 += 2;;
            }
            if(regex[i-1] != ')'){
                if(regex[i-2] != '('){
                    insert_symbol(regex, i-1, '(');
                    counter1++;
                }
            }else{
                counter++;
                j = i - 2;
                while(counter){
                    if(regex[j] == '(') counter--;
                    if(regex[j] == ')') counter++;
                    j--;
                }
                if(regex[j] != '('){
                    insert_symbol(regex, j+1, '(');
                    counter1++;
                }else{
                    if(counter1) insert_symbol(regex, j+1, '(');
                }  
            }
            if(counter1 == 1){
                insert_symbol(regex, i+2, ')');
                counter1++;
            }
        }
        i++;
        if(counter1) i++;
    }
}

void add_brackets_multiply(string &regex){
    int i = 1;
    while(i < regex.size() - 2){
        int j, counter = 0, counter1 = 0;
        if(regex[i] == 'x'){
            counter = 0;
            if(regex[i+1] != '('){
                if(regex[i+2] != ')'){
                    insert_symbol(regex, i+2, ')');
                    counter1 += 2;
                }
            }else{
                counter++;
                j = i + 2;
                while(counter){
                    if(regex[j] == '(') counter++;
                    if(regex[j] == ')') counter--;
                    j++;
                }
                if(regex[j] != ')'){
                    insert_symbol(regex, j, ')');
                    counter1 += 2;
                }
            }
            counter = 0;
            if(regex[i-1] != ')'){
                if(regex[i-2] != '('){
                    insert_symbol(regex, i-1, '(');
                    counter1++;
                }else{
                    if(counter1) insert_symbol(regex, i-1, '(');
                }
            }else{
                counter++;
                j = i - 2;
                while(counter){
                    if(regex[j] == '(') counter--;
                    if(regex[j] == ')') counter++;
                    j--;
                }
                if(regex[j] != '('){
                    insert_symbol(regex, j+1, '(');
                    counter1++;
                }else{
                    if(counter1) insert_symbol(regex, j+1, '(');
                }
            }
            counter = 0;
            if(counter1 == 1){
                i++;
                if(regex[i+1] != '('){
                    insert_symbol(regex, i+2, ')');
                    counter1++;
                }else{
                    counter++;
                    j = i + 2;
                    while(counter){
                        if(regex[j] == '(') counter++;
                        if(regex[j] == ')') counter--;
                        j++;
                    }
                    insert_symbol(regex, j, ')');
                    counter1++;
                }
                i--;
            }
        }
        i++;
        if(counter1) i++;
    }
}

void add_brackets_add(string &regex){
    int i = 1;
    while(i < regex.size() - 2){
        int j, counter = 0, counter1 = 0;
        if(regex[i] == '+'){
            counter = 0;
            if(regex[i+1] != '('){
                if(regex[i+2] != ')'){
                    insert_symbol(regex, i+2, ')');
                    counter1 += 2;
                }
            }else{
                counter++;
                j = i + 2;
                while(counter){
                    if(regex[j] == '(') counter++;
                    if(regex[j] == ')') counter--;
                    j++;
                }
                if(regex[j] != ')'){
                    insert_symbol(regex, j, ')');
                    counter1 += 2;
                }
            }
            counter = 0;
            if(regex[i-1] != ')'){
                if(regex[i-2] != '('){
                    insert_symbol(regex, i-1, '(');
                    counter1++;
                }else{
                    if(counter1) insert_symbol(regex, i-1, '(');
                }
            }else{
                counter++;
                j = i - 2;
                while(counter){
                    if(regex[j] == '(') counter--;
                    if(regex[j] == ')') counter++;
                    j--;
                }
                if(regex[j] != '('){
                    insert_symbol(regex, j+1, '(');
                    counter1++;
                }else{
                    if(counter1) insert_symbol(regex, j+1, '(');
                }
            }
            counter = 0;
            if(counter1 == 1){
                i++;
                if(regex[i+1] != '('){
                    insert_symbol(regex, i+2, ')');
                    counter1++;
                }else{
                    counter++;
                    j = i + 2;
                    while(counter){
                        if(regex[j] == '(') counter++;
                        if(regex[j] == ')') counter--;
                        j++;
                    }
                    insert_symbol(regex, j, ')');
                    counter1++;
                }
                i--;
            }
        }
        i++;
        if(counter1) i++;
    }
}

void insert_symbol(string &regex, int position, char symbol){
    if(position == regex.size()){
        regex.push_back(symbol);
        return;
    }
    char temp = regex[regex.size() - 1];
    for(int i = regex.size() - 1; i > position - 1; i--){
        regex[i] = regex[i - 1];
    }
    regex[position] = symbol;
    regex.push_back(temp);
}

pii make_enfa(nfa &NFA, int start_state, int accepting_state, string &remain){
    // cout << "remain: " << remain << endl;
    if(remain[0] != '('){
        pii states = make_pair(start_state, accepting_state);
        start_state = max_state;
        // cout << "start state is " << start_state << endl;
        accepting_state = max_state++;
        // cout << "accepting state is " << accepting_state << endl;
        if(remain[0] == 'e') return states; 
        accepting_state = max_state++;
        // cout << "accepting state is " << accepting_state << endl;
        states = make_pair(start_state, accepting_state);
        if(remain[0] == 'p') return states;
        NFA.push_back(make_pair(start_state, make_pair(remain[0], accepting_state)));
        return states;
    } else if(remain[1] == ')') return make_pair(-1, -1);
    int pos = find_most_prior(remain);
    // cout << "pos = " << pos << endl;
    switch(remain[pos]){
        case '*':{
            int start_state1, accepting_state1;
            string remain1;
            remain1 = cut_string(remain, 1, pos - 1);
            pii states1 = make_enfa(NFA, start_state1, accepting_state1, remain1);
            start_state1 = states1.first;
            accepting_state1 = states1.second;
            // display_nfa(NFA);
            start_state = max_state++;
            // cout << "location of start_state: " << &start_state << endl;
            // cout << "location of max_state: " << &max_state << endl;
            // cout << "start state is " << start_state << endl;
            // cout << "max state is " << max_state << endl;
            accepting_state = max_state++;
            pii states = make_pair(start_state, accepting_state);
            // cout << "accepting state is " << accepting_state << endl;
            // cout << "start state is " << start_state << endl;
            NFA.push_back(make_pair(start_state, make_pair('e', start_state1)));
            NFA.push_back(make_pair(start_state, make_pair('e', accepting_state)));
            NFA.push_back(make_pair(accepting_state1, make_pair('e', accepting_state)));
            NFA.push_back(make_pair(accepting_state1, make_pair('e', start_state1)));
            return states;
        }

        case 'x':{
            int start_state1, accepting_state1;
            int start_state2, accepting_state2;
            string remain1, remain2;
            remain1 = cut_string(remain, 1, pos - 1);
            remain2 = cut_string(remain, pos + 1, remain.size() - 2);
            pii states1 = make_enfa(NFA, start_state1, accepting_state1, remain1);
            start_state1 = states1.first;
            accepting_state1 = states1.second;
            // display_nfa(NFA);
            pii states2 = make_enfa(NFA, start_state2, accepting_state2, remain2);
            start_state2 = states2.first;
            accepting_state2 = states2.second;
            // display_nfa(NFA);
            start_state = start_state1;
            accepting_state = accepting_state2;
            pii states = make_pair(start_state, accepting_state);
            NFA.push_back(make_pair(accepting_state1, make_pair('e', start_state2)));
            return states;
        }

        case '+':{
            int start_state1, accepting_state1;
            int start_state2, accepting_state2;
            string remain1, remain2;
            remain1 = cut_string(remain, 1, pos - 1);
            remain2 = cut_string(remain, pos + 1, remain.size() - 2);
            pii states1 = make_enfa(NFA, start_state1, accepting_state1, remain1);
            start_state1 = states1.first;
            accepting_state1 = states1.second;
            // display_nfa(NFA);
            pii states2 = make_enfa(NFA, start_state2, accepting_state2, remain2);
            start_state2 = states2.first;
            accepting_state2 = states2.second;
            // display_nfa(NFA);
            start_state = max_state++;
            accepting_state = max_state++;
            pii states = make_pair(start_state, accepting_state);
            NFA.push_back(make_pair(start_state, make_pair('e', start_state1)));
            NFA.push_back(make_pair(start_state, make_pair('e', start_state2)));
            NFA.push_back(make_pair(accepting_state1, make_pair('e', accepting_state)));
            NFA.push_back(make_pair(accepting_state2, make_pair('e', accepting_state)));
            return states;
        }
    }
    return make_pair(-1, -1);
}

int find_most_prior(string &regex){
    int counter = 1;
    for(int i=1; i<regex.size() - 1; i++){
        if((regex[i] == '+') || (regex[i] == 'x') || (regex[i] == '*')){
            if(counter == 1) return i;
        }
        if(regex[i] == '(') counter++;
        if(regex[i] == ')') counter--;
    }
    return - 1;
}

string cut_string(string &regex, int start_pos, int end_pos){
    string str;
    for(int i=start_pos; i<=end_pos; i++){
        str.push_back(regex[i]);
    }
    return str;
}

void display_nfa(nfa &NFA){
    cout << endl << "our eNFA is" << endl;
    for(auto &m:NFA){
        cout << m.first << " goes to " << m.second.second;
        cout << " via " << m.second.first << endl;
    }
}
