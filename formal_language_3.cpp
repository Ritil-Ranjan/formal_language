#include "bits/stdc++.h"
using namespace std;
#define ui unsigned int
#define sui set<ui>
#define vui vector<ui>
#define vs vector<string>
#define vt_ vector<term*>
#define u_pt unique_ptr<term>
#define vu_pt vector<u_pt>
#define u_pf unique_ptr<formula>
#define vf_ vector<formula*>
#define s_pl shared_ptr<language>
#define lc list<char>
#define mss map<string, string>
#define lli long long int
#define ulli unsigned lli
#define psui pair<symbol, ui>
#define mspsui map<string, psui>
#define mpsuis map<psui, string>
char useless;

#pragma region set
#define sT set<T>
#define ssT set<sT>
template <typename T, typename U>
bool belongs_to(const U& element, const T& container){
    for(auto i:container) if (i == element) return 1;
    return 0;
}
template <typename T, typename U>
bool subset_of(const U& s1, const T& s2){
    for(auto i:s1) if (!belongs_to(i, s2)) return 0;
    return 1;
}
template <typename T>
ssT power_set(const sT& container){
    ssT result;
    ulli n = container.size();
    n = pow(2, n);
    sT temp;
    result.insert(temp);
    for(ulli i=1; i<n; i++){
        temp.clear();
        ulli j = i;
        auto element = container.begin();
        while(j > 1){
            if(j % 2) temp.insert(*element);
            element++;
            j /= 2;
        }
        temp.insert(*element);
        result.insert(temp);
    }
    return result;
}
template <typename T>
sT set_difference(const sT& s1, const sT& s2){
    sT result = s1;
    for(auto &i:s2) result.erase(i);
    return result;
}
template <typename T>
sT set_union(const sT& s1, const sT& s2){
    sT result = s1;
    for(auto &i:s2) s1.insert(i);
    return result;
}
template <typename T>
ssT interlying_sets(const sT& s1, const sT& s2){
    ssT result = power_set(set_difference(s2, s1));
    for(auto &i:result) i = set_union(i, s1);
    return result;
}
template <typename T>
ssT maximal_proper_subsets(const sT& s1){
    ssT result;
    sT temp = s1;
    for(auto &i:s1){
        temp.erase(i);
        result.insert(temp);
        temp.insert(i);
    }
    return result;
}
#pragma endregion

string sub(const ui& num){
    string answer;
    string str = to_string(num);
    cout << str;
    vs subs = {"₀", "₁", "₂", "₃", "₄", "₅", "₆", "₇", "₈", "₉"};
    for(auto& ch:str) answer += subs[ch - '0'];
    return answer;
}
enum te {c, v, f};
vs split_string_by_space(const string& input_str){
    // 1. Initialize the vector to store the words (tokens).
    vs words;
    
    // 2. Create a stringstream from the input string.
    // stringstream allows treating the string as an input stream (like cin).
    stringstream ss(input_str);
    
    // 3. Declare a variable to hold the current word being extracted.
    string word;
    
    // 4. Use the extraction operator (>>) to read words.
    // The extraction operator automatically stops at whitespace (space, tab, newline)
    // and skips any leading whitespace.
    while(ss >> word) words.push_back(word);
    return words;
}
enum symbol{constant, var, func, rel, special, ter, formula};
ui to_num(const string& str){
    ui answer = 0;
    for(ui i=str.size(); i>0; --i) answer = answer * 10 + str[i-1];
    return answer;
}

