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
#define vf vector<formula>
#define vf_ vector<formula*>
#define s_pl shared_ptr<language>
#define lc list<char>
#define mss map<string, string>
#define lli long long int
#define ulli unsigned lli
#define pst pair<string, term>
#define psf pair<string, formula>
#define mspst map<string, pst>
#define mspsf map<string, psf>
#define psu_pt pair<string, u_pt>
#define psu_pf pair<string, u_pf>
#define mspsu_pt map<string, psu_pt>
#define mspsu_pf map<string, psu_pf>
#define u_pp unique_ptr<prop>
#define vb vector<bool>
#define vvb vector<vb>
#define muib map<ui, bool>
#define u_mf_p_ unordered_map<formula*, prop*>
#define u_mp_f_ unordered_map<prop*, formula*>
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
ui to_num(const string& str){
    ui answer = 0;
    for(ui i=str.size(); i>0; --i){
        if(str[i-1] < '0' || str[i-1] > '9'){
            cerr << "to_num 1";
            exit(1);
        }
        answer = answer * 10 + (str[i-1] - '0');
    }
    return answer;
}
vvb pow_2_n(const ui& n){
    // if(n < 0 || n > 20){
    //     // Limit n to a reasonable number to prevent excessive memory usage (2^20 is about 1 million)
    //     std::cerr << "Error: Size n must be between 0 and 20." << std::endl;
    //     return {};
    // }

    // Calculate the total number of combinations: 2^n
    // Using 1ULL (Unsigned Long Long) ensures the calculation doesn't overflow a standard int.
    ulli num_combinations = 1ULL << n;

    // The result will store all the generated vectors
    vvb result;
    result.reserve(num_combinations); // Reserve memory for efficiency

    // Iterate through every integer from 0 up to (2^n - 1)
    for(ulli i=0; i<num_combinations; ++i){
        // Create a new vector<bool> for the current combination
        vb current_vector(n);
        
        // Iterate through the bits of the current number (i)
        for(ui j=0; j<n; ++j){
            // Check the j-th bit of the integer i:
            // 1. Shift the number 'i' right by 'j' positions.
            // 2. AND the result with 1. If the result is 1, the bit was set (true).
            bool bit_value = (i >> j) & 1;
            
            // Note: We assign the bits in reverse order (least significant bit is at index 0).
            current_vector[j] = bit_value;
        }
        result.push_back(current_vector);
    }
    return result;
}

class term;
class formula;
class prop;
class language{
    public:
    vui f_arity;
    vui r_arity;
    mspsu_pt term_map;
    mspsu_pf formula_map;
    mspsu_pt term_fancy;
    mspsu_pf formula_fancy;
    vf axioms;
    language(const vui& f_arity = {}, const vui& r_arity = {}): f_arity(f_arity), r_arity(r_arity){
        // for(ui i=0; i<f_arity.size(); ++i){
        //     symbol_map["f" + to_string(i)] = "f" + to_string(i);
        //     reverse_symbol_map["f" + to_string(i)] = "f" + to_string(i);
        // }
        // for(ui i=0; i<r_arity.size(); ++i){
        //     symbol_map["r" + to_string(i)] = "r" + to_string(i);
        //     reverse_symbol_map["r" + to_string(i)] = "r" + to_string(i);
        // }
    }
    friend ostream& operator<<(ostream& os, const language& obj){
        for(ui i=0; i<obj.f_arity.size(); ++i) os << "f" << sub(i) << "(" << obj.f_arity[i] << ") ";
        os << endl;
        for(ui i=0; i<obj.r_arity.size(); ++i) os << "r" << sub(i) << "(" << obj.r_arity[i] << ") ";
        os << endl;
        return os;
    }
};

