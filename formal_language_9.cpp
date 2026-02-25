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
#define u_pp unique_ptr<prop>
#define vb vector<bool>
#define vvb vector<vb>
#define muib map<ui, bool>
#define u_mfp unordered_map<formula, prop, formula_hash>
#define u_mpf unordered_map<prop, formula, prop_hash>
#define Fbf function<bool(const formula&)>
#define msFbf map<string, Fbf>
#define u_sf unordered_set<formula, formula_hash>
#define Fbu_sff function<bool(const u_sf&, const formula&)>
#define msFbu_sff map<string, Fbu_sff>
#define muiui map<ui, ui>
#define puiui pair<ui, ui>
#define spuiui set<puiui>
#define m_ut make_unique<term>
#define m_uf make_unique<formula>
#define m_up make_unique<prop>
#define puis pair<ui, string>
#define vpuis vector<puis>
#define psb pair<string, bool>
#define vpsb vector<psb>
#define msui map<string, ui>
#define psp pair<string, prop>
#define mspsp map<string, psp>
#define muis map<ui, string>
#define m_sl make_shared<language>

const string RESET   = "\033[0m";
const string RED     = "\033[31m";
const string GREEN   = "\033[32m";
const string YELLOW  = "\033[33m";
const string BLUE    = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN    = "\033[36m";
const string BOLD    = "\033[1m";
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
    vs answer;
    stringstream ss(input_str);
    string word;
    // The extraction operator automatically stops at whitespace (space, tab, newline)
    // and skips any leading whitespace.
    while(ss >> word) answer.push_back(word);
    return answer;
}
vpsb tokenize(string input){
    vpsb answer;
    string currentWord = "";

    for(char c: input){
        // 1. Check for "skip" delimiters
        if(c == ' ' || c == '\n' || c == '\t' || c == ','){
            if(!currentWord.empty()){
                answer.push_back({currentWord, false}); //
                currentWord = "";
            }
        }else if(c == '(' || c == ')' || c == '='){
            // First, save the word currently being built
            if(!currentWord.empty()){
                answer.push_back({currentWord, false}); //
                currentWord = "";
            }
            // Now, add the delimiter itself as a 1-letter word
            string delimiter(1, c);
            answer.push_back({delimiter, false});
        }else currentWord += c;
    }

    // 4. Add the final word if the string didn't end with a delimiter
    if(!currentWord.empty()) answer.push_back({currentWord, false});
    return answer; // Fast return via Move Semantics / RVO
}
ui to_num(const string& str){
    ui answer = 0;
    for(ui i=str.size(); i>0; --i){
        if(str[i-1] < '0' || str[i-1] > '9'){
            cerr << RED << "to_num 1";
            exit(1);
        }
        answer = answer * 10 + (str[i-1] - '0');
    }
    return answer;
}
vvb pow_2_n(const ui& n){
    // if(n < 0 || n > 20){
    //     // Limit n to a reasonable number to prevent excessive memory usage (2^20 is about 1 million)
    //     cerr << RED << "Error: Size n must be between 0 and 20." << std::endl;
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
inline void hash_combine(size_t& seed, size_t value){
    seed ^= value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
}
string emoji(const bool& temp){
    if(temp) return "✅";
    return "❌";
}

class term;
class formula;
class prop;
struct term_hash{ size_t operator()(const term& t) const;};
struct prop_hash{ size_t operator()(const prop& p) const;};
struct formula_hash{ size_t operator()(const formula& f) const;};
class language{
    public:
    vpuis f_arity;
    vpuis r_arity;
    msui function_map;
    msui relation_map;
    mspst term_map;
    mspsf formula_map;
    mspsf proven_map;
    mspsp prop_map;
    mspst term_fancy;
    mspsf formula_fancy;
    msFbf axioms;// name, condition when a given formula is an axiom
    msFbu_sff inference_rules;// name, pair<set of premises, conclusion>
    language(const vpuis& f_arity = {}, const vpuis& r_arity = {}): f_arity(f_arity), r_arity(r_arity){
        for(ui i=0; i<f_arity.size(); ++i) function_map[f_arity[i].second] = i;
        for(ui i=0; i<r_arity.size(); ++i) relation_map[r_arity[i].second] = i;
    }
    language(const vui& f_arity1 = {}, const vui& r_arity1 = {}){
        for(ui i=0; i<f_arity1.size(); ++i) f_arity.push_back({f_arity1[i], "f" + to_string(i)});//sub() ?
        for(ui i=0; i<r_arity1.size(); ++i) r_arity.push_back({r_arity1[i], "R" + to_string(i)});//sub() ?
        for(ui i=0; i<f_arity.size(); ++i) function_map[f_arity[i].second] = i;
        for(ui i=0; i<r_arity.size(); ++i) relation_map[r_arity[i].second] = i;
    }
    friend ostream& operator<<(ostream& os, const language& obj){
        for(ui i=0; i<obj.f_arity.size(); ++i) os << "f" << sub(i) << "(" <<
            obj.f_arity[i].first << " " << obj.f_arity[i].second << ")" << endl;
        os << endl;
        for(ui i=0; i<obj.r_arity.size(); ++i) os << "r" << sub(i) << "(" <<
            obj.r_arity[i].first << " " << obj.r_arity[i].second << ")" << endl;
        os << endl;
        for(auto& [str, i]:obj.function_map) os << str << ": f" << sub(i) << endl;
        os << endl;
        for(auto& [str, i]:obj.relation_map) os << str << ": R" << sub(i) << endl;
        os << endl;
        return os;
    }
    void save(ofstream& couts) const{
        couts << term_map.size() << endl;
        for(auto it=term_map.begin(); it!=term_map.end(); ++it){
            couts << it->first << endl;
            couts << it->second.first << endl;
            couts << it->second.second << endl;
        }
        couts << prop_map.size() << endl;
        for(auto it=prop_map.begin(); it!=prop_map.end(); ++it){
            couts << it->first << endl;
            couts << it->second.first << endl;
            couts << it->second.second << endl;
        }
        couts << formula_map.size() << endl;
        for(auto it=formula_map.begin(); it!=formula_map.end(); ++it){
            couts << it->first << endl;
            couts << it->second.first << endl;
            couts << it->second.second << endl;
        }
        couts << prop_map.size() << endl;
        for(auto it=prop_map.begin(); it!=prop_map.end(); ++it){
            couts << it->first << endl;
            couts << it->second.first << endl;
            couts << it->second.second << endl;
        }
    }
    void load(ifstream& cins, ofstream& coutt, ofstream& coutp, ofstream& coutf, ofstream& coutP){
        for(auto& it:proven_map) delete(&(it.second.second));
        for(auto& it:formula_map) delete(&(it.second.second));
        for(auto& it:prop_map) delete(&(it.second.second));
        for(auto& it:term_map) delete(&(it.second.second));
        proven_map = {};
        formula_map = {};
        prop_map = {};
        term_map = {};
        string temp1, temp2;
        ui count;

        cins >> count;
        for(ui i=0; i<count; ++i){
            cins >> temp1;
            getline(cins, temp2);
            term* New = parse_t2(m_sl(*this), temp2);
            getline(cins, temp2);
            if(string(*New) != temp2){
                cerr << RED << "language::load 1";
                exit(1);
            }
            term_map.emplace(temp1, std::move(make_pair(*New, temp2))); 
        }
        
        cins >> count;
        for(ui i=0; i<count; ++i){
            cins >> temp1;
            getline(cins, temp2);
            prop* New = parse_p2(m_sl(*this), temp2);
            getline(cins, temp2);
            if(string(*New) != temp2){
                cerr << RED << "language::load 2";
                exit(1);
            }
            prop_map.emplace(temp1, std::move(make_pair(*New, temp2))); 
        }
        
        cins >> count;
        for(ui i=0; i<count; ++i){
            cins >> temp1;
            getline(cins, temp2);
            formula* New = parse_f2(m_sl(*this), temp2);
            getline(cins, temp2);
            if(string(*New) != temp2){
                cerr << RED << "language::load 3";
                exit(1);
            }
            formula_map.emplace(temp1, std::move(make_pair(*New, temp2))); 
        }
        
        cins >> count;
        for(ui i=0; i<count; ++i){
            cins >> temp1;
            getline(cins, temp2);
            formula* New = parse_f2(m_sl(*this), temp2);
            getline(cins, temp2);
            if(string(*New) != temp2){
                cerr << RED << "language::load 4";
                exit(1);
            }
            formula_map.emplace(temp1, std::move(make_pair(*New, temp2))); 
        }

        coutt.close();
        coutp.close();
        coutf.close();
        coutP.close();
        coutt.open("terms.txt");
        coutp.open("props.txt");
        coutf.open("formulae.txt");
        coutP.open("proven.txt");
        show_term(m_sl(*this), &coutt);
        show_prop(m_sl(*this), &coutp);
        show_formula(m_sl(*this), &coutf);
        show_proven(m_sl(*this), &coutP);
    }
};
vu_pt copy_unique(const vu_pt& container);

class term{
    const s_pl L;
    public:
    te type;
    ui index;
    vu_pt op;
    term(const s_pl& L, const te& type = c, const ui& index = 0, vu_pt operands = {}):
    L(L), type(type), index(index), op(std::move(operands)){
        if(!L){
            cerr << RED << "term::term 1";
            exit(1);
        }
        if(type == f && index >= L->f_arity.size()){
            cerr << RED << "term::term 2";
            exit(1);
        }
        if(type == f && op.size() != L->f_arity[index].first){
            cerr << RED << "term::term 3";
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
                cerr << RED << "term::== 1";
                exit(1);
            }
            if(!*it1){
                cerr << RED << "term::== 2";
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
                        cerr << RED << "term::string() 1";
                        exit(1);
                    }   
                    answer += string(*Term);
                }
            }
        }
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
                        cerr << RED << "term::fancy() 1";
                        exit(1);
                    }
                }
                if(op.size() == 2) return "(" + op[0]->fancy() + "f"
                + sub(index) + op[1]->fancy() + ")";
                answer = L->f_arity[index].second + "(";
                for(auto& Term:op) answer += (string(*Term) + ",");
            }
        }
        return answer + ")";
    }
    friend void swap(term& a, term& b) noexcept{
        using std::swap;
        if(a.L != b.L){
            cerr << RED << "term::swap 1";
            exit(1);
        }
        swap(a.index, b.index);
        swap(a.type, b.type);
        swap(a.op, b.op);
    }

    sui free() const{
        switch(type){
            case c: return {};
            case v: return {index};
            case f:{
                sui answer;
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::free 1";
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
            cerr << RED << "term::valid 1";
            exit(1);
        }
        switch(type){
            case v:
            case c:{
                if(!op.empty()){
                    cerr << RED << "term::valid 2";
                    exit(1);
                }
            }
            case f:{
                if(index >= L->f_arity.size()){
                    cerr << RED << "term::valid 3";
                    exit(1); 
                }
                if(op.size() != L->f_arity[index].first){
                    cerr << RED << "term::valid 4";
                    exit(1);
                }
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::valid 5";
                        exit(1);
                    }
                    Term->valid();
                }
            }
        }
    }
    term(const term& T): type(T.type), index(T.index), L(T.L), op(copy_unique(T.op)){}
    term& operator=(term T){
        swap(*this, T);
        return *this;
    }
    term* substitute(const ui& v_index, const term& T) const{
        switch(type){
            case v: if(v_index == index) return new term(T);//CHECK FOR ERROR
            case c: return new term(L, type, index);
            case f:{
                vu_pt new_op;
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::substitute 1";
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
                cerr << RED << "term::change_free 1";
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
                cerr << RED << "term::unused 1";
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
vu_pt copy_unique(const vu_pt& container){
    vu_pt answer;
    answer.reserve(container.size());
    for(const auto& Term:container){
        if(!Term){
            cerr << RED << "copy_unique 1";
            exit(1);
        }
        answer.push_back(m_ut(*Term));
    }
    return answer;
}

class prop{
    bool truth(const muib& temp) const{
        if(left){
            if(right) return left->truth(temp) || right->truth(temp);
            return !left->truth(temp);
        }
        if(temp.find(index) == temp.end()){
            cerr << RED << "prop::truth 1";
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
    ui index;// 1 in case of ∧, 2 in case of ⇒, 3 in case of ⇔ 
    u_pp left;// right = nullptr != left means NOT
    u_pp right;// right != nullptr means OR
    prop(const ui& index = 0): index(index){}
    prop(u_pp left1, u_pp right1 = nullptr): index(0), left(std::move(left1)), right(std::move(right1)){}
    friend void swap(prop& a, prop& b) noexcept{
        using std::swap;
        swap(a.index, b.index);
        swap(a.left, b.left);
        swap(a.right, b.right);
    }
    sui free() const{
        if(right){
            if(!left){
                cerr << RED << "prop::free 1";
                exit(1);
            }
            sui answer = left->free();
            for(auto& i:right->free()) answer.insert(i);
            return answer;
        }
        if(left) return left->free();
        return {index};
    }

    prop(const prop& P): index(P.index){
        if(P.left) left = u_pp(new prop(*P.left));
        if(P.right) right = u_pp(new prop(*P.right));
    }
    prop& operator=(prop P){
        swap(*this, P);
        return *this;
    }
    bool operator==(const prop& P) const{
        if(index != P.index) return false;
        if(left){
            if(!P.left) return false;
            if(*left != *P.left) return false;
        }else if(P.left) return false;
        if(right){
            if(!P.right) return false;
            if(*right != *P.right) return false;
        }else if(P.right) return false;
        return true;
    }
    // bool operator==(const prop& P1) const{
    //     if(left){
    //         if(index != P1.index){
    //             cerr << RED << "prop::== 1";
    //             exit(1);
    //         }
    //         if(!P1.left) return false;
    //         if(*left != *P1.left) return false;
    //         if(right){
    //             if(!P1.right) return false;
    //             if(*right != *P1.right) return false;
    //             return true;
    //         }
    //         if(P1.right) return false;
    //         return true;
    //     }
    //     if(P1.left) return false;
    //     if(right){
    //         cerr << RED << "prop::== 2";
    //         exit(1);
    //     }
    //     if(P1.right){
    //         cerr << RED << "prop::== 3";
    //         exit(1);
    //     }
    //     return index == P1.index;
    // }
    explicit operator string() const{
        if(!left) return "P" + sub(index);
        if(!right) return "\u00AC" + string(*left);
        string symbol;
        switch(index){
            case 0: symbol = "\u2228"; break;
            case 1: symbol = "\u2227"; break;
            case 2: symbol = "\u21D2"; break;
            case 3: symbol = "\u21D4"; break;
            default: cerr << RED << "prop::string 1"; exit(1);
        }
        return "(" + string(*left) + symbol + string(*right) + ")";
    }
    friend ostream& operator<<(ostream& os, const prop& obj){
        os << string(obj);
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
            cerr << RED << "prop::valid 1";
            exit(1);
        }
        if(right && !left){
            cerr << RED << "prop::valid 2";
            exit(1);
        }
    }
    bool simplified() const{
        if(!left || !index) return true;
        return false;
    }
    void simplify(){
        if(left) left->simplify();
        if(right) right->simplify();
        if(!left || !index) return;
        switch(index){
            case 1:{
                prop* p1 = new prop(std::move(left));
                prop* p2 = new prop(std::move(right));
                prop* p3 = new prop(m_up(*p1), m_up(*p2));
                right = nullptr;
                left = m_up(p3);
                index = 0;
                return;
            }
            case 2:{
                prop* p1 = new prop(std::move(left));
                left = m_up(p1);
                index = 0;
                return;
            }
            case 3:{// ¬(¬left ∨ right) ∨ ¬(left ∨ ¬right)
                prop P1 = *left;
                prop P2 = *right;
                prop* p1 = new prop(std::move(left));// ¬left
                prop* p2 = new prop(m_up(*p1), std::move(right));// ¬left ∨ right
                prop* p3 = new prop(m_up(*p2));// ¬(¬left ∨ right)
                prop* p4 = new prop(m_up(P2));// ¬right
                prop* p5 = new prop(m_up(P1), m_up(*p4));// left ∨ ¬right
                prop* p6 = new prop(m_up(*p5));// ¬(left ∨ ¬right)
                left = m_up(*p3);
                right = m_up(*p6);
                index = 0;
                return;
            }
            default:{
                cerr << RED << "prop::simplify 1";
                exit(1);
            }
        }
    }
    bool truth() const{
        if(!simplified()){
            cerr << RED << "prop::truth 1";
            exit(1);
        }
        ui size = indices().size();
        vvb assignments = pow_2_n(size);
        for(auto& assignment:assignments) if(!truth(assignment)) return false;
        return true;
    }
    prop* substitute(const ui& old, const prop& P) const{
        if(right){
            if(!left){
                cerr << RED << "prop::substitute 1";
                exit(1);
            }
            prop* R = right->substitute(old, P);
            prop* L = left->substitute(old, P);
            prop* answer = new prop(m_up(*L), m_up(*R));
            answer->index = index;
            return answer;
        }
        if(left){
            prop* L = left->substitute(old, P);
            return new prop(m_up(*L));
        }
        if(index == old){
            prop temp = P;
            return &temp;
        }
        return new prop(old);
    }
};

class formula{
    const s_pl L;
    public:
    vu_pt op;
    ui index;// 1 in case of ∧, 2 in case of ⇒, 3 in case of ⇔
    u_pf left;// nullptr in case of ∀
    u_pf right;// nullptr in case of ¬
    formula(const s_pl L, vu_pt operands = {}, const ui& index = 0):
    L(L), index(index), left(nullptr), right(nullptr), op(std::move(operands)){
        if(!L){
            cerr << RED << "formula::formula 1";
            exit(1);
        }
        if(index >= L->r_arity.size()){
            cerr << RED << "formula::formula 2";
            exit(1);
        }
        if(op.size() != L->r_arity[index].first){
            cerr << RED << "formula::formula 3";
            exit(1);
        }
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::formula 4";
                exit(1);
            }
        }
    }
    formula(const s_pl L, u_pf right1 = nullptr, const ui& index = 0, u_pf left1 = nullptr):
    L(L), op(), index(index), left(std::move(left1)), right(std::move(right1)){
        if(!L){
            cerr << RED << "formula::formula 5";
            exit(1);
        }
    }
    bool operator==(const formula& F) const{
        if(index != F.index) return false;
        if(left){
            if(!F.left) return false; 
            if(*left != *F.left) return false;
        }else if(F.left) return false;
        if(right){
            if(!F.right) return false;
            if(*right != *F.right) return false;
        }else if(F.right) return false;
        if(op.size() != F.op.size()) return false;
        for(ui i=0; i<op.size(); ++i){
            if(!op[i]){
                cerr << RED << "formula::== 1";
                exit(1);
            }
            if(!F.op[i]){
                cerr << RED << "formula::== 2";
                exit(1);
            }
            if(*op[i] != *F.op[i]) return false;
        }
        return true;
    }
    // bool operator==(const formula& F1) const{
    //     if(left){
    //         if(index != F1.index){
    //             cerr << RED << "formula::== 1";
    //             exit(1);
    //         }
    //         if(op.size() != F1.op.size()){
    //             cerr << RED << "formula::== 2";
    //             exit(1);
    //         }
    //         for(ui i=0; i<op.size(); ++i){
    //             if(!op[i] || !F1.op[i]){
    //                 cerr << RED << "formula::== 3";
    //                 exit(1);
    //             }
    //             if(*op[i] != *F1.op[i]){
    //                 cerr << RED << "formula::== 4";
    //                 exit(1);
    //             }
    //         }
    //         if(!F1.left) return false;
    //         if(*left != *F1.left) return false;
    //         if(right){
    //             if(!F1.right) return false;
    //             if(*right != *F1.right) return false;
    //             return true;
    //         }
    //         if(F1.right) return false;
    //         return true;
    //     }
    //     if(F1.left) return false;
    //     if(index != F1.index) return false;
    //     if(right){
    //         if(op.size() != F1.op.size()){
    //             cerr << RED << "formula::== 4";
    //             exit(1);
    //         }
    //         for(ui i=0; i<op.size(); ++i){
    //             if(!op[i] || !F1.op[i]){
    //                 cerr << RED << "formula::== 5";
    //                 exit(1);
    //             }
    //             if(*op[i] != *F1.op[i]){
    //                 cerr << RED << "formula::== 6";
    //                 exit(1);
    //             }
    //         }
    //         if(!F1.right) return false;
    //         if(*right != *F1.right) return false;
    //         return true;
    //     }
    //     if(F1.right) return false;
    //     if(op.size() != F1.op.size()) return false;
    //     auto it = op.begin();
    //     auto it1 = F1.op.begin();
    //     while(it != op.end()){
    //         if(!*it){
    //             cerr << RED << "formula::== 7";
    //             exit(1);
    //         }
    //         if(!*it1){
    //             cerr << RED << "formula::== 8";
    //             exit(1);
    //         }
    //         if(**it != **it1) return false;
    //         ++it;
    //         ++it1;
    //     }
    //     return true;
    // }
    explicit operator string() const{
        if(!right){
            if(left) return "\u00AC" + string(*left);
            else{
                string answer = "R" + sub(index) + " ";
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "formula::string 1";
                        exit(1);
                    }
                    answer += string(*Term);
                }
                return answer;
            }
        }
        if(!left) return "\u2200v" + sub(index) + string(*right);
        string symbol;
        switch(index){
            case 0: symbol = "\u2228"; break;
            case 1: symbol = "\u2227"; break;
            case 2: symbol = "\u21D2"; break;
            case 3: symbol = "\u21D4"; break;
            default: cerr << RED << "formula::string 1"; exit(1);
        }
        return symbol + string(*left) + string(*right);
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
                        cerr << RED << "formula::string 1";
                        exit(1);
                    }
                    string symbol = index ? "R" + sub(index) : "=";
                    return "(" + op[0]->fancy() + symbol + op[1]->fancy() + ")";
                }
                string answer = "R" + sub(index) + "(";
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "formula::string 2";
                        exit(1);
                    }
                    answer += (string(*Term) + ",");
                }
                return answer + ")";
            }
        }
        if(!left) return "\u2200v" + sub(index) + "(" + right->fancy() + ")";
        if(index == 1) "(" + left->fancy() + "\u2227" + right->fancy() + ")";
        if(index == 2) "(" + left->fancy() + "\u21D2" + right->fancy() + ")";
        if(index == 3) "(" + left->fancy() + "\u21D4" + right->fancy() + ")";
        return "(" + left->fancy() + "\u2228" + right->fancy() + ")";
    }
    ui unused1(ui answer = 0) const{
        if(left) answer = max(answer, left->unused1());
        if(right) answer = max(answer, right->unused1());
        if(!left && right) answer = max(answer, index + 1);
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::unused 1";
                exit(1);
            }
            answer = max(answer, Term->unused1());
        }
        return answer;
    }

    friend void swap(formula& a, formula& b) noexcept{
        using std::swap;
        if(a.L != b.L){
            cerr << RED << "formula::swap 1";
            exit(1);
        }
        swap(a.index, b.index);
        swap(a.left, b.left);
        swap(a.right, b.right);
        swap(a.op, b.op);
    }
    sui free() const{
        sui answer;
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::<< 1";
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
            cerr << RED << "formula::valid 1";
            exit(1);
        }
        if(!op.empty()){
            if(left || right){
                cerr << RED << "formula::valid 2";
                exit(1);
            }
            if(index >= L->r_arity.size()){
                cerr << RED << "formula::valid 3";
                exit(1);
            }
            if(op.size() != L->r_arity[index].first){
                cerr << RED << "formula::valid 4";
                exit(1);
            }
            return;
        }
        if(!left && !right){
            cerr << RED << "formula::valid 5";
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
                cerr << RED << "formula::change_free 1";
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
                    cerr << RED << "formula::change_bounded 1";
                    exit(1);
                }
                index = New;
                right->change_free(old, New);
            }else right->change_bounded(old, New);
        }
    }
    formula(const formula& F): index(F.index), L(F.L), op(copy_unique(F.op)){
        if(F.left) left = m_uf(*F.left);
        if(F.right) right = m_uf(*F.right);
    }
    formula& operator=(formula F){
        swap(*this, F);
        return *this;
    }
    formula* substitute(const ui& old, const term& T) const{
        if(left){
            formula* new_left = left->substitute(old, T);
            if(right){
                formula* new_right = right->substitute(old, T);
                return new formula(L, m_uf(*new_right), index, m_uf(*new_left));
            }
            return new formula(L, nullptr, index, m_uf(*new_left));
        }
        if(right){
            if(index == old) return new formula(*this);
            formula* new_right = right->substitute(old, T);
            return new formula(L, m_uf(*new_right), index);
        }
        vu_pt new_op;
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::substitute 1";
                exit(1);
            }
            new_op.push_back(m_ut(*Term->substitute(old, T)));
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
        auto temp = free();
        ui curr = 0;
        for(auto& x:bounded()) if(belongs_to(x, temp)){
            while(belongs_to(curr, temp)) ++curr;
            change_bounded(x, curr);
            ++curr;
        }
    }
    
    prop* form(u_mfp& f_to_p, u_mpf& p_to_f, ui& size) const{// initially size = 0 and both maps are empty
        if(left){
            prop* left_p = left->form(f_to_p, p_to_f, size);
            if(right){
                prop* right_p = right->form(f_to_p, p_to_f, size);
                prop* answer = new prop(u_pp(left_p), u_pp(right_p));
                answer->index = index;
                return answer;
            }
            return new prop(u_pp(left_p));
        }
        auto it = f_to_p.find(*this);
        if(it != f_to_p.end()) return &it->second;
        f_to_p.emplace(*this, *new prop(size));
        p_to_f.emplace(f_to_p.at(*this), *this);
        ++size;
        return &f_to_p.at(*this);
    }
    bool simplified() const{
        if(!left || !right || !index) return true;
        return false;
    }
    void simplify(){
        if(left) left->simplify();
        if(right) right->simplify();
        if(!left || !right || !index) return;
        switch(index){
            case 1:{
                formula* f1 = new formula(L, nullptr, 0, std::move(left));
                formula* f2 = new formula(L, nullptr, 0, std::move(right));
                formula* f3 = new formula(L, m_uf(*f2), 0, m_uf(*f1));
                right = nullptr;
                left = m_uf(f3);
                index = 0;
                return;
            }
            case 2:{
                formula* f1 = new formula(L, nullptr, 0, std::move(left));
                left = m_uf(f1);
                index = 0;
                return;
            }
            case 3:{// ¬(¬left ∨ right) ∨ ¬(left ∨ ¬right)
                formula F1 = *left;
                formula F2 = *right;
                formula* f1 = new formula(L, nullptr, 0, std::move(left));// ¬left
                formula* f2 = new formula(L, std::move(right), 0, m_uf(*f1));// ¬left ∨ right
                formula* f3 = new formula(L, nullptr, 0, m_uf(*f2));// ¬(¬left ∨ right)
                formula* f4 = new formula(L, nullptr, 0, m_uf(F2));// ¬right
                formula* f5 = new formula(L, m_uf(*f4), 0, m_uf(F1));// left ∨ ¬right
                formula* f6 = new formula(L, nullptr, 0, m_uf(*f5));// ¬(left ∨ ¬right)
                left = m_uf(*f3);
                right = m_uf(*f6);
                index = 0;
                return;
            }
            default:{
                cerr << RED << "formula::simplify 1";
                exit(1);
            }
        }
    }
    term* substitute(const ui& old, const formula& F) const{
        if(!simplified()){
            cerr << RED << "formula::substitute 2";
            exit(1);
        }
        if(!F.simplified()){
            cerr << RED << "formula::substitute 3";
            exit(1);
        }
        if(L != F.L) return nullptr;
        if(left){
            if(!F.left) return nullptr;
            term* L = left->substitute(old, *F.left);
            if(right){
                if(!F.right){
                    delete L;
                    return nullptr;
                }
                term* R = right->substitute(old, *F.right);
                if(L == R){
                    delete L;
                    return R;
                }
                delete L;
                delete R;
                return nullptr;
            }
            return L;
        }
        if(F.left) return nullptr;
        if(right){
            if(!F.right) return nullptr;
            if(index == old){
                if(*this != F) return nullptr;
                return new term(L, v, index);
            }
            if(F.index != index) return nullptr;
            return right->substitute(old, *F.right);
        }
        if(F.right) return nullptr;
        if(index != F.index) return nullptr;
        if(op.size() != F.op.size()) return nullptr;
        term* dummy = new term(L, v, old);
        term* answer;
        for(ui i=0; i<op.size(); ++i){
            if(!op[i]){
                cerr << RED << "formula::substitute 4";
                exit(1);
            }
            if(!F.op[i]){
                cerr << RED << "formula::substitute 5";
                exit(1);
            }
            if(*F.op[i] == *dummy){
                delete dummy;
                delete answer;
                return nullptr;
            }
            if(*op[i] != *dummy && *op[i] != *F.op[i]){
                delete dummy;
                delete answer;
                return nullptr;
            }
            if(*op[i] == *dummy){
                if(answer && *answer != *F.op[i]){
                    delete dummy;
                    delete answer;
                    return nullptr;
                }
                if(!answer) answer = new term(*F.op[i]);
            }
        }
        delete dummy;
        return answer;
    }
};

