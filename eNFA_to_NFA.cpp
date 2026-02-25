#include <bits/stdc++.h>
using namespace std;
#define nfa vector <pair <int, pair <char, int> > >
#define si set <int>
#define ssi set <set <int> >
#define sc set <char>
char useless;
int t; // number of transitions;
si accepting_states_eNFA;
int start_state_eNFA;

void input_eNFA(nfa &);
void display_NFA(nfa &);
si multi_transition(si &, char b, nfa &);
void e_transition(si &, nfa &);
si si_union(si &, si &);
si final_transition(int a, char b, nfa &);
sc alphabet_NFA(nfa &);
nfa make_NFA(nfa &);
void display_si(si &s);
si accepting_states_set(nfa &);

int main(){
    nfa NFA, eNFA;
    input_eNFA(eNFA);
    NFA = make_NFA(eNFA);
    display_NFA(NFA);
    cout << "set of accepting states";
    si s = accepting_states_set(eNFA);
    display_si(s);
}

void input_eNFA(nfa &eNFA){
    int c, a = 0; // transition happend from a to c via b
    char b;  
    cin >> t; // Enter the total number of transitions
    // Enter the transitions in the form a b c where
    // a and c are states and b is an element of alphabet
    // to denote there is a transition from a to c via b
    // Make sure a>=0, b is a character except space and new line and c>=0
    // enter 'e' to denote empty transitions (dont use E)
    for(int i=0; i<t; i++){
        cin >> a >> b;
        while(b == ' ' || b == '\n') cin >> b;
        cin >> c;
        eNFA.push_back(make_pair(a, (make_pair(b, c))));
    }
    //display_NFA(NFA);
    sort(eNFA.begin(), eNFA.end());
    // enter set of accepting states(-1 to to stop entering)
    cin >> a;
    while(a >= 0){
        accepting_states_eNFA.insert(a);
        cin >> a;
    }
    // enter start state;
    cin >> start_state_eNFA;
}

void display_NFA(nfa &NFA){
    for(auto &m:NFA){
        cout << m.first << " goes to " << m.second.second << " via " << m.second.first << endl;
    }
}

si multi_transition(si &s1, char b, nfa &eNFA){
    si s;
    for(auto &m:eNFA){
        if(s1.find(m.first)!=s1.end()){
            if(m.second.first == b) s.insert(m.second.second);
        } 
    }
    return s;
}

void e_transition(si &s, nfa &eNFA){
    si new_states, s_prev;
    while(s != s_prev){
        s_prev = s;
        new_states = multi_transition(s, 'e', eNFA);
        s = si_union(s, new_states);
    }
}

si si_union(si &a, si &b){
    si s;
    for(auto &m1:a){
        s.insert(m1);
    }
    for(auto &m1:b){
        s.insert(m1);
    }
    return s;
}

si final_transition(int a, char b, nfa &eNFA){
    si s;
    s.insert(a);
    e_transition(s, eNFA);
    s = multi_transition(s, b, eNFA);
    e_transition(s, eNFA);
    return s;
}

si set_of_states_NFA(nfa &NFA){
    si states;
    for(auto &m:NFA){
        states.insert(m.first);
        states.insert(m.second.second);
    }
    return states;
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

nfa make_NFA(nfa &eNFA){
    nfa NFA;
    si set_of_states = set_of_states_NFA(eNFA);
    sc alphabet = alphabet_NFA(eNFA);
    alphabet.erase('e');
    for(auto &m1:set_of_states){
        for(auto &m2:alphabet){
            si s = final_transition(m1, m2, eNFA);
            for(auto &m3:s)
            NFA.push_back(make_pair(m1, make_pair(m2, m3)));
        }
    }
    sort(NFA.begin(), NFA.end());
    return NFA;
}

void display_si(si &s){
    cout << ": {";
    for(auto &m:s){
        cout << m << ", ";
    }
    cout << " }" << endl;
}

si accepting_states_set(nfa &eNFA){
    si s;
    s.insert(start_state_eNFA);
    e_transition(s, eNFA);
    for(auto &m:accepting_states_eNFA){
        if(s.find(m) != s.end()){
            accepting_states_eNFA.insert(start_state_eNFA);
        }
    }
    return accepting_states_eNFA;
}