class term;
class formula;
class language{
    public:
    vui f_arity;
    vui r_arity;
    mspsui symbol_map;//map from user made abbreviations to pair<symbol, index>
    mpsuis reverse_symbol_map;
    language(const vui& f_arity = {}, const vui& r_arity = {}): f_arity(f_arity), r_arity(r_arity){
        for(ui i=0; i<f_arity.size(); ++i){
            symbol_map["f" + to_string(i)] = {func, i};
            reverse_symbol_map[{func, i}] = "f" + to_string(i);
        }
        for(ui i=0; i<r_arity.size(); ++i){
            symbol_map["r" + to_string(i)] = {rel, i};
            reverse_symbol_map[{rel, i}] = "r" + to_string(i);
        }
    }
    friend ostream& operator<<(ostream& os, const language& obj){
        for(ui i=0; i<obj.f_arity.size(); ++i) os << "f" << sub(i) << "(" << obj.f_arity[i] << ") ";
        os << endl;
        for(ui i=0; i<obj.r_arity.size(); ++i) os << "r" << sub(i) << "(" << obj.r_arity[i] << ") ";
        os << endl;
        return os;
    }
    void abbreviations() const{
        for(auto& [str, p]:symbol_map){
            switch(p.first){
                case constant:{
                    cout << "c";
                    break;
                }
                case var:{
                    cout << "v";
                    break;
                }
                case func:{
                    cout << "(" << f_arity[p.second] << ") fun";
                    break;
                }
                case rel:{
                    cout << "(" << r_arity[p.second] << ") r";
                    break;
                }
                case ter:{
                    cout << "t";
                    break;
                }
                case formula:{
                    cout << "form";
                    break;
                }
            }
            cout << sub(p.second) << ": " << str << endl;
        }
        cout << endl;
    }
};

class term{
    const s_pl L;
    public:
    te type;
    ui index;
    vu_pt op;
    term(const s_pl& L, const te& type = c, const ui& index = 0, const vt_& operands = {}):
    L(L), type(type), index(index), op(){
        for(auto& T:operands) op.push_back(u_pt(T));
        if(!L){
            cerr << "term::term 1";
            exit(1);
        }
        if(type == f && index >= L->f_arity.size()){
            cerr << "term::term 2";
            exit(1);
        }
        if(type == f && operands.size() != L->f_arity[index]){
            cerr << "term::term 3";
            exit(1);
        }
    }
    friend ostream& operator<<(ostream& os, const term& obj){
        switch(obj.type){
            case v:{
                os << "v" << sub(obj.index);
                return os;
            }
            case c:{
                os << "c" << sub(obj.index);
                return os;
            }
            case f:{
                os << "f";
                sub(obj.index);
                for(auto& Term:obj.op) os << *Term;
                return os;
            }
        }
    }
    
    sui free() const{
        switch(type){
            case c: return {};
            case v: return {index};
            case f:{
                sui answer;
                for(auto& Term:op){
                    if(!Term){
                        cerr << "term::free 1";
                        exit(1);
                    }
                    for(auto& i:Term->free()) answer.insert(i);
                }
                return answer;
            }
        }
        return {};
    }
    void valid() const{
        if(!L){
            cerr << "term::valid 1";
            exit(1);
        }
        switch(type){
            case v:
            case c:{
                if(!op.empty()){
                    cerr << "term::valid 2";
                    exit(1);
                }
            }
            case f:{
                if(index >= L->f_arity.size()){
                    cerr << "term::valid 3";
                    exit(1); 
                }
                if(op.size() != L->f_arity[index]){
                    cerr << "term::valid 4";
                    exit(1);
                }
                for(auto& Term:op){
                    if(!Term){
                        cerr << "term::valid 5";
                        exit(1);
                    }
                    Term->valid();
                }
            }
        }
    }
    term* copy() const{
        if(type == c || type == v){
            return new term(L, type, index);
        }
        vt_ new_op;
        for(auto& Term:op) new_op.push_back(Term->copy());
        return new term(L, f, index, new_op);
    }
    term* substitute(const ui& v_index, const term& T) const{
        switch(type){
            case v:{
                cout << endl << "type anything";
                useless = getchar();
                if(v_index == index) return T.copy();//CHECK FOR ERROR
            }
            case c: return new term(L, type, index);
            case f:{
                vt_ new_op;
                for(auto& Term:op){
                    if(!Term){
                        cerr << "term::substitute 1";
                        exit(1); 
                    }
                    new_op.push_back(Term->substitute(v_index, T));
                }
                return new term(L, f, index, new_op);
            }
        }
        return nullptr;
    }
    void in_place(const ui& old, const ui& New){
        if(type == v && index == old) index = New;
        if(type == f) for(auto& Term:op){
            if(!Term){
                cerr << "term::in_place 1";
                exit(1);
            }
            Term->in_place(old, New);
        }
    }
    ui unused() const{
        if(type == c) return 0;
        if(type == v) return 1 + index;
        ui answer = 0;
        for(auto& Term:op){
            if(!Term){
                cerr << "term::unused 1";
                exit(1);
            }   
            answer = max(answer, Term->unused());
        }
        return answer;
    }
};

