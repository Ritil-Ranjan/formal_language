#include <bits/stdc++.h>
using namespace std;
#define nfa vector <pair <int, pair <char, int> > >
#define dfa map <pair <int, char>, int>
#define si set <int>
#define sc set <char>
using tdfa = map <pair <si, char>, si>;
int t; // total number of transition
char useless;

dfa simplify_DFA(tdfa &DFA1, int n);
si mapping(int num);
int inverse_map(si s, int n);
void display_set(si &s);
void display_sc(sc &s);
int max_set(si &s);
tdfa NFA_to_DFA(nfa &NFA, int n, sc &alphabet);
sc alphabet_NFA(nfa &NFA);
int number_of_states(nfa &NFA);
si set_of_states_NFA(nfa &NFA);
void display_tDFA(tdfa &DFA1);
void display_DFA(dfa &DFA);
void display_NFA(nfa &NFA);
void input_NFA(nfa &NFA);

int main(){
    nfa NFA;
    input_NFA(NFA);
    cout << endl << "transitions of our NFA are as follows:-" << endl;
    display_NFA(NFA);
//    dfa DFA;
    si states = set_of_states_NFA(NFA);
    sc alphabet = alphabet_NFA(NFA);
    cout << endl << "the alphabet contains: ";
    display_sc(alphabet);
    cout << "the states are: ";
    display_set(states);
    //cout << "size of NFA is " << NFA.size() << endl;
    tdfa DFA1 = NFA_to_DFA(NFA, max_set(states) + 1, alphabet);
    cout << endl << "The DFA from subset construction is: " << endl;
    display_tDFA(DFA1);
    dfa DFA = simplify_DFA(DFA1, max_set(states) + 1);
    cout << endl << "when the states are clearly written, it becomes:- " << endl;
    display_DFA(DFA);
    return 0;
}

dfa simplify_DFA(tdfa &DFA1, int n){
    dfa DFA;
    for(auto &m:DFA1){
        // cout << "set is ";
        // display_set(m.first.first);
        // cout << endl;
        DFA[make_pair(inverse_map(m.first.first, n),m.first.second)] = inverse_map(m.second, n);
    }
    return DFA;
}

si mapping(int num){
    si s;
    int counter = 0;
    while(num>0){
        if(num%2) s.insert(counter);
        counter++;
        num /= 2;
    }
    return s;
}

void display_set(si &s){
    for(auto &m:s){
        cout << m << ", ";
    }
    cout << endl;
}

void display_sc(sc &s){
    for(auto &m:s){
        cout << m << ", ";
    }
    cout << endl;
}

int max_set(si &s){
    int max = *s.begin();
    for(auto &m:s){
        if(max<m) max = m;
    }
    return max;
}

int inverse_map(si s, int n){
    int answer = 0;
    for(int i=0; i<n; i++){
        if(s.find(i) != s.end()) answer += pow(2,i);
    }
    // cout << "set is ";
    // display_set(s);
    // cout << endl << "answer is " << answer << endl;
    return answer;
}

tdfa NFA_to_DFA(nfa &NFA, int n, sc &alphabet){
    tdfa DFA1;
    for(int i=0; i<pow(2,n); i++){
        si s = mapping(i);
        // cout << "i = " << i << ", s contains: ";
        // display_set(s);
        for(auto &m:alphabet){
            DFA1.emplace(make_pair(s,m), si());
        }
    }
    cout << "size of DFA1 is " << DFA1.size() << endl;
    for(auto &m1:DFA1){
        si exit_state_set = m1.first.first;
        char symbol = m1.first.second;
        for(auto &m2:exit_state_set){
            int i = 0;
            while(NFA[i].first < m2) i++;
            if(NFA[i].first > m2) continue;
            while(NFA[i].second.first < symbol) i++;
            while((NFA[i].second.first == symbol) && (NFA[i].first == m2)){
                m1.second.insert(NFA[i].second.second);
                i++;
            }
        }
    }
    return DFA1;
}

sc alphabet_NFA(nfa &NFA){
    sc alphabet;
    char counter = NFA[0].second.first;
    alphabet.insert(counter);
    for(auto &m:NFA){
        if(m.second.first != counter){
            alphabet.insert(m.second.first);
            counter = m.second.first;
        }
    }
    return alphabet;
}

int number_of_states(nfa &NFA){
    int n = 1;
    int counter = NFA[0].first;
    for(auto &m:NFA){
        if(m.first != counter){
            n++;
            counter = m.first;
        }
    }
    return n;
}

si set_of_states_NFA(nfa &NFA){
    si states;
    for(auto &m:NFA){
        states.insert(m.first);
        states.insert(m.second.second);
    }
    return states;
}

void display_tDFA(tdfa &DFA1){
    for(auto &m1:DFA1){
        cout << "(";
        for(auto &m2:m1.first.first){
            cout << m2 << ", ";
        }
        cout << ") goes to (";
        for(auto &m2:m1.second){
            cout << m2 << ", ";
        }
        cout << ") via " << m1.first.second << endl;
    }
}

void display_DFA(dfa &DFA){
    for(auto &m:DFA){
        cout << m.first.first << " goes to " << m.second << " via " << m.first.second << endl;
    }
}

void display_NFA(nfa &NFA){
    for(auto &m:NFA){
        cout << m.first << " goes to " << m.second.second << " via " << m.second.first << endl;
    }
}

void input_NFA(nfa &NFA){
    int c, a = 0; // transition happend from a to c via b
    char b; // if a == -1 then loop end; 
    cin >> t; // Enter the total number of transitions
    // Enter the transitions in the form a b c where
    // a and c are states and b is an element of alphabet
    // to denote there is a transition from a to c via b
    // Make sure a>=0, b is a character except space and new line and c>=0
    for(int i=0; i<t; i++){
        cin >> a >> b;
        while(b == ' ' || b == '\n') cin >> b;
        cin >> c;
        NFA.push_back(make_pair(a,(make_pair(b,c))));
    }
    //display_NFA(NFA);
    sort(NFA.begin(), NFA.end());
}