class term{
    const s_pl L;
    public:
    te type;
    ui index;
    vu_pt op;
    term(const s_pl& L, const te& type = c, const ui& index = 0, vu_pt operands = {}):
    L(L), type(type), index(index), op(std::move(operands)){
        if(!L){
            cerr << "term::term 1";
            exit(1);
        }
        if(type == f && index >= L->f_arity.size()){
            cerr << "term::term 2";
            exit(1);
        }
        if(type == f && op.size() != L->f_arity[index]){
            cerr << "term::term 3";
            exit(1);
        }
    }
    bool operator==(const term& t1) const{
        if(type != t1.type) return false;
        if(index != t1.index) return false;
        if(op.size() != t1.op.size()) return false;
        auto it = op.begin();
        auto it1 = t1.op.begin();
        while(it != op.end()){
            if(!*it){
                cerr << "term::== 1";
                exit(1);
            }
            if(!*it1){
                cerr << "term::== 2";
                exit(1);
            }
            if(**it != **it1) return false;
            ++it;
            ++it1;
        }
        return true;
    }
    explicit operator string() const{
        string answer;
        switch(type){
            case v: return "v" + sub(index) + " ";
            case c: return "c" + sub(index) + " ";
            case f:{
                answer = "f" + sub(index) + " ";
                for(auto& Term:op){
                    if(!Term){
                        cerr << "term::string() 1";
                        exit(1);
                    }   
                    answer += string(*Term);
                }
            }
        }
        // cout << answer << endl;
        return answer;
    }
    friend ostream& operator<<(ostream& os, const term& obj){
        os << string(obj);
        return os;
    }
    string fancy() const{
        string answer;
        switch(type){
            case v: return "v" + sub(index) + " ";
            case c: return "c" + sub(index) + " ";
            case f:{
                for(auto& Term:op){
                    if(!Term){
                        cerr << "term::fancy() 1";
                        exit(1);
                    }
                }
                if(op.size() == 2) return "(" + op[0]->fancy() + "f"
                + sub(index) + op[1]->fancy() + ")";
                answer = "f" + sub(index) + "(";
                for(auto& Term:op) answer += (string(*Term) + ",");
            }
        }
        return answer + ")";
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
        vu_pt new_op;
        for(auto& Term:op) new_op.push_back(u_pt(Term->copy()));
        return new term(L, f, index, std::move(new_op));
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
                vu_pt new_op;
                for(auto& Term:op){
                    if(!Term){
                        cerr << "term::substitute 1";
                        exit(1); 
                    }
                    new_op.push_back(u_pt(Term->substitute(v_index, T)));
                }
                return new term(L, f, index, std::move(new_op));
            }
        }
        return nullptr;
    }
    void change_free(const ui& old, const ui& New){
        if(type == v && index == old) index = New;
        if(type == f) for(auto& Term:op){
            if(!Term){
                cerr << "term::change_free 1";
                exit(1);
            }
            Term->change_free(old, New);
        }
    }
    ui unused1() const{// larger
        if(type == c) return 0;
        if(type == v) return 1 + index;
        ui answer = 0;
        for(auto& Term:op){
            if(!Term){
                cerr << "term::unused 1";
                exit(1);
            }   
            answer = max(answer, Term->unused1());
        }
        return answer;
    }
    ui unused2() const{// smaller
        ui answer = 0;
        auto temp = free();
        while(belongs_to(answer, temp)) ++answer;
        return answer;
    }
};

class prop{
    bool truth(const muib& temp) const{
        if(left){
            if(right) return left->truth(temp) || right->truth(temp);
            return !left->truth(temp);
        }
        if(temp.find(index) == temp.end()){
            cerr << "prop::truth 1";
            exit(1);
        }
        return temp.at(index);
    }
    bool truth(const vb& assignment) const{
        muib temp;
        ui curr = 0;
        for(auto& i:indices()){
            temp[i] = assignment[curr];
            ++curr;
        }
        return truth(temp);
    }
    public:
    ui index;
    u_pp left;
    u_pp right;
    prop(const ui& index = 0): index(index){}
    prop(u_pp left1, u_pp right1 = nullptr): index(0), left(std::move(left1)), right(std::move(right1)){}
    bool operator==(const prop& P1) const{
        if(left){
            if(!P1.left) return false;
            if(*left != *P1.left) return false;
            if(right){
                if(!P1.right) return false;
                if(*right != *P1.right) return false;
                return true;
            }
            return true;
        }
        return index == P1.index;
    }
    friend ostream& operator<<(ostream& os, const prop& obj){
        if(obj.left){
            if(obj.right){
                os << "(" << *obj.left << "\u2228" << *obj.right << ")";
                return os;
            }
            os << "\u00AC" << *obj.left;
            return os;
        }
        os << "P" << sub(obj.index);
        return os;
    }
    sui indices() const{
        if(left){
            sui answer = left->indices();
            if(right) for(auto& i:right->indices()) answer.insert(i);
            return answer;
        }
        return {index};
    }
    void valid() const{
        if(left && index){
            cerr << "prop::valid 1";
            exit(1);
        }
        if(right && !left){
            cerr << "prop::valid 2";
            exit(1);
        }
    }
    bool truth() const{
        ui size = indices().size();
        vvb assignments = pow_2_n(size);
        for(auto& assignment:assignments) if(!truth(assignment)) return false;
        return true;
    }
};

