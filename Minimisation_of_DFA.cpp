#include <bits/stdc++.h>
using namespace std;
#define dfa map <pair <int, char>, int>
#define ssi set <set <int> >
#define si set <int>
#define sc set <char>
#define spii set <pair <int, int> >
#define tdfa map <pair <set <int>, char>, set <int> > 
#define msii map <set <int>, int>
char useless;
int t; // total number of transitions
si accepting_state_DFA; // set of all accepting states
int start_state_DFA;

void input_DFA(dfa &DFA);
void display_DFA(dfa &DFA);
si set_of_states_DFA(dfa &DFA);
sc alphabet_DFA(dfa &DFA);
spii MN_table(si &);
ssi ssi_union(ssi &);
si ssi_elements(ssi &);
void MN_step1(spii &, spii &);
void MN_stepn(spii &, spii &, dfa &);
ssi make_eqclass(dfa &);
ssi spii_to_ssi(spii &s);
tdfa make_DFA(dfa &, ssi &);
dfa simplify2_DFA(tdfa &, si &, ssi &, ssi &);
void inaccesible_state(dfa &);
void display_ssi(ssi &);
void display_spii(spii &);
void display_tdfa(tdfa &);
void display_si(si &);
si find_start_state_tdfa(dfa &, ssi &);
ssi find_accepting_state_tdfa(dfa &, ssi &);

int main(){
    dfa DFA;
    input_DFA(DFA);
    display_DFA(DFA);
    // useless = getchar();
    ssi eqclass = make_eqclass(DFA);
    // cout << endl << "eqclass"; 
    // display_ssi(eqclass); 
    tdfa DFA1 = make_DFA(DFA, eqclass);
    si start_state_DFA1 = find_start_state_tdfa(DFA, eqclass);
    ssi accepting_states_DFA1 = find_accepting_state_tdfa(DFA, eqclass);
    display_tdfa(DFA1);
    cout << endl << "starting state of minimised DFA";
    display_si(start_state_DFA1);
    cout << "accepting states of minimised DFA";
    display_ssi(accepting_states_DFA1);
    cout << endl << "after simplification it becomes as follows:- ";
    DFA = simplify2_DFA(DFA1, start_state_DFA1, accepting_states_DFA1, eqclass);
    inaccesible_state(DFA);
    display_DFA(DFA);
    return 0;
}

void input_DFA(dfa &DFA){
    int c, a = 0; // transition happend from a to c via b
    char b; // if a == -1 then loop end; 
    cout << "Enter the total number of transitions: ";
    cin >> t; 
    cout << "Enter the transitions in the form a b c where ";
    cout << "a and c are states and b is an element of alphabet ";
    cout << "to denote there is a transition from a to c via b." << endl;
    cout << "Make sure a>=0, b is a character except space and new line and c>=0 ";
    cout << endl;
    for(int i=0; i<t; i++){
        cin >> a >> b;
        while(b == ' ' || b == '\n') cin >> b;
        cin >> c;
        DFA[make_pair(a,b)] = c;
    }
    cout << "Enter the accepting states(enter a negative number to end entering): ";
    cin >> a;
    while(a>=0){
        accepting_state_DFA.insert(a);
        cin >> a;
    }
    cout << "Enter the starting state: ";
    cin >> start_state_DFA;
}

void display_DFA(dfa &DFA){
    cout << endl << "DFA is:-" << endl;
    for(auto &m:DFA){
        cout << m.first.first << " goes to " << m.second << " via " << m.first.second << endl;
    }
    cout << endl << "accepting states";
    display_si(accepting_state_DFA);
    cout << "starting state is " << start_state_DFA << endl;
}
    
si set_of_states_DFA(dfa &DFA){
    si states;
    for(auto &m:DFA){
        states.insert(m.first.first);
        states.insert(m.second);
    }
    return states;
}

sc alphabet_DFA(dfa &DFA){
    sc alphabet;
    char counter = DFA.begin()->first.second;
    alphabet.insert(counter);
    for(auto &m:DFA){
        if(m.first.second != counter){
            alphabet.insert(m.first.second);
            counter = m.first.second;
        }
    }
    return alphabet;
}