size_t term_hash::operator()(const term& t) const{
    size_t h = 0;

    hash_combine(h, std::hash<int>()(t.type));
    hash_combine(h, std::hash<unsigned>()(t.index));
    // hash_combine(h, std::hash<size_t>()(t.op.size()));

    for(const auto& sub: t.op) hash_combine(h, operator()(*sub));
    return h;
}
size_t formula_hash::operator()(const formula& f) const{
    size_t h = 0;

    hash_combine(h, std::hash<unsigned>()(f.index));
    // hash_combine(h, std::hash<size_t>()(f.op.size()));
    if(f.left) hash_combine(h, operator()(*f.left));
    if(f.right) hash_combine(h, operator()(*f.right));

    for(const auto& sub: f.op) hash_combine(h, term_hash{}(*sub));
    return h;
}
size_t prop_hash::operator()(const prop& p) const{
    size_t h = 0;
    hash_combine(h, std::hash<unsigned>()(p.index));
    if(p.left) hash_combine(h, operator()(*p.left));
    if(p.right) hash_combine(h, operator()(*p.right));
    return h;
}
void remove_polish_term(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    if(start >= size) return;
    while(curr < size){
        if(seq[curr].first == "("){
            ++curr;
            ui temp = curr;
            remove_polish_term(L, seq, temp, size, curr);
        }
        if(curr >= size) break;
        if(seq[curr].first == ")") break;
        ++curr;
    }
    ui end = curr;
    if(end < size) seq[end].second = true;

    curr = start;
    while(curr < end){
        auto itf = L->function_map.find(seq[curr].first);
        if(itf != L->function_map.end() && L->f_arity[itf->second].first == 1){
            ++curr;
            if(curr == end){
                cerr << RED << "remove_polish 2";
                exit(1);
            }
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            if(!count){
                cerr << RED << "remove_polish 3";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        auto itf = L->function_map.find(seq[curr].first);
        if(itf != L->function_map.end() && L->f_arity[itf->second].first == 2){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish 4";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start) swap(seq[curr1], seq[curr1 + 1]);
            seq[curr1 + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    while(curr < end){
        seq[curr].second = true;
        ++curr;
    }
    ++curr;
}
void remove_polish_formula(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
//     cout << YELLOW << "input: start" << start << " size " << size << endl;
//     for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
//     cout << endl;
//     useless = getchar();

    if(start >= size) return;
    while(curr < size){
        if(seq[curr].first == "("){
            ++curr;
            ui temp = curr;
            remove_polish_formula(L, seq, temp, size, curr);
        }
        if(curr >= size) break;
        if(seq[curr].first == ")") break;
        ++curr;
    }
    ui end = curr;
    if(end < size) seq[end].second = true;
    // if(start) seq[start-1].second = true;

    // cout << "dealing with \u2200: start" << start << " size" 
    // << size << " end" << end << " curr" << curr << endl;
    // for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
    // cout << endl;
    // useless = getchar();

    curr = start;
    while(curr < end){
        if(seq[curr].first == "\u2200" || seq[curr].first == "\u2203"){
            if(curr + 1 >= end){
                cerr << RED << "remove_polish 1";
                exit(1);
            }
            seq[curr].second = true;
            seq[curr + 1].second = true;
        }
        ++curr;
    }

    // cout << "dealing with unary symbols: start" << start << " size"
    // << size << " end" << end << " curr" << curr << endl;
    // for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
    // cout << endl;
    // useless = getchar();

    curr = start;
    while(curr < end){
        auto itf = L->function_map.find(seq[curr].first);
        auto itr = L->relation_map.find(seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 1)
        || (itr != L->relation_map.end() && L->r_arity[itr->second].first == 1)
        || seq[curr].first == "\u00AC"){
            ++curr;
            if(curr == end){
                cerr << RED << "remove_polish 2";
                exit(1);
            }
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){
        // cout << "dealing with binary functions: start" << start << " size" 
        // << size << " end" << end << " curr" << curr << endl;
        // for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
        // cout << endl;
        // useless = getchar();

        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            if(!count){
                cerr << RED << "remove_polish 3";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        auto itf = L->function_map.find(seq[curr].first);
        if(itf != L->function_map.end() && L->f_arity[itf->second].first == 2){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish 4";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start) swap(seq[curr1], seq[curr1 + 1]);
            seq[curr1 + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){
        // cout << "dealing with binary relations: start" << start << " size" 
        // << size << " end" << end << " curr" << curr << endl;
        // for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
        // cout << endl;
        // useless = getchar();
        
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            if(!count){
                cerr << RED << "remove_polish 5";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        auto itr = L->relation_map.find(seq[curr].first);
        if((itr != L->relation_map.end() && L->r_arity[itr->second].first == 2)
        || seq[curr].first == "="){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish 6";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start) swap(seq[curr1], seq[curr1 + 1]);
            seq[curr1 + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){
        // cout << "dealing with \u2228, \u2227, \u21D2, \u21D4: start" << start << " size" 
        // << size << " end" << end << " curr" << curr << endl;
        // for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
        // cout << endl;
        // useless = getchar();
        
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            if(!count){
                cerr << RED << "remove_polish 7";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        auto itr = L->relation_map.find(seq[curr].first);
        if(seq[curr].first == "\u2228" || seq[curr].first == "\u2227"
        || seq[curr].first == "\u21D2" || seq[curr].first == "\u21D4"){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish 8";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start) swap(seq[curr1], seq[curr1 + 1]);
            seq[curr1 + 1].second = true;
        }
        ++curr;
    }
    // cout << "making all crossed: start" << start << " size"
    // << size << " end" << end << " curr" << curr << endl;
    // for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
    // cout << endl;
    // useless = getchar();

    curr = start;
    while(curr < end){
        seq[curr].second = true;
        ++curr;
    }
    ++curr;

    // cout << "final: start" << start << " size" << size 
    // << " end" << end << " curr" << curr << endl;
    // for(auto& word:seq) cout << word.first << emoji(word.second) << " ";
    // cout << endl << RESET;
    // useless = getchar();
}
void remove_polish_prop(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    if(start >= size) return;
    while(curr < size){
        if(seq[curr].first == "("){
            ++curr;
            ui temp = curr;
            remove_polish_prop(L, seq, temp, size, curr);
        }
        if(curr >= size) break;
        if(seq[curr].first == ")") break;
        ++curr;
    }
    ui end = curr;
    if(end < size) seq[end].second = true;

    curr = start;
    while(curr < end){
        if(seq[curr].first == "\u00AC"){
            ++curr;
            if(curr == end){
                cerr << RED << "remove_polish_prop 2";
                exit(1);
            }
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){        
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            if(!count){
                cerr << RED << "remove_polish_prop 3";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        if(seq[curr].first == "\u2228" || seq[curr].first == "]u2227"
        || seq[curr].first == "\u21D2" || seq[curr].first == "\u21D4"){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish 4";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start) swap(seq[curr1], seq[curr1 + 1]);
            seq[curr1 + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    while(curr < end){
        seq[curr].second = true;
        ++curr;
    }
    ++curr;
}
term* parse_t(const s_pl& L, const vs& seq, ui& curr, const ui& size){
    if(curr >= size){
        cerr << RED << "parse_t 1";
        exit(1);
    }
    if(L->term_map.find(seq[curr]) != L->term_map.end()){
        ++curr;
        return new term(L->term_map.at(seq[curr - 1]).second);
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
            cerr << RED << "unknown symbol" << seq[curr];
            exit(1);
        }
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(type == v) return new term(L, v, index);
    if(type == c) return new term(L, c, index);
    // cout << YELLOW << seq[curr] << " " << index << " " << L->f_arity.size() << endl << RESET;
    if(index >= L->f_arity.size()){
        cerr << RED << "parse_t 2";
        exit(1);
    }
    vu_pt op;
    for(ui i=0; i<L->f_arity[index].first; ++i){
        term* T = parse_t(L, seq, curr, size);
        op.push_back(u_pt(T));
    }
    return new term(L, f, index, std::move(op));
}
term* parse_t2(const s_pl& L, const string& str){
    vpsb seq = tokenize(str);
    ui curr = 0;
    remove_polish_term(L, seq, 0, seq.size(), curr);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word.first << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word.first != "(" && word.first != ")"){
        auto itf = L->function_map.find(word.first);
        if(itf == L->function_map.end()) seq1.push_back(word.first);
        else seq1.push_back("f" + to_string(L->function_map[word.first]));
    }
    curr = 0;
    term* answer = parse_t(L, seq1, curr, seq1.size());
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    return answer;
}
formula* parse_f(const s_pl& L, const vs& seq, ui& curr, const ui& size){
    if(curr >= size){
        cerr << RED << "parse_f 1";
        exit(1);
    }
    if(seq[curr] == "\u00AC"){// NOT
        ++curr;
        formula* left = parse_f(L, seq, curr, size);
        return new formula(L, nullptr, 0, m_uf(*left));
    }
    if(seq[curr] == "\u2200"){// FOR ALL
        ++curr;
        if(curr >= size || seq[curr][0] != 'v'){
            cerr << RED << "parse_f 2";
            exit(1);
        }
        ui index = to_num(seq[curr].substr(1));
        ++curr;
        formula* right = parse_f(L, seq, curr, size);
        return new formula(L, m_uf(*right), index);
    }
    if(seq[curr] == "\u2203"){// THERE EXIST
        ++curr;
        if(curr >= size || seq[curr][0] != 'v'){
            cerr << RED << "parse_f 3";
            exit(1);
        }
        ui index = to_num(seq[curr].substr(1));
        ++curr;
        formula* right = parse_f(L, seq, curr, size);
        formula* f1 = new formula(L, nullptr, 0, m_uf(*right));
        formula* f2 = new formula(L, m_uf(*f1), index);
        return new formula(L, nullptr, 0, m_uf(*f2));
    }
    if(seq[curr] == "\u2228" || seq[curr] == "\u2227"
    || seq[curr] == "\u21D2" || seq[curr] == "\u21D4"){// OR, AND, IMPLY, IFF
        ++curr;
        formula* left = parse_f(L, seq, curr, size);
        formula* right = parse_f(L, seq, curr, size);
        ui index = 0;
        if(seq[curr] == "\u2227") index = 1;
        if(seq[curr] == "\u21D2") index = 2;
        if(seq[curr] == "\u21D4") index = 3;
        return new formula(L, m_uf(*right), index, m_uf(*left));
    }
    if(L->formula_map.find(seq[curr]) != L->formula_map.end()){
        ++curr;
        return new formula(L->formula_map.at(seq[curr - 1]).second);
    }
    if(seq[curr][0] != 'R'){
        cerr << RED << "parse_f 4";
        exit(1);
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(index >= L->r_arity.size()){
        cerr << RED << "parse_f 5";
        exit(1);
    }
    vu_pt op;
    for(ui i=0; i<L->r_arity[index].first; ++i){
        term* T = parse_t(L, seq, curr, size);
        op.push_back(u_pt(T));
    }
    return new formula(L, std::move(op), index);
}
formula* parse_f2(const s_pl& L, const string& str){
    vpsb seq = tokenize(str);
    ui curr = 0;
    remove_polish_formula(L, seq, 0, seq.size(), curr);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word.first << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word.first != "(" && word.first != ")"){
        auto itf = L->function_map.find(word.first);
        auto itr = L->relation_map.find(word.first);
        if(itf == L->function_map.end()){
            if(itr == L->relation_map.end()){
                if(word.first != "=") seq1.push_back(word.first);
                else seq1.push_back("R0");
            }else seq1.push_back("R" + to_string(L->relation_map[word.first]));
        }else seq1.push_back("f" + to_string(L->function_map[word.first]));
    }
    curr = 0;
    formula* answer = parse_f(L, seq1, curr, seq1.size());
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    return answer;
}
prop* parse_p(const s_pl& L, const vs& seq, ui& curr, const ui& size){
    if(curr >= size){
        cerr << RED << "parse_p 1";
        exit(1);
    }
    if(seq[curr] == "\u00AC"){// NOT
        ++curr;
        prop* left = parse_p(L, seq, curr, size);
        return new prop(m_up(*left));
    }
    if(seq[curr] == "\u2228" || seq[curr] == "\u2227"
    || seq[curr] == "\u21D2" || seq[curr] == "\u21D4"){// OR, AND, IMPLY, IFF
        ++curr;
        prop* left = parse_p(L, seq, curr, size);
        prop* right = parse_p(L, seq, curr, size);
        ui index = 0;
        if(seq[curr] == "\u2227") index = 1;
        if(seq[curr] == "\u21D2") index = 2;
        if(seq[curr] == "\u21D4") index = 3;
        prop* answer = new prop(m_up(*left), m_up(*right));
        answer->index = index;
        return answer;
    }
    if(L->prop_map.find(seq[curr]) != L->prop_map.end()){
        ++curr;
        return new prop(L->prop_map.at(seq[curr - 1]).second);
    }
    if(seq[curr][0] != 'p'){
        cerr << RED << "parse_p 2";
        exit(1);
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    return new prop(index);
}
prop* parse_p2(const s_pl& L, const string& str){
    vpsb seq = tokenize(str);
    ui curr = 0;
    remove_polish_prop(L, seq, 0, seq.size(), curr);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word.first << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word.first != "(" && word.first != ")")
        seq1.push_back(L->prop_map[word.first].first);
    curr = 0;
    prop* answer = parse_p(L, seq1, curr, seq1.size());
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    return answer;
}
void simplified_prop(const s_pl& L, const vpsb& seq, vs& answer){
    for(auto& word:seq){
        auto it = L->prop_map.find(word.first);
        if(it == L->prop_map.end()){
            answer.emplace_back(it->second.first);
            continue;
        }
        simplified_prop(L, tokenize(it->second.first), answer);
    }
}
// formula* parse_f(const s_pl& L, const string& str){
//     vs seq = split_string_by_space(str);
//     ui curr = 0;
//     formula* answer = parse_f(L, seq, curr, seq.size());
//     if(curr != seq.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
//     return answer;
// }

void show_term(s_pl L, ofstream* coutt){
    if(coutt){
        for(auto& [str, p]:L->term_map) *coutt << str << " :" << p.first << " : " << p.second << endl;
        *coutt << endl;
        coutt->close();
        coutt->open("terms.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->term_map) cout << str << ":" << p.first << " : " << p.second << endl;
        cout << endl << RESET;
    }
}
void show_formula(s_pl L, ofstream* coutf){
    if(coutf){
        for(auto& [str, p]:L->formula_map) *coutf << str << " :" << p.first << " : " << p.second << endl;
        *coutf << endl;
        coutf->close();
        coutf->open("formulae.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->formula_map) cout << str << ":" << p.first << " : " << p.second << endl;
        cout << endl << RESET;
    }
}
void show_prop(s_pl L, ofstream* coutp){
    if(coutp){
        for(auto& [str, p]:L->prop_map) *coutp << str << " :" << p.first << " : " << p.second << endl;
        *coutp << endl;
        coutp->close();
        coutp->open("props.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->prop_map) cout << str << ":" << p.first << " : " << p.second << endl;
        cout << endl << RESET;
    }
}
void show_proven(s_pl L, ofstream* coutP){
    if(coutP){
        for(auto& [str, p]:L->proven_map) *coutP << str << " :" << p.first << " : " << p.second << endl;
        *coutP << endl;
        coutP->close();
        coutP->open("proven.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->proven_map) cout << str << ":" << p.first << " : " << p.second << endl;
        cout << endl << RESET;
    }
}
void delete_term(s_pl L, ofstream& coutt){
    string name;
    cin >> name;
    if(L->term_map.find(name) == L->term_map.end()){
        cerr << RED << "delete_term 1";
        exit(1);
    }
    L->term_map.erase(name);
    coutt.close();
    coutt.open("terms.txt");
    show_term(L, &coutt);
}
void delete_formula(s_pl L, ofstream& coutf){
    string name;
    cin >> name;
    if(L->formula_map.find(name) == L->formula_map.end()){
        cerr << RED << "delete_formula 1";
        exit(1);
    }
    L->formula_map.erase(name);
    coutf.close();
    coutf.open("formulae.txt");
    show_formula(L, &coutf);
}
void delete_prop(s_pl L, ofstream& coutp){
    string name;
    cin >> name;
    if(L->prop_map.find(name) == L->prop_map.end()){
        cerr << RED << "delete_prop 1";
        exit(1);
    }
    L->prop_map.erase(name);
    coutp.close();
    coutp.open("props.txt");
    show_prop(L, &coutp);
}
void delete_proven(s_pl L, ofstream& coutP){
    string name;
    cin >> name;
    if(L->proven_map.find(name) == L->proven_map.end()){
        cerr << RED << "delete_proven 1";
        exit(1);
    }
    L->proven_map.erase(name);
    coutP.close();
    coutP.open("provens.txt");
    show_proven(L, &coutP);
}
void rename_term(s_pl L, ofstream& coutt){
    string old, New;
    cin >> old >> New;
    if(New.empty()){
        cerr << RED << "rename_term 1";
        exit(1);
    }
    if(New[0] == ' '){
        cerr << RED << "rename_term 2";
        exit(1);
    }
    if(L->term_map.find(New) != L->term_map.end()){
        cerr << RED << "rename_term 3";
        exit(1);
    }
    if(L->term_map.find(old) == L->term_map.end()){
        cerr << RED << "rename_term 4";
        exit(1);
    }
    // L->term_map[New] = L->term_map.at(old); This line gives error because formula has no default constructor
    L->term_map.emplace(New, L->term_map.at(old));
    L->term_map.erase(old);
    // auto it = L->term_map.find(old);
    // L->term_map.insert({New, std::move(it->second)});
    // L->term_map.erase(it);
    coutt.close();
    coutt.open("terms.txt");
    show_term(L, &coutt);
}
void rename_formula(s_pl L, ofstream& coutf){
    string old, New;
    cin >> old >> New;
    if(L->formula_map.find(old) == L->formula_map.end()){
        cerr << RED << "rename_formula 1";
        exit(1);
    }
    if(New.empty()){
        cerr << RED << "rename_formula 1";
        exit(1);
    }
    if(New[0] == ' '){
        cerr << RED << "rename_formula 2";
        exit(1);
    }
    if(L->formula_map.find(New) != L->formula_map.end()){
        cerr << RED << "rename_formula 3";
        exit(1);
    }
    L->formula_map.emplace(New, L->formula_map.at(old));
    // L->formula_map[New] = L->formula_map.at(old); This line gives error because formula has no default constructor
    L->formula_map.erase(old);
    // auto it = L->formula_map.find(old);
    // L->formula_map.insert({New, std::move(it->second)});
    // L->formula_map.erase(it);
    coutf.close();
    coutf.open("formulae.txt");
    show_formula(L, &coutf);
}
void rename_prop(s_pl L, ofstream& coutp){
    string old, New;
    cin >> old >> New;
    if(L->prop_map.find(old) == L->prop_map.end()){
        cerr << RED << "rename_prop 1";
        exit(1);
    }
    if(New.empty()){
        cerr << RED << "rename_prop 1";
        exit(1);
    }
    if(New[0] == ' '){
        cerr << RED << "rename_prop 2";
        exit(1);
    }
    if(L->prop_map.find(New) != L->prop_map.end()){
        cerr << RED << "rename_prop 3";
        exit(1);
    }
    L->prop_map.emplace(New, L->prop_map.at(old));
    L->prop_map.erase(old);
    coutp.close();
    coutp.open("props.txt");
    show_prop(L, &coutp);
}
void create_term(s_pl L, ofstream& coutt){
    string name, str;
    cin >> name;
    if(name.empty()){
        cerr << RED << "create_term 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << RED << "create_term 2";
        exit(1);
    }
    if(L->term_map.count(name)){
        cerr << RED << "create_term 3";
        exit(1);
    }
    getline(cin, str);
    term* T = parse_t2(L, str);
    // cerr << RED << "check 1, str =" << str << ", *T = " << *T << ", name " << name << endl;
    // useless = getchar();
    coutt << name << ":" << str << " : " << *T << endl;
    // L->term_map[name] = {str, *T};
    L->term_map.emplace(name, make_pair(str, *T));
    // L->term_map.insert({name, std::move(make_pair(str, *T))});
    // L->term_map[name] = {str, std::move(*T)};
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void create_formula(s_pl L, ofstream& coutf){
    string name, str;
    cin >> name;
    if(name.empty()){
        cerr << RED << "create_formula 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << RED << "create_formula 2";
        exit(1);
    }
    if(L->formula_map.count(name)){
        cerr << RED << "create_formula 3";
        exit(1);
    }
    getline(cin, str);
    formula* F = parse_f2(L, str);
    L->formula_map.emplace(name, make_pair(str, *F));
    coutf << name << ":" << str << " : " << *F << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void create_prop(s_pl L, ofstream& coutp){
    string name, str;
    cin >> name;
    if(name.empty()){
        cerr << RED << "create_prop 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << RED << "create_prop 2";
        exit(1);
    }
    if(L->prop_map.count(name)){
        cerr << RED << "create_prop 3";
        exit(1);
    }
    getline(cin, str);
    prop* P = parse_p2(L, str);
    L->prop_map.emplace(name, make_pair(str, *P));
    coutp << name << ":" << str << " : " << *P << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void substitute_term(s_pl L, ofstream& coutt){
    string name, old, T, str;// "name" is the new name, "old" and "T" are names of terms
    ui index;
    cin >> name >> index >> old >> T;
    if(name.empty()){
        cerr << RED << "substitute_term 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << RED << "substitute_term 2";
        exit(1);
    }
    if(L->term_map.count(name)){
        cerr << RED << "substitute_term 3";
        exit(1);
    }
    term* answer = L->term_map.at(old).second.substitute(index, L->term_map.at(T).second);
    str = "substitute v" + sub(index) + " in " + old + " by " + T;
    L->term_map.emplace(name, make_pair(str, *answer));
    coutt << name << ":" << str << " : " << *answer << endl;
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void substitute_formula(s_pl L, ofstream& coutf){
    string name, old, T, str;
    ui index;
    cin >> name >> index >> old >> T;
    if(name.empty()){
        cerr << RED << "substitute_formula 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << RED << "substitute_formula 2";
        exit(1);
    }
    if(L->formula_map.count(name)){
        cerr << RED << "substitute_formula 3";
        exit(1);
    }
    auto& temp = L->formula_map.at(old);
    auto& temp2 = L->term_map.at(T).second;
    if(belongs_to(index, temp.second.free()))
        cerr << RED << "Warning: v" << sub(index) << " is a free variable in " << temp.first;
    if(!temp.second.substitutable(index, temp2))
        cerr << RED << "Warning: v" << sub(index) << " is not substitutable";
    formula* answer = temp.second.substitute(index, temp2);
    str = "substitute v" + sub(index) + " in " + old + " by " + T;
    L->formula_map.emplace(name, make_pair(str, *answer));
    coutf << name << ":" << str << " : " << *answer << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void substitute_prop(s_pl L, ofstream& coutp){
    string name, old, P, str;
    ui index;
    cin >> name >> index >> old >> P;
    if(name.empty()){
        cerr << RED << "substitute_prop 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << RED << "substitute_prop 2";
        exit(1);
    }
    if(L->prop_map.count(name)){
        cerr << RED << "substitute_prop 3";
        exit(1);
    }
    auto& temp = L->prop_map.at(old).second;
    auto& temp2 = L->prop_map.at(P).second;
    prop* answer = temp.substitute(index, temp2);
    str = "substitute p" + sub(index) + " in " + old + " by " + P;
    L->prop_map.emplace(name, make_pair(str, *answer));
    coutp << name << ":" << str << " : " << *answer << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void substitute_prop_formula(s_pl L, ofstream& coutf){
    string prop_name, name, str;
    cin >> name >> prop_name;
    if(name.empty()){
        cerr << RED << "substitute_prop_formula 1";
        exit(1);
    }
    if(name[0] == ' '){
        cerr << RED << "substitute_prop_formula 2";
        exit(1);
    }
    if(L->prop_map.count(name)){
        cerr << RED << "substitute_prop_formula 3";
        exit(1);
    }
    
    auto& temp = L->prop_map.at(name);
    vs seq;
    simplified_prop(L, tokenize(temp.first), seq);
    sui indices = temp.second.free();
    cout << YELLOW;
    for(auto& word:seq) cout << word << " ";
    cout << endl << RESET;
    muis p_to_f;
    for(auto& i:indices){
        cout << "P" << sub(i) << ": ";
        cin >> str;
        auto it = L->formula_map.find(str);
        if(it == L->formula_map.end()){
            cerr << RED << "substitute_prop_formula 4";
            exit(1);
        }
        p_to_f[i] = it->second.first;
    }
    
    str = "";
    for(auto& word:seq){
        if(word[0] == 'p'){
            ui index = to_num(word.substr(1));
            if(!belongs_to(index, indices)){
                cerr << RED << "substitute_prop_formula 5";
                exit(1);
            }
            str += p_to_f[index];
        }else str += word;
        str += " ";
    }
    
    formula* F = parse_f2(L, str);
    L->formula_map.emplace(name, make_pair(str, *F));
    coutf << name << ":" << str << " : " << *F << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void use_axiom(s_pl L, ofstream& coutP){
    string f1, a1;// formula and axiom name
    cin >> f1 >> a1;
    if(!L->formula_map.count(f1)){
        cerr << RED << "use_axiom 1";
        exit(1);
    }
    if(!L->axioms.count(a1)){
        cerr << RED << "use_axioms 2";
        exit(1);
    }
    auto temp = new formula(L->formula_map.at(f1).second);
    if(!L->axioms.at(a1)(*temp)){
        cerr << RED << "use_axiom 3";
        exit(1);
    }
    // L->proven_map[f1] = {L->formula_map.at(f1).first, *temp};
    L->proven_map.emplace(f1, make_pair(L->formula_map.at(f1).first, *temp));
    // L->proven_map.insert({f1, make_pair(L->formula_map[f1].first, *temp)});
    coutP << f1 << ":" << L->proven_map.at(f1).first << " : " << L->formula_map.at(f1).second << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void inference_rule(s_pl L, ofstream& coutP){
    string ir1, str, conc;
    cin >> ir1;// name of inference rule;
    if(!L->inference_rules.count(ir1)){
        cerr << RED << "inference_rule 1";
        exit(1);
    }
    getline(cin, str);// name of all premises, name of conclusion
    vs seq = split_string_by_space(str);
    if(seq.empty()){
        cerr << RED << "inference_rule 2";
        exit(1);
    }
    conc = seq.back();
    seq.pop_back();
    for(auto& word:seq) if(!L->proven_map.count(word)){
        cerr << RED << "inference_rule 3";
        exit(1);
    }
    if(L->proven_map.count(conc)){
        cerr << RED << "inference_rule 4";
        exit(1);
    }
    if(!L->formula_map.count(conc)){
        cerr << RED << "inference_rule 5";
        exit(1);
    }
    u_sf prem;
    for(auto& word:seq) prem.insert(L->proven_map.at(word).second);//LOSING ORIGINAL DATA?
    if(!L->inference_rules.at(ir1)(prem, L->formula_map.at(conc).second)){
        cerr << RED << "inference_rule 5";
        exit(1);
    }
    // L->proven_map[conc] = L->formula_map.at(conc);
    L->proven_map.emplace(conc, L->formula_map.at(conc));
    coutP << conc << ":" << L->proven_map.at(conc).first << " : " << L->formula_map.at(conc).second << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}

bool E1(const formula& F){// equality is reflexive
    if(F.index || F.op.size() != 2) return false;
    if(!F.op[0] || !F.op[1]){
        cerr << RED << "E1 1";
        exit(1);
    }
    return *F.op[0] == *F.op[1];
}
bool E2(const formula& F){// variable replacement in formulae
    if(!F.left || !F.right) return false;
    formula& R = *F.right;
    formula& L = *F.left;

    spuiui ass;
    vf_ prev, next = {&L};
    while(!next.empty()){
        prev = std::move(next);
        next.clear();
        for(auto& F1:prev){
            // cerr << RED << "check 1" << RESET;
            // useless = getchar();
            if(!F1){
                cerr << RED << "E2 1";
                exit(1);
            }
            if(F1->left && F1->right){
                next.push_back(F1->left.get());
                next.push_back(F1->right.get());
            }
            else if(F1->left && !F1->right){
                auto& F2 = F1->left;
                // cerr << RED << "check 2" << RESET;
                // useless = getchar();
                if(!F2){
                    cerr << RED << "E2 2";
                    exit(1);
                }
                if(!F2->left && !F2->right && !F2->index && F2->op.size()==2){
                    // cerr << RED << "check 3" << RESET;
                    // useless = getchar();
                    if(!F2->op[0] || !F2->op[1]){
                        cerr << RED << "E2 3";
                        exit(1);
                    }
                    if(F2->op[0]->type != v || F2->op[1]->type != v) return false;
                    ass.insert({F2->op[0]->index, F2->op[1]->index});
                    ass.insert({F2->op[1]->index, F2->op[0]->index});
                }else return false;
            }else return false;
        }
    }

    if(R.index || R.op.size() != 2) return false;
    // cerr << RED << "check 4" << RESET;
    // useless = getchar();
    if(!R.op[0] || !R.op[1]){
        cerr << RED << "E2 4";
        exit(1);
    }
    term& R1 = *R.op[0];
    term& R2 = *R.op[1];

    if(R1.type != f || R2.type != f) return false;
    if(R1.index != R2.index) return false;
    ui n = R1.op.size();
    if(R2.op.size() != n) return false;
    for(ui i=0; i<n; ++i){
        // cerr << RED << "check 5" << RESET;
        // useless = getchar();
        if(!R1.op[i] || !R2.op[i]){
            cerr << RED << "E2 5";
            exit(1);
        }
    }
    for(ui i=0; i<n; ++i){
        if(R1.op[i]->type != v || R2.op[i]->type != v) return false;
        auto it = ass.find({R1.op[i]->index, R2.op[i]->index});
        if(it == ass.end()) return false;
        ass.erase(it);
    }
    return true;
}
bool E3(const formula& F){// variable replacement in relation
    if(!F.left || !F.right) return false;
    formula& R = *F.right;
    formula& L = *F.left;

    spuiui ass;
    vf_ prev, next = {&L};
    while(!next.empty()){
        prev = std::move(next);
        next.clear();
        for(auto& F1:prev){
            if(!F1){
                cerr << RED << "E3 1";
                exit(1);
            }
            if(F1->left && F1->right){
                next.push_back(std::move(F1->left.get()));
                next.push_back(std::move(F1->right.get()));
            }
            else if(F1->left && !F1->right){
                auto& F2 = F1->left;
                if(!F2){
                    cerr << RED << "E3 2";
                    exit(1);
                }
                if(!F2->left && !F2->right && !F2->index && F2->op.size()==2){
                    if(!F2->op[0]){
                        cerr << RED << "E3 3";
                        exit(1);
                    }
                    if(!F2->op[1]){
                        cerr << RED << "E3 4";
                        exit(1);
                    }
                    if(F2->op[0]->type != v || F2->op[1]->type != v) return false;
                    ass.insert({F2->op[0]->index, F2->op[1]->index});
                    ass.insert({F2->op[1]->index, F2->op[0]->index});
                }else return false;
            }else return false;
        }
    }

    if(!R.left || !R.right) return false;
    if(!R.left->left || R.left->right) return false;
    formula& R1 = *R.left->left;
    formula& R2 = *R.right;

    if(R1.left || R2.left || R1.right || R2.right) return false;
    if(R1.index != R2.index) return false;
    ui n = R1.op.size();
    if(R2.op.size() != n) return false;
    for(ui i=0; i<n; ++i){
        if(!R1.op[i] || !R2.op[i]){
            cerr << RED << "E3 5";
            exit(1);
        }
    }
    for(ui i=0; i<n; ++i){
        if(R1.op[i]->type != v || R2.op[i]->type != v) return false;
        auto it = ass.find({R1.op[i]->index, R2.op[i]->index});
        if(it == ass.end()) return false;
        ass.erase(it);
    }
    return true;
}
bool Q1(const formula& F){// Universal instantiation
    if(!F.left || !F.right) return false;
    formula* R = &*F.right;
    formula* L = &*F.left;
    if(!L->left || L->right) return false;
    L = &*L->left;
    if(L->left || !L->right) return false;
    ui index = L->index;
    L = &*L->right;
    term* t = L->substitute(index, *R);
    bool answer = R->substitutable(index, *t);
    delete t;
    return answer;
}
bool Q2(const formula& F){// Existential generalisation
    if(!F.left || !F.right) return false;
    formula* L = &*F.left;
    formula* R = &*F.right;
    if(!L->left || L->right) return false;
    L = &*L->left;

    if(!R->left || R->right) return false;
    R = &*R->left;
    if(R->left || !R->right) return false;
    ui index = R->index;
    R = &*R->right;
    if(!R->left || R->right) return false;
    R = &*R->left;
    term* t = R->substitute(index, *L);
    bool answer = L->substitutable(index, *t);
    delete t;
    return answer;
}
bool PC(const u_sf& prem, const formula& conc){// Propositional Calculus
    u_mfp f_to_p;
    u_mpf p_to_f;
    ui size = 0;
    prop* final = conc.form(f_to_p, p_to_f, size);
    for(auto& F:prem){
        prop* temp = F.form(f_to_p, p_to_f, size);
        temp = new prop(m_up(*temp));
        final = new prop(m_up(*final), m_up(*temp));
    }
    return final->truth();
}
bool QR1(const u_sf& prem, const formula& conc){
    if(prem.size() != 1) return false;
    const formula& L = *prem.begin();
    if(!L.left || !L.right) return false;
    formula* L2 = &*L.right;
    formula* L1 = &*L.left;
    
    if(!conc.left || !conc.right) return false;
    if(*L1 != *conc.left) return false;
    formula* R2 = &*conc.right;
    ui index = R2->index;
    if(R2->left || !R2->right) return false;
    R2 = &*R2->right;
    if(belongs_to(index, R2->bounded())) return false;
    if(belongs_to(index, L1->free())) return false;
    if(!belongs_to(index, R2->free()))
        cerr << RED << "Warning! no such free variable" << endl << RESET;
    return *L2 == *R2;
}
bool QR2(const u_sf& prem, const formula& conc){
    if(prem.size() != 1) return false;
    const formula& L = *prem.begin();
    if(!L.left || !L.right) return false;
    formula* L2 = &*L.right;
    formula* L1 = &*L.left;

    if(!conc.left || !conc.right) return false;
    if(*L2 != *conc.right) return false;
    formula* R1 = &*conc.left;
    ui index = R1->index;
    if(R1->left || !R1->right) return false;
    R1 = &*R1->right;
    if(belongs_to(index, R1->bounded())) return false;
    if(belongs_to(index, L2->free())) return false;
    if(!belongs_to(index, R1->free()))
        cerr << RED << "Warning! no such free variable" << endl << RESET;
    return *L1 == *R1;
}

int main(){
    ofstream coutt("terms.txt");
    ofstream coutf("formulae.txt");
    ofstream coutP("proven.txt");
    ofstream coutp("props.txt"); 
    vui f_arity = {1, 2};// Successor, addition
    vui r_arity = {2};// order
    s_pl L = make_shared<language>(f_arity, r_arity);
    //cout << YELLOW << *L << endl;

    L->axioms["E1"] = E1;
    L->axioms["E2"] = E2;
    L->axioms["E3"] = E3;
    L->axioms["Q1"] = Q1;
    L->axioms["Q2"] = Q2;
    L->inference_rules["PC"] = PC;
    L->inference_rules["QR1"] = QR1;
    L->inference_rules["QR2"] = QR2;
    
    string input = "Hello";
    while(input != "exit"){
        cout << MAGENTA << "ct, cf, c, show_t, show_f, show_p, show_P, dt, df, dp,"
        << "dP, st, sf, sp, rt, rf, rp, spf, ua, ir, exit, load, save:" << RESET;
        cin >> input;
        if(input == "show_t") show_term(L, nullptr);
        if(input == "show_f") show_formula(L, nullptr);
        if(input == "show_p") show_prop(L, nullptr);
        if(input == "show_P") show_proven(L, nullptr);
        if(input == "dt") delete_term(L, coutt);
        if(input == "df") delete_formula(L, coutf);
        if(input == "dp") delete_prop(L, coutp);
        if(input == "dP") delete_proven(L, coutP);
        if(input == "rt") rename_term(L, coutt);
        if(input == "rf") rename_formula(L, coutf);
        if(input == "rp") rename_prop(L, coutp);
        if(input == "ct") create_term(L, coutt);
        if(input == "cf") create_formula(L, coutf);
        if(input == "cp") create_prop(L, coutp);
        if(input == "st") substitute_term(L, coutt);
        if(input == "sf") substitute_formula(L, coutf);
        if(input == "sp") substitute_prop(L, coutp);
        if(input == "spf") substitute_prop_formula(L, coutf);
        if(input == "ua") use_axiom(L, coutP);
        if(input == "ir") inference_rule(L, coutP);
        if(input == "exit") break;
        if(input == "save"){
            ofstream couts("save.txt");
            L->save(couts);
        }
        if(input == "load"){
            ifstream cins("save.txt", ios::app);
            L->load(cins, coutt, coutp, coutf, coutP);
        }
    }
    return 0;
}