class formula{
    const s_pl L;
    public:
    vu_pt op;
    ui index;
    u_pf left;// nullptr in case of ∀
    u_pf right;// nullptr in case of ¬
    formula(const s_pl L, vu_pt operands = {}, const ui& index = 0):
    L(L), index(index), left(nullptr), right(nullptr), op(std::move(operands)){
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
    formula(const s_pl L, u_pf right1 = nullptr, const ui& index = 0, u_pf left1 = nullptr):
    L(L), op(), index(index), left(std::move(left1)), right(std::move(right1)){
        if(!L){
            cerr << "formula::formula 5";
            exit(1);
        }

    }
    bool operator==(const formula& F1) const{
        if(left){
            if(!F1.left) return false;
            if(*left != *F1.left) return false;
            if(right){
                if(!F1.right) return false;
                if(*right != *F1.right) return false;
                return true;
            }
            return true;
        }
        if(index != F1.index) return false;
        if(right){
            if(!F1.right) return false;
            if(*right != *F1.right) return false;
            return true;
        }
        if(op.size() != F1.op.size()) return false;
        auto it = op.begin();
        auto it1 = F1.op.begin();
        while(it != op.end()){
            if(!*it){
                cerr << "formula::== 1";
                exit(1);
            }
            if(!*it1){
                cerr << "formula::== 2";
                exit(1);
            }
            if(**it != **it1) return false;
            ++it;
            ++it1;
        }
        return true;
    }
    explicit operator string() const{
        if(!right){
            if(left) return "\u00AC" + string(*left);
            else{
                string answer = "R" + sub(index) + " ";
                for(auto& Term:op){
                    if(!Term){
                        cerr << "formula::string 1";
                        exit(1);
                    }
                    answer += string(*Term);
                }
                return answer;
            }
        }
        if(!left) return "\u2200v" + sub(index) + string(*right);
        return "\u2228" + string(*left) + string(*right);
    }
    friend ostream& operator<<(ostream& os, const formula& obj){
        os << string(obj);
        return os;
    }
    string fancy() const{
        if(!right){
            if(left) return "\u00AC" + left->fancy();
            else{
                if(op.size() == 2){
                    if(!op[0] || !op[1]){
                        cerr << "formula::string 1";
                        exit(1);
                    }
                    string symbol = index ? "R" + sub(index) : "=";
                    return "(" + op[0]->fancy() + symbol + op[1]->fancy() + ")";
                }
                string answer = "R" + sub(index) + "(";
                for(auto& Term:op){
                    if(!Term){
                        cerr << "formula::string 2";
                        exit(1);
                    }
                    answer += (string(*Term) + ",");
                }
                return answer + ")";
            }
        }
        if(!left) return "\u2200v" + sub(index) + "(" + right->fancy() + ")";
        return "(" + left->fancy() + "\u2228" + right->fancy() + ")";
    }
    ui unused1(ui answer = 0) const{
        if(left) answer = max(answer, left->unused1());
        if(right) answer = max(answer, right->unused1());
        if(!left && right) answer = max(answer, index + 1);
        for(auto& Term:op){
            if(!Term){
                cerr << "formula::unused 1";
                exit(1);
            }
            answer = max(answer, Term->unused1());
        }
        return answer;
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
    sui bounded() const{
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
    void change_free(const ui& old, const ui& New){
        if(left){
            left->change_free(old, New);
            if(right) right->change_free(old, New);
            return;
        }
        if(right && index != old && index != New) right->change_free(old, New);
        if(!right) for(auto& Term:op){
            if(!Term){
                cerr << "formula::change_free 1";
                exit(1);
            }
            Term->change_free(old, New);
        }
    }
    void change_bounded(const ui& old, const ui& New){
        if(left){
            left->change_bounded(old, New);
            if(right) right->change_bounded(old, New);
        }
        if(right){
            if(index == old){
                if(belongs_to(New, free())){// If New is free variable then making old to New will lose truth.
                    cerr << "formula::change_bounded 1";
                    exit(1);
                }
                index = New;
                right->change_free(old, New);
            }else right->change_bounded(old, New);
        }
    }
    formula* copy() const{
        if(left){
            formula* new_left = left->copy();
            if(right){
                formula* new_right = right->copy();
                return new formula(L, u_pf(new_right), index, u_pf(new_left));
            }
            return new formula(L, nullptr, index, u_pf(new_left));
        }
        if(right){
            formula* new_right = right->copy();
            return new formula(L, u_pf(new_right), index);
        }
        vu_pt new_op;
        for(auto& Term:op) new_op.push_back(u_pt(Term->copy()));
        return new formula(L, std::move(new_op), index);
    }
    formula* substitute(const ui& old, const term& T) const{
        if(left){
            formula* new_left = left->substitute(old, T);
            if(right){
                formula* new_right = right->substitute(old, T);
                return new formula(L, u_pf(new_right), index, u_pf(new_left));
            }
            return new formula(L, nullptr, index, u_pf(new_left));
        }
        if(right){
            if(index == old) return copy();
            formula* new_right = right->substitute(old, T);
            return new formula(L, u_pf(new_right), index);
        }
        vu_pt new_op;
        for(auto& Term:op){
            if(!Term){
                cerr << "formula::substitute 1";
                exit(1);
            }
            new_op.push_back(u_pt(Term->substitute(old, T)));
        }
        return new formula(L, std::move(new_op), index);
    }
    bool substitutable(const ui& old, const term& T) const{//CHECK ONCE
        if(left){
            if(!left->substitutable(old, T)) return false;
            if(right) return right->substitutable(old, T);
        }
        if(!right) return true;
        if(!belongs_to(old, free())) return true;
        if(belongs_to(index, T.free())) return false;
        return right->substitutable(old, T);
    }
    void normalize(){// remove nested scoping of same variable
        if(left) left->normalize();
        if(right) right->normalize();
        if(!left || !right) return;
        // auto free_left = left->free();
        // auto free_right = right->free();
        // auto bounded_left = left->bounded();
        // auto bounded_right = right->bounded();
        // auto total_left = set_union(free_left, bounded_left);
        // auto total_right = set_union(free_right, bounded_right);
        // ui curr = 0;
        // for(auto& x:bounded_left) if(belongs_to(x, free_right)){
        //     while(belongs_to(curr, total_left)) ++curr;
        //     left->change_bounded(x, curr);
        //     ++curr;
        //     cerr << x << " changed to " << curr << endl;
        // }
        // curr = 0;
        // bounded_left = left->bounded();
        // for(auto& x:bounded_right) if(belongs_to(x, free_left) || belongs_to(x, bounded_left)){
        //     while(belongs_to(curr, total_right)) ++curr;
        //     right->change_bounded(x, curr);
        //     ++curr;
        //     cerr << x << " changed to " << curr << endl;
        // }
        auto temp = free();
        ui curr = 0;
        for(auto& x:bounded()) if(belongs_to(x, temp)){
            while(belongs_to(curr, temp)) ++curr;
            change_bounded(x, curr);
            ++curr;
        }
        // for(auto& i:right->bounded()) temp.insert(i);
        // for(auto& x:left->bounded()) if(belongs_to(x, temp)){
        //     while(belongs_to(curr, temp)) ++curr;
        //     left->change_bounded(x, curr);
        //     ++curr;
        // }
    }
    prop* form(u_mf_p_& f_to_p, u_mp_f_& p_to_f, ui& size){// initially size = 0 and both maps are empty
        if(left){
            prop* left_p = left->form(f_to_p, p_to_f, size);
            if(right){
                prop* right_p = right->form(f_to_p, p_to_f, size);
                return new prop(u_pp(left_p), u_pp(right_p));
            }
            return new prop(u_pp(left_p));
        }
        if(f_to_p.find(this) != f_to_p.end()) return f_to_p[this];
        f_to_p[this] = new prop(size);
        p_to_f[f_to_p[this]] = this;
        ++size;
        return f_to_p[this];
    }
};

term* parse(const s_pl& L, const string& str, ui& curr){// Redundant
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
        vu_pt op;
        for(ui i=0; i<L->f_arity[index]; ++i){
            term* T = parse(L, str, curr);
            op.push_back(u_pt(T));
        }
        return new term(L, f, index, std::move(op));
    }
    cerr << "parse 7";
    exit(1);
}
term* parse_t(const s_pl& L, const vs& seq, ui& curr, const ui& size){
    if(curr >= size){
        cerr << "parse_t 1";
        exit(1);
    }
    if(L->term_map.find(seq[curr]) != L->term_map.end()){
        ++curr;
        return L->term_map[seq[curr - 1]].second->copy();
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
            cerr << "uknown symbol" << seq[curr];
            exit(1);
        }
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(type == v) return new term(L, v, index);
    if(type == c) return new term(L, c, index);
    // cout << seq[curr] << " " << index << " " << L->f_arity.size() << endl;
    if(index >= L->f_arity.size()){
        cerr << "parse_t 2";
        exit(1);
    }
    vu_pt op;
    for(ui i=0; i<L->f_arity[index]; ++i){
        term* T = parse_t(L, seq, curr, size);
        op.push_back(u_pt(T));
    }
    return new term(L, f, index, std::move(op));
}
term* parse_t(const s_pl& L, const string& str){
    vs seq = split_string_by_space(str);
    ui curr = 0;
    term* answer = parse_t(L, seq, curr, seq.size());
    if(curr != seq.size()) cerr << "Warning! unnecessarily long string" << endl;
    return answer;
}
formula* parse_f(const s_pl& L, const vs& seq, ui& curr, const ui& size){
    if(curr >= size){
        cerr << "parse_f 1";
        exit(1);
    }
    if(L->formula_map.find(seq[curr]) != L->formula_map.end()){
        ++curr;
        return L->formula_map[seq[curr - 1]].second->copy();
    }
    if(seq[curr] == "\u00AC"){// NOT
        ++curr;
        formula* left = parse_f(L, seq, curr, size);
        return new formula(L, u_pf(left), 0, nullptr);
    }
    if(seq[curr] == "\u2200"){// FOR ALL
        ++curr;
        if(curr >= size || seq[curr][0] != 'v'){
            cerr << "parse_f 2";
            exit(1);
        }
        ui index = to_num(seq[curr].substr(1));
        ++curr;
        formula* right = parse_f(L, seq, curr, size);
        return new formula(L, u_pf(right), index);
    }
    if(seq[curr] == "\u2228"){// OR
        ++curr;
        formula* left = parse_f(L, seq, curr, size);
        formula* right = parse_f(L, seq, curr, size);
        return new formula(L, u_pf(right), 0, u_pf(left));
    }
    if(seq[curr][0] != 'R'){
        cerr << "parse_f 3";
        exit(1);
    }
    ui index = to_num(seq[curr].substr(1));
    // cout << "index " << index << endl;
    ++curr;
    if(index >= L->r_arity.size()){
        cerr << "parse_f 4";
        exit(1);
    }
    vu_pt op;
    for(ui i=0; i<L->r_arity[index]; ++i){
        term* T = parse_t(L, seq, curr, size);
        op.push_back(u_pt(T));
    }
    // for(auto& Term:op) cout << *Term << endl;
    return new formula(L, std::move(op), index);
}
formula* parse_f(const s_pl& L, const string& str){
    vs seq = split_string_by_space(str);
    ui curr = 0;
    // for(auto& str:seq) cout << str << " ";
    formula* answer = parse_f(L, seq, curr, seq.size());
    if(curr != seq.size()) cerr << "Warning! unnecessarily long string" << endl;
    return answer;
}

void show_term(s_pl L, ofstream* coutt){
    if(coutt){
        for(auto& [str, p]:L->term_map) *coutt << str << ":" << p.first << " : " << *p.second << endl;
        *coutt << endl;
        coutt->close();
        coutt->open("terms.txt", ios::app);
    }else{
        for(auto& [str, p]:L->term_map) cout << str << ":" << p.first << " : " << *p.second << endl;
        cout << endl;
    }
}
void show_formula(s_pl L, ofstream* coutf){
    if(coutf){
        for(auto& [str, p]:L->formula_map) *coutf << str << ":" << p.first << " : " << *p.second << endl;
        *coutf << endl;
        coutf->close();
        coutf->open("formulae.txt", ios::app);
    }else{
        for(auto& [str, p]:L->formula_map) cout << str << ":" << p.first << " : " << *p.second << endl;
        cout << endl;
    }
}
void rename_term(s_pl L, ofstream& coutt){
    string old, New;
    cin >> old >> New;
    if(New.empty()){
        cerr << "rename_term 1";
        exit(1);
    }
    if(New[0] == ' '){
        cerr << "rename_term 2";
        exit(1);
    }
    if(L->term_map.find(New) != L->term_map.end()){
        cerr << "rename_term 3";
        exit(1);
    }
    if(L->term_map.find(old) == L->term_map.end()){
        cerr << "rename_term 4";
        exit(1);
    }
    L->term_map[New] = {L->term_map[old].first, u_pt(L->term_map[old].second->copy())};
    L->term_map.erase(old);
    coutt.close();
    coutt.open("terms.txt");
    show_term(L, &coutt);
}
void rename_formula(s_pl L, ofstream& coutf){
    string old, New;
    cin >> old >> New;
    if(L->formula_map.find(old) == L->formula_map.end()){
        cerr << "rename_formula 1";
        exit(1);
    }
    if(New.empty()){
        cerr << "rename_formula 1";
        exit(1);
    }
    if(New[0] == ' '){
        cerr << "rename_formula 2";
        exit(1);
    }
    if(L->formula_map.find(New) != L->formula_map.end()){
        cerr << "rename_formula 3";
        exit(1);
    }
    L->formula_map[New] = {L->formula_map[old].first, u_pf(L->formula_map[old].second->copy())};
    L->formula_map.erase(old);
    coutf.close();
    coutf.open("formulae.txt");
    show_formula(L, &coutf);
}
void create_term(s_pl L, ofstream& coutt){
    string name, str;
    cin >> name;
    if(name.empty()){
        cerr << "create_term 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << "create_term 2";
        exit(1);
    }
    if(L->term_map.find(name) != L->term_map.end()){
        cerr << "create_term 3";
        exit(1);
    }
    getline(cin, str);
    term* T = parse_t(L, str);
    // cerr << "check 1, str =" << str << ", *T = " << *T << ", name " << name << endl;
    // useless = getchar();
    L->term_map[name] = {str, u_pt(T)};
    coutt << name << ":" << str << " : " << *T << endl;
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void create_formula(s_pl L, ofstream& coutf){
    string name, str;
    cin >> name;
    if(name.empty()){
        cerr << "create_formula 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << "create_formula 2";
        exit(1);
    }
    if(L->formula_map.find(name) != L->formula_map.end()){
        cerr << "create_formula 3";
        exit(1);
    }
    getline(cin, str);
    formula* F = parse_f(L, str);
    L->formula_map[name] = {str, u_pf(F)};
    coutf << name << ":" << str << " : " << *F << endl;
    coutf.close();
    coutf.open("formula.txt", ios::app);
}
void substitute_term(s_pl L, ofstream& coutt){
    string name, old, T, str;
    ui index;
    cin >> name >> index >> old >> T;
    if(name.empty()){
        cerr << "substitute_term 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << "substitute_term 2";
        exit(1);
    }
    if(L->term_map.find(name) != L->term_map.end()){
        cerr << "substitute_term 3";
        exit(1);
    }
    term* answer = L->term_map[old].second->substitute(index, *L->term_map[T].second);
    str = "substitute v" + sub(index) + " in " + old + " by " + T;
    L->term_map[name] = {str, u_pt(answer)};
    coutt << name << ":" << str << " : " << *answer << endl;
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void substitute_formula(s_pl L, ofstream& coutf){
    string name, old, T, str;
    ui index;
    cin >> name >> index >> old >> T;
    if(name.empty()){
        cerr << "substitute_formula 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << "substitute_formula 2";
        exit(1);
    }
    if(L->formula_map.find(name) != L->formula_map.end()){
        cerr << "substitute_formula 3";
        exit(1);
    }
    auto& temp = L->formula_map[old];
    auto& temp2 = L->term_map[T].second;
    if(belongs_to(index, temp.second->free()))
        cerr << "Warning: v" << sub(index) << " is a free variable in " << temp.first;
    if(!temp.second->substitutable(index, *temp2))
        cerr << "Warning: v" << sub(index) << " is not substitutable";
    formula* answer = temp.second->substitute(index, *temp2);
    str = "substitute v" + sub(index) + " in " + old + " by " + T;
    L->formula_map[name] = {str, u_pf(answer)};
    coutf << name << ":" << str << " : " << *answer << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}

int main(){
    ofstream coutt("terms.txt");
    ofstream coutf("formulae.txt");

    vui f_arity = {1, 2};// Successor, addition
    vui r_arity = {2};// order
    s_pl L = make_shared<language>(f_arity, r_arity);
    string input = "Hello";
    // cout << sub(12345) << endl;
    while(input != "exit"){
        cout << "ct, cf, show_t, show_f, st, sf, rt, rf, exit: ";
        cin >> input;
        if(input == "show_t") show_term(L, nullptr);
        if(input == "show_f") show_formula(L, nullptr);
        if(input == "rt") rename_term(L, coutt);
        if(input == "rf") rename_formula(L, coutf);
        if(input == "ct") create_term(L, coutt);
        if(input == "cf") create_formula(L, coutf);
        if(input == "st") substitute_term(L, coutt);
        if(input == "sf") substitute_formula(L, coutf);
        if(input == "exit") break;
    }
    return 0;
}