term* parse(const s_pl L, const string& str, ui& curr){// Redundant
    ui size = str.size();
    if(curr >= size){
        cerr << "parse 1";
        exit(1);
    }
    while(str[curr] == ' '){
        ++curr;
        if(curr >= size){
            cerr << "parse 2";
            exit(1);
        }
    }
    te type;
    switch(str[curr]){
        case 'c':{
            type = c;
            break;
        }
        case 'v':{
            type = v;
            break;
        }
        case 'f':{
            type = f;
            break;
        }
        default:{
            cerr << "parse 3";
            exit(1);
        }
    }
    ++curr;
    if(curr >= size){
        cerr << "parse 4";
        exit(1);
    }
    while(str[curr] == ' '){
        ++curr;
        if(curr >= size){
            cerr << "parse 5";
            exit(1);
        }
    }
    ui index = str[curr];
    ++curr;
    if(type == v) return new term(L, v, index);
    if(type == c) return new term(L, c, index);
    if(type == f){
        if(index >= L->f_arity.size()){
            cerr << "parse 6";
            exit(1);
        }
        vt_ op;
        for(ui i=0; i<L->f_arity[index]; ++i){
            term* T = parse(L, str, curr);
            op.push_back(T);
        }
        return new term(L, f, index, op);
    }
    cerr << "parse 7";
    exit(1);
}
term* parse2(const s_pl L, const vs& seq, ui& curr, const ui& size){
    if(curr >= size){
        cerr << "parse2 1";
        exit(1);
    }
    te type;
    switch(seq[curr][0]){
        case 'c':{
            type = c;
            break;
        }
        case 'v':{
            type = v;
            break;
        }
        case 'f':{
            type = f;
            break;
        }
        default:{
            cerr << "parse2 2";
            exit(1);
        }
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(type == v) return new term(L, v, index);
    if(type == c) return new term(L, c, index);
    if(type == f){
        if(index >= L->f_arity.size()){
            cerr << "parse2 3";
            exit(1);
        }
        vt_ op;
        for(ui i=0; i<L->f_arity[index]; ++i){
            term* T = parse2(L, seq, curr, size);
            op.push_back(T);
        }
        return new term(L, f, index, op);
    }
    cerr << "parse2 4";
    exit(1);
    return nullptr;
}
term* parse2(const s_pl L, const string& str){
    vs seq = split_string_by_space(str);
    for(auto& str1:seq) str1 = L->symbol_map[str1];
    ui curr = 0;
    term* answer = parse2(L, seq, curr, seq.size());
    if(curr != seq.size()) cerr << "Warning! unnecessarily long string" << endl;
    return answer;
}

class formula{
    const s_pl L;
    public:
    vu_pt op;
    ui index;
    u_pf left;// nullptr in case of ∀
    u_pf right;// nullptr in case of ¬
    formula(const s_pl L, const vt_& op = {}, const ui& index = 0): L(L), index(index), left(nullptr), right(nullptr), op(){
        for(auto& T:op) this->op.push_back(u_pt(T));
        if(!L){
            cerr << "formula::formula 1";
            exit(1);
        }
        if(index >= L->r_arity.size()){
            cerr << "formula::formula 2";
            exit(1);
        }
        if(op.size() != L->r_arity[index]){
            cerr << "formula::formula 3";
            exit(1);
        }
        for(auto& Term:op){
            if(!Term){
                cerr << "formula::formula 4";
                exit(1);
            }
        }
    }
    formula(const s_pl L, formula* right = nullptr, const ui& index = 0, formula* left = nullptr):
    L(L), op(), index(index), left(left), right(right){
        if(!L){
            cerr << "formula::formula 5";
            exit(1);
        }
    }

    friend ostream& operator<<(ostream& os, const formula& obj){
        if(!obj.right){
            if(obj.left) os << "\u00AC" << *obj.right;
            else{
                os << "R";
                sub(obj.index);
                for(auto& Term:obj.op){
                    if(!Term){
                        cerr << "formula::<< 1";
                        exit(1);
                    }
                    os << *Term;
                }
            }
            return os;
        }
        if(!obj.left){
            os << "\u2200v";
            sub(obj.index);
            os << *obj.right;
            return os;
        }
        os << "\u2228" << *obj.left << *obj.right;
        return os;
    }
    sui free() const{
        sui answer;
        for(auto& Term:op){
            if(!Term){
                cerr << "formula::<< 1";
                exit(1);
            }
            for(auto& i:Term->free()) answer.insert(i);
        }
        if(left) for(auto& i:left->free()) answer.insert(i);
        if(right) for(auto& i:right->free()) answer.insert(i);
        if(!left && right && belongs_to(index, answer)) answer.erase(index);
        return answer;
    }
    sui scoped() const{
        sui answer;
        if(left) for(auto& i:left->free()) answer.insert(i);
        if(right) for(auto& i:right->free()) answer.insert(i);
        if(!left && right) answer.insert(index);
        return answer;
    }
    void valid() const{
        if(!L){
            cerr << "formula::valid 1";
            exit(1);
        }
        if(!op.empty()){
            if(left || right){
                cerr << "formula::valid 2";
                exit(1);
            }
            if(index >= L->r_arity.size()){
                cerr << "formula::valid 3";
                exit(1);
            }
            if(op.size() != L->r_arity[index]){
                cerr << "formula::valid 4";
                exit(1);
            }
            return;
        }
        if(!left && !right){
            cerr << "formula::valid 5";
            exit(1);
        }
    }    
    void in_place(const ui& old, const ui& New){
        if(left){
            left->in_place(old, New);
            if(right) right->in_place(old, New);
            return;
        }
        if(right && index != old) right->in_place(old, New);
        if(!right) for(auto& Term:op){
            if(!Term){
                cerr << "formula::in_place 1";
                exit(1);
            }
            Term->in_place(old, New);
        }
    }
    formula* copy() const{
        if(left){
            formula* new_left = left->copy();
            if(right){
                formula* new_right = right->copy();
                return new formula(L, new_right, index, new_left);
            }
            return new formula(L, nullptr, index, new_left);
        }
        if(right){
            formula* new_right = right->copy();
            return new formula(L, new_right, index);
        }
        vt_ new_op;
        for(auto& Term:op) new_op.push_back(Term->copy());
        return new formula(L, new_op, index);
    }
    formula* substitute(const ui& old, const term& T) const{
        if(left){
            formula* new_left = left->substitute(old, T);
            if(right){
                formula* new_right = right->substitute(old, T);
                return new formula(L, new_right, index, new_left);
            }
            return new formula(L, nullptr, index, new_left);
        }
        if(right){
            if(index == old) return copy();
            formula* new_right = right->substitute(old, T);
            return new formula(L, new_right, index);
        }
        vt_ new_op;
        for(auto& Term:op){
            if(!Term){
                cerr << "formula::substitute 1";
                exit(1);
            }
            new_op.push_back(Term->substitute(old, T));
        }
        return new formula(L, new_op, index);
    }
    void change_scope(const ui& old, const ui& New){
        if(left){
            left->change_scope(old, New);
            if(right) right->change_scope(old, New);
        }
        if(right){
            if(index == old){
                index = New;
                right->in_place(old, New);
            }else right->change_scope(old, New);
        }
    }
};

int main(){
    vui f_arity = {1, 2};// Successor, addition
    vui r_arity = {2};// order
    language* L = new language(f_arity, r_arity);
    string input = "Hello";
    while(input != "exit"){
        cout << "ct, cf, st, sf, rt, rf, exit";
        cin >> input;
    }
    return 0;
}