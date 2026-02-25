#include <bits/stdc++.h>
using namespace std;
#define dfa map <pair <int, char>, int>
#define si set <int>
#define vi vector <int>
#define vc vector <char>
int t, start_state; // total number of transition, start state
si accepting_state;
char useless;

void input_DFA(dfa &DFA);
int max_state(dfa &DFA);
string make_regex(int initial, int final, int max, dfa &DFA);
void simplify_regex(string &regex);
void open_right_bracket(string &regex, int pos);
void open_left_bracket(string &regex, int pos);
void open_bracket(string &regex, int pos);
void insert_symbol(string &regex, int position, char symbol);
void remove_symbol(string &regex, int position);

int main(){
    dfa DFA;
    input_DFA(DFA);
    string regex;
    int max = max_state(DFA);
    for(auto &m:accepting_state){
        regex += make_regex(start_state, m, max, DFA);
        regex.push_back('+');
    }
    regex.pop_back();
    string regex1;
    while(regex1 != regex){
        regex1 = regex;
        simplify_regex(regex);
    }
    cout << "regex: " << regex << endl;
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
    cout << "Make sure a>=0, b is a character except e, space and new line and c>=0 ";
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
        accepting_state.insert(a);
        cin >> a;
    }
    cout << "Enter the starting state: ";
    cin >> start_state;
}

string make_regex(int initial, int final, int max, dfa &DFA){
    string str;
    if(max == -1){
        for(auto &m:DFA){
            if((m.first.first == initial) && (m.second == final)){
                str.push_back(m.first.second);
                str.push_back('+');
            }
        }
        if(initial == final) str.push_back('e');
        else if(!str.empty()) str.pop_back();
        cout << "regex(" << initial << ", " << final << ", ";
        cout << max << "): " << endl << str << endl;
        string regex1;
        while(regex1 != str){
            regex1 = str;
            simplify_regex(str);
        }
        cout << str << endl;
        useless = getchar();
        return str;
    }
    string str1, str2, str3, str4;
    str1 = make_regex(initial, final, max - 1, DFA);
    str2 = make_regex(initial, max, max - 1, DFA);
    str3 = make_regex(max, max, max - 1, DFA);
    str4 = make_regex(max, final, max - 1, DFA);
    if(!str1.empty()){
        str += str1;
        str.push_back('+');
    }
    str.push_back('(');
    str += str2;
    str.push_back(')');
    if(!str3.empty()){
        str.push_back('(');
        str += str3;
        str.push_back(')');
        str.push_back('*');
    }
    str.push_back('(');
    str += str4;
    str.push_back(')');
    if((str2.empty()) && str3.empty() && str4.empty()) str = str1;
    cout << "regex(" << initial << ", " << final << ", ";
    cout << max << "): " << endl << str << endl;
    string regex1;
    while(regex1 != str){
        regex1 = str;
        simplify_regex(str);
    }
    cout << str << endl;
    useless = getchar();
    return str;
}

int max_state(dfa &DFA){
    int max = 0;
    for(auto &m:DFA){
        if(m.first.first > max) max = m.first.first;
        if(m.second > max) max = m.second;
    }
    return max;
}