spii MN_table(si &s){
    spii table;
    for(auto &m1:s){
        for(auto &m2:s){
            if((m1!=m2) && (table.find(make_pair(m2,m1)) == table.end())){
                table.insert(make_pair(m1,m2));
            } 
        }
    }
    return table;
}

ssi ssi_union(ssi &s){ // let s be a set of sets of integers
    si s1 = ssi_elements(s); // let s1 be the union of all those set which belong to s
    ssi temp, result;
    for(auto &m1:s1){ // let m1 be an element of s1
        for(auto &m2:s){ // let m2 be an element of s
            if(m2.find(m1) != m2.end()) temp.insert(m2); // if m1 belongs to m2 then 
        } // insert m2 in temp. Thus temp contains set of all sets which contain m1 and
        si temp1 = ssi_elements(temp); // which are contained in s. let temp2 be union of
        result.insert(temp1); // all sets which belong to temp. insert temp1 in result.
        temp.clear(); // temp again becomes empty. so result is a partition of s1.
    }
    return result;
}

si ssi_elements(ssi &s){ // this function finds union of all elements of a given
    si s1; // set of sets
    for(auto &m1:s){
        for(auto &m2:m1){
            s1.insert(m2);
        }
    }
    return s1;
}

void MN_step1(spii &unmarked, spii &marked){
    spii unmarked1 = unmarked;
    for(auto &m1:unmarked1){
        if(accepting_state_DFA.find(m1.first) == accepting_state_DFA.end()){
            if(accepting_state_DFA.find(m1.second) != accepting_state_DFA.end()){
                marked.insert(m1);
                unmarked.erase(m1);
            }
        }
        if(accepting_state_DFA.find(m1.second) == accepting_state_DFA.end()){
            if(accepting_state_DFA.find(m1.first) != accepting_state_DFA.end()){
                marked.insert(m1);
                unmarked.erase(m1);
            }
        }
        // cout << endl << "unmarked";
        // display_spii(unmarked);
        // cout << endl << "marked";
        // display_spii(marked);
    }
}

void MN_stepn(spii &unmarked, spii &marked, dfa &DFA){
    sc alphabet = alphabet_DFA(DFA);
    spii unmarked1 = unmarked;
    for(auto &m4:unmarked1){
        for(auto &m3:alphabet){
            auto m1 = DFA.find(make_pair(m4.first, m3))->second;
            auto m2 = DFA.find(make_pair(m4.second, m3))->second;
            auto m5 = make_pair(m1, m2);
            auto m6 = make_pair(m2, m1);
            if(marked.find(m5) != marked.end()) {
                marked.insert(m4);
                unmarked.erase(m4);
                break;
            }if(marked.find(m6) != marked.end()) {
                marked.insert(m4);
                unmarked.erase(m4);
                break;
            }
        }
    }
}

ssi make_eqclass(dfa &DFA){
    si s = set_of_states_DFA(DFA);
    // cout << endl << "set of states of DFA";
    // display_si(s);
    spii unmarked = MN_table(s);
    // cout << endl << "MN table";
    // display_spii(unmarked);
    //useless = getchar(); 
    spii marked;
    MN_step1(unmarked, marked);
    spii prev_unmarked = unmarked;
    // cout << endl << "unmarked after 1 step";
    // display_spii(unmarked);
    // cout << endl << "marked after 1 step";
    // display_spii(marked);
    // cout << endl << "prev_unmarked after 1 step";
    // display_spii(prev_unmarked);
    int step = 2; 
    MN_stepn(unmarked, marked, DFA);
    // cout << endl << "unmarked after " << step << " steps";
    // display_spii(unmarked);
    // cout << endl << "marked after " << step << " steps";
    // display_spii(marked);
    // cout << endl << "prev_unmarked after " << step << " steps";
    // display_spii(prev_unmarked);
    while (prev_unmarked != unmarked){
        // useless = getchar();
        prev_unmarked = unmarked;
        MN_stepn(unmarked, marked, DFA);
        step++;
        // cout << endl << "unmarked after " << step << " steps";
        // display_spii(unmarked);
        // cout << endl << "marked after " << step << " steps";
        // display_spii(marked);
        // cout << endl << "prev_unmarked after " << step << " steps";
        // display_spii(prev_unmarked);
    }
    // cout << endl << "unmarked after " << step << " steps";
    // display_spii(unmarked);
    // cout << endl << "marked after " << step << " steps";
    // display_spii(marked);
    ssi eqclass = spii_to_ssi(unmarked); 
    for(auto &m2:s){
        int counter = 0;
        for(auto &m1:unmarked){
            if((m1.first == m2) || (m1.second == m2)) counter = 1;
        }
        if(!counter){
            si s1;
            s1.insert(m2);
            eqclass.insert(s1);
        }
    }
    return eqclass;
}