void simplify_regex(string &regex){
    cout << "regex size: " << regex.size() << endl;
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 3){
        if(regex[1] == '+'){
            if(regex[0] == regex[2]){
                remove_symbol(regex, 0);
                remove_symbol(regex, 0);
            }
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 1) return;
    if(regex.size() > 1){ // removes () in the end
        if((regex[regex.size()-2]=='(')&&(regex[regex.size()-1]==')')){
            remove_symbol(regex, regex.size()-1);
            remove_symbol(regex, regex.size()-1);
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 1) return;
    for(int i=0; i<regex.size() - 2; i++){ // (0) becomes 0
        if(regex[i] == '('){
            if(regex[i+2] == ')'){
                remove_symbol(regex, i+2);
                remove_symbol(regex, i);
            }
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 1) return; // ()+ is removed
    for(int i=0; i<regex.size()-2; i++){ // ()* is removed
        if(regex[i] == '('){ // after that () is removed
            if(regex[i+1] == ')'){
                remove_symbol(regex, i);
                remove_symbol(regex, i);
                if(regex[i] == '*') remove_symbol(regex, i);
                else if(regex[i] == '+') remove_symbol(regex, i);
            }
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 1) return; // e* becomes e
    for(int i=0; i<regex.size() - 1; i++){
        if(regex[i] == 'e'){
            if(regex[i+1] == '*'){
                remove_symbol(regex, i+1);
            } 
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar(); // e* has been already handled

    if(regex.size() == 1) return; // e( becomes (
    for(int i=0; i<regex.size() - 1; i++){
        if(regex[i] == 'e'){ // e0 becomes 0 
            if((regex[i+1] != '+') && (regex[i+1] != ')')){
                remove_symbol(regex, i);
            }
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar(); // *e is not possible

    if(regex.size() == 1) return; // )e becomes )
    for(int i=1; i<regex.size(); i++){ 
        if(regex[i] == 'e'){ // 0e becomes 0
            if((regex[i-1] != '+') && (regex[i-1] != '(')){
                remove_symbol(regex, i);
            }
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    // if(regex.size() == 1) return;
    // for(int i=0; i<regex.size() - 2; i++){
    //     if(regex[i] != ')'){ // 0+e becomes e+0
    //         if(regex[i+1] == '+'){ 
    //             if(regex[i+2] == 'e'){
    //                 regex[i+2] = regex[i];
    //                 regex[i] = 'e';
    //             } // ++e, *+e, (+e is not possible
    //         } // e+e becomes e+e
    //     }
    //     if(regex.size() == 1) return;
    // }
    // cout << "simplified regex: " << regex << endl;
    // useless = getchar();

    if(regex.size() == 1) return; // ee becomes e
    for(int i=0; i<regex.size() - 1; i++){
        if(regex[i] == 'e'){ 
            if(regex[i+1] == 'e') remove_symbol(regex, i);
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // +(a+b+c)< becomes +a+b+c<
    int k = regex.size() - 1;
    if(regex[k] == ')'){
        int i = k - 1;
        while(regex[i] != '(') i--;
        if(regex[i-1] == '+'){
            remove_symbol(regex, i);
            regex.pop_back();
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 1) return; // 0(a+b) becomes (0a+0b)
    for(int i=0; i<regex.size() - 1; i++){
        if((regex[i]!='+')&&(regex[i]!='*')&&(regex[i]!=')')&&(regex[i]!='(')){
            if(regex[i+1] == '(') open_right_bracket(regex, i+1);
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 1) return; // (a+b)0 becomes (a0+b0)
    for(int i=0; i<regex.size() - 1; i++){
        if((regex[i+1]!='+')&&(regex[i+1]!='*')&&(regex[i+1]!=')')&&(regex[i+1]!='(')){
            if(regex[i] == ')'){
                if(i+2 == regex.size()) open_left_bracket(regex, i);
                else if(regex[i+2] != '*') open_left_bracket(regex, i);
            }
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() == 1) return; // (a+b)(c+d) becomes (a(c+d)+b(c+d))
    for(int i=0; i<regex.size() - 1; i++){
        if((regex[i] == ')') && (regex[i+1] == '(')){
            open_bracket(regex, i+1);
            return;
        }
        if(regex.size() == 1) return;
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // ((a+b+c)+ becomes (a+b+c+
    for(int i=1; i<regex.size() - 2; i++){ // ((a+b+c)) becomes (a+b+c)
        if(regex[i] == '('){ // +(a+b+c)) becomes +a+b+c)
            if((regex[i-1] == '(') || regex[i-1] == '+'){
                int j = i; // +(a+b+c)+ becomes +a+b+c+
                while(regex[j] != ')') j++;
                if(regex[j] == ')'){
                    if((regex[j+1] == '+') || (regex[j+1] == ')')){
                        remove_symbol(regex, j);
                        remove_symbol(regex, i);
                    }
                }
            }
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // (a+a) becomes (a)
    for(int i=0; i<regex.size() - 2; i++){ // (a+a+ becomes (a+
        if(regex[i+2] == '+'){ // +a+a) become +a)
            if((regex[i] == '(') || (regex[i] == '+')){
                if((regex[i+4] == '+') || (regex[i+4] == ')')){
                    if(regex[i+1] == regex[i+3]){ // +a+a+ becomes +a+
                        remove_symbol(regex, i+3);
                        remove_symbol(regex, i+2);
                    }
                }
            }
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // >a+a+ becomes >a+
    if((regex[1] == '+') && (regex[3] == '+')){
        if(regex[0] == regex[2]){
            remove_symbol(regex, 0);
            remove_symbol(regex, 0);
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // +a+a< becomes +a<
    if((regex[regex.size()-4] == '+')&&(regex[regex.size()-2] == '+')){
        if(regex[regex.size()-3] == regex[regex.size()-1]){
            remove_symbol(regex, regex.size()-1);
            remove_symbol(regex, regex.size()-1);
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // >(a+b+c)+ becomes >a+b+c+
    if(regex[0] == '('){
        int i = 1;
        while(i != ')') i++;
        if(regex[i+1] == '+'){
            remove_symbol(regex, i);
            remove_symbol(regex, 0);
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // +ab+cd+ becomes +cd+ab+
    for(int i=0; i<regex.size(); i++){
        if((regex[i] == '+') || (regex[i] == '(')){
            int first = i; // (ab+cd+ becomes (cd+ab+
            int j = i;
            j++;
            while(j < regex.size()){
                if(regex[j] == '+') break;
                j++;
            }
            if(j == regex.size()) continue;
            int second = j;
            j++;
            while(j < regex.size()){
                if(regex[j] == '+') break;
                j++;
            }
            if(j == regex.size()) continue;
            int third = j;
            int left_bracket_count = 0;
            int right_bracket_count = 0;
            for(j = first+1; j<second; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            left_bracket_count = 0;
            right_bracket_count = 0;
            for(j = second+1; j<third; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            string str1, str2;
            for(j = first+1; j<second; j++){
                str1.push_back(regex[j]);
            }
            for(j = second+1; j<third; j++){
                str2.push_back(regex[j]);
            }
            if(str1 > str2) continue;
            for(j = first+1; j<first+1+str2.size(); j++){
                regex[j] = str2[j-1-first];
            }
            regex[first+1+str2.size()] = '+';
            for(j=first+2+str2.size(); j<first+2+str2.size()+str1.size(); j++){
                regex[j] = str1[j-first-2-str2.size()];
            }
            return;
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // +ab+cd) becomes +cd+ab)
    for(int i=0; i<regex.size(); i++){
        if(regex[i] == ')'){
            int third = i; 
            int j = i;
            j--;
            while(j >= 0){
                if(regex[j] == '+') break;
                j--;
            }
            if(j == -1) continue;
            int second = j;
            j--;
            while(j >= 0){
                if(regex[j] == '+') break;
                j--;
            }
            if(j == -1) continue;
            int first = j;
            int left_bracket_count = 0;
            int right_bracket_count = 0;
            for(j = first+1; j<second; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            left_bracket_count = 0;
            right_bracket_count = 0;
            for(j = second+1; j<third; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            string str1, str2;
            for(j = first+1; j<second; j++){
                str1.push_back(regex[j]);
            }
            for(j = second+1; j<third; j++){
                str2.push_back(regex[j]);
            }
            if(str1 > str2) continue;
            for(j = first+1; j<first+1+str2.size(); j++){
                regex[j] = str2[j-1-first];
            }
            regex[first+1+str2.size()] = '+';
            for(j=first+2+str2.size(); j<first+2+str2.size()+str1.size(); j++){
                regex[j] = str1[j-first-2-str2.size()];
            }
            return;
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // >ab+cd+ becomes >cd+ab+
    for(int i=0; i<regex.size(); i++){
        if(regex[i] == '+'){
            int first = -1;
            int second = i; 
            int j = i;
            j++;
            while(j < regex.size()){
                if(regex[j] == '+') break;
                j++;
            }
            if(j == regex.size()) continue;
            int third = j;
            int left_bracket_count = 0;
            int right_bracket_count = 0;
            for(j = first+1; j<second; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            left_bracket_count = 0;
            right_bracket_count = 0;
            for(j = second+1; j<third; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            string str1, str2;
            for(j = first+1; j<second; j++){
                str1.push_back(regex[j]);
            }
            for(j = second+1; j<third; j++){
                str2.push_back(regex[j]);
            }
            if(str1 > str2) continue;
            for(j = first+1; j<first+1+str2.size(); j++){
                regex[j] = str2[j-1-first];
            }
            regex[first+1+str2.size()] = '+';
            for(j=first+2+str2.size(); j<first+2+str2.size()+str1.size(); j++){
                regex[j] = str1[j-first-2-str2.size()];
            }
            return;
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();

    if(regex.size() < 4) return; // +ab+cd< becomes +cd+ab<
    for(int i=0; i<regex.size(); i++){
        if(regex[i] == '+'){
            int third = regex.size();
            int second = i; 
            int j = i;
            j--;
            while(j >= 0){
                if(regex[j] == '+') break;
                j--;
            }
            if(j == -1) continue;
            int first = j;
            int left_bracket_count = 0;
            int right_bracket_count = 0;
            for(j = first+1; j<second; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            left_bracket_count = 0;
            right_bracket_count = 0;
            for(j = second+1; j<third; j++){
                if(regex[j] == '(') left_bracket_count++;
                if(regex[j] == ')') right_bracket_count++;
            }
            if(left_bracket_count != right_bracket_count) continue;
            string str1, str2;
            for(j = first+1; j<second; j++){
                str1.push_back(regex[j]);
            }
            for(j = second+1; j<third; j++){
                str2.push_back(regex[j]);
            }
            if(str1 > str2) continue;
            for(j = first+1; j<first+1+str2.size(); j++){
                regex[j] = str2[j-1-first];
            }
            regex[first+1+str2.size()] = '+';
            for(j=first+2+str2.size(); j<first+2+str2.size()+str1.size(); j++){
                regex[j] = str1[j-first-2-str2.size()];
            }
            return;
        }
    }
    cout << "simplified regex: " << regex << endl;
    useless = getchar();
}

void open_right_bracket(string &regex, int pos){
    int initial = pos;
    vi plus;
    while(regex[pos] != ')'){
        if(regex[pos] == '+') plus.push_back(pos);
        pos++;
    }
    int final = pos;

    if((final != regex.size() - 1) && (regex[final+1] == '*')) return;
    int size = plus.size();
    size++;
    reverse(plus.begin(), plus.end());
    for(auto &m:plus){
        insert_symbol(regex, m+1, regex[initial-1]);
    }
    insert_symbol(regex, initial+1, regex[initial-1]);
    remove_symbol(regex, initial - 1);
}

void open_left_bracket(string &regex, int pos){
    int final = pos;
    int symbol = regex[final+1];
    vi plus;
    while(regex[pos] != '('){
        if(regex[pos] == '+') plus.push_back(pos);
        pos--;
    }
    int initial = pos;
    int size = plus.size();
    size++;
    for(auto &m:plus){
        insert_symbol(regex, m+1, symbol);
    }
    insert_symbol(regex, initial+1, symbol);
    remove_symbol(regex, final+size+1);
}

void open_bracket(string &regex, int pos){
    vc right;
    int pos1 = pos;
    while(regex[pos1] != ')') pos1++;
    if((pos1 != regex.size()-1)&&(regex[pos1+1] == '*')) return;
    while(regex[pos] != ')'){
        right.push_back(regex[pos]);
        remove_symbol(regex, pos);
    }
    right.push_back(regex[pos]);
    remove_symbol(regex, pos);
    int size2 = right.size();
    int final = --pos;
    vi plus;
    while(regex[pos] != '('){
        if(regex[pos] == '+') plus.push_back(pos);
        pos--;
    }
    int initial = pos;
    int size1 = plus.size();
    stack <char> right1;
    for(auto &m1:right) right1.push(m1);
    for(int i=0; i<size2; i++){
        insert_symbol(regex, final, right1.top());
        right1.pop();
    }
    for(auto &m:plus){
        stack <char> right2;
        for(auto &m1:right) right2.push(m1);
        for(int i=0; i<size2; i++){
            insert_symbol(regex, m, right2.top());
            right2.pop();
        }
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

void remove_symbol(string &regex, int position){
    if(position == regex.size() - 1){
        regex.pop_back();
        return;
    }
    for(int i = position; i < regex.size() - 1; i++){
        regex[i] = regex[i + 1];
    }
    regex[regex.size() - 1] = ' ';
    regex.pop_back();
}