ssi spii_to_ssi(spii &s){
    ssi s1;
    for(auto &m:s){
        si s2;
        s2.insert(m.first);
        s2.insert(m.second);
        s1.insert(s2);
    }
    return s1;
}

tdfa make_DFA(dfa &DFA, ssi &new_state_set){
    tdfa DFA1;
    // for(auto &m1:new_state_set){
    //     for(auto &m2:alphabet_DFA(DFA)){
    //         DFA1[make_pair(m1, m2)];
    //     }
    // }
    for(auto &m1:DFA){
        // display_tdfa(DFA1);
        // useless = getchar();
        si m3, m4;
        for(auto &m2:new_state_set){
            if(m2.find(m1.first.first) != m2.end()) m3 = m2;
            if(m2.find(m1.second) != m2.end()) m4 = m2;
        }
        DFA1[make_pair(m3, m1.first.second)] = m4;
    }
    return DFA1;
}

dfa simplify2_DFA(tdfa &DFA1, si &start_state, ssi &accepting_states, ssi &new_state_set){
    msii bijection;
    int counter = 0;
    for(auto &m1:new_state_set){
        bijection[m1] = counter;
        counter++;
    }
    dfa DFA;
    for(auto &m:DFA1){
        DFA[make_pair(bijection[m.first.first], m.first.second)] = bijection[m.second];
    }
    accepting_state_DFA.clear();
    start_state_DFA = bijection[start_state];
    for(auto &m:accepting_states){
        accepting_state_DFA.insert(bijection[m]);
    }
    return DFA;
}

void inaccesible_state(dfa &DFA){
    si remove;
    for(auto &m1: set_of_states_DFA(DFA)){
        if(m1 == start_state_DFA) continue;
        int counter = 0;
        for(auto &m2: DFA){
            if(m2.second == m1) counter = 1;
        }
        if(!counter) remove.insert(m1);
    }
    dfa DFA1;
    while(remove.size()){
        DFA1 = DFA;
        for(auto &m2: DFA1){
            if(remove.find(m2.second) != remove.end()) DFA.erase(m2.first);
        }
        for(auto &m:remove){
            if(accepting_state_DFA.find(m) != accepting_state_DFA.end()){
                accepting_state_DFA.erase(m);
            }
        }
        remove.clear();
        for(auto &m1: set_of_states_DFA(DFA)){
            if(m1 == start_state_DFA) continue;
            int counter = 0;
            for(auto &m2: DFA){
                if(m2.second == m1) counter = 1;
            }
            if(!counter) remove.insert(m1);
        }
    }
}

void display_ssi(ssi &s){
    cout << ": {";
    for(auto &m1:s){
        cout << " {";
        for(auto &m2:m1){
            cout << m2 << ", ";
        }
        cout << "},";
    }
    cout << " }" << endl;
}

void display_spii(spii &s){
    cout << ": {";
    for(auto &m1:s){
        cout << " {" << m1.first << ", " << m1.second << "},";
    }
    cout << " }" << endl;
}

void display_tdfa(tdfa &DFA){
    cout << endl << "Minimised DFA is:-";
    for(auto &m1:DFA){
        cout << endl << "(";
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

void display_si(si &s){
    cout << ": {";
    for(auto &m:s){
        cout << m << ", ";
    }
    cout << " }" << endl;
}

si find_start_state_tdfa(dfa &DFA, ssi &eqclass){
    for(auto &m1:eqclass){
        if(m1.find(start_state_DFA) != m1.end()) return m1;
    }
    si s;
    return s;
}

ssi find_accepting_state_tdfa(dfa &DFA, ssi &eqclass){
    ssi accepting_states_tdfa;
    for(auto &m1:eqclass){
        for(auto &m2:accepting_state_DFA){
            if(m1.find(m2) != m1.end()){
                accepting_states_tdfa.insert(m1);
            }
        }
    }
    return accepting_states_tdfa;
}