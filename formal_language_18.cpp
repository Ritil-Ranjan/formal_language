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
#define u_mu_pfu_pp unordered_map<u_pf, u_pp, formula_ptr_hash, formula_ptr_eq>
#define u_mu_ppu_pf unordered_map<u_pp, u_pf, prop_ptr_hash, prop_ptr_eq>
#define u_mf_u_pp unordered_map<const formula*, u_pp, formula_ptr_hash, formula_ptr_eq>
#define u_mp_u_pf unordered_map<const prop*, u_pf, prop_ptr_hash, prop_ptr_eq>
#define Fbf function<bool(const formula&)>
#define msFbf map<string, Fbf>
#define u_su_pf unordered_set<u_pf, formula_ptr_hash, formula_ptr_eq>
#define Fbu_su_pff function<bool(const u_su_pf&, const formula&)>
#define msFbu_su_pff map<string, Fbu_su_pff>
#define u_sf_ unordered_set<const formula*, formula_ptr_hash, formula_ptr_eq>
#define Fbu_sf_f function<bool(const u_sf_&, const formula&)>
#define msFbu_sf_f map<string, Fbu_sf_f>
#define pbui pair<bool, ui>
#define Fpbuif function<pbui(const formula&)>
#define msFpbuif map<string, Fpbuif>
#define Fpbuiu_sf_f function<pbui(const u_sf_&, const formula&)>
#define msFpbuiu_sf_f map<string, Fpbuiu_sf_f>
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
#define psu_pt pair<string, u_pt>
#define psu_pp pair<string, u_pp>
#define psu_pf pair<string, u_pf>
#define mspsu_pt map<string, psu_pt>
#define mspsu_pp map<string, psu_pp>
#define mspsu_pf map<string, psu_pf>
#define vu_pf vector<u_pf>
#define puivs pair<ui, vs>
#define mspuivs map<string, puivs>
#define puiu_pf pair<ui, u_pf>
#define mspuiu_pf map<string, puiu_pf>
#define puiu_pt pair<ui, u_pt>
#define mspuiu_pt map<string, puiu_pt>
#define ss_ set<string>
#define pvst_ pair<vs, term*>
#define pvsp_ pair<vs, prop*>
#define pvsf_ pair<vs, formula*>
#define pss pair<string, string>
#define ppssu_pt pair<pss, u_pt>
#define msppssu_pt map<string, ppssu_pt>
#define ppssu_pp pair<pss, u_pp>
#define msppssu_pp map<string, ppssu_pp>
#define ppssu_pf pair<pss, u_pf>
#define msppssu_pf map<string, ppssu_pf>
#define ppuisu_pt pair<puis, u_pt>
#define msppuisu_pt map<string, ppuisu_pt>
#define ppuisu_pf pair<puis, u_pf>
#define msppuisu_pf map<string, ppuisu_pf>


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

enum te {c, v, f, g, i, d};
string sub(const ui& num){
    string answer;
    string str = to_string(num);
    vs subs = {"₀", "₁", "₂", "₃", "₄", "₅", "₆", "₇", "₈", "₉"};
    for(auto& ch:str) answer += subs[ch - '0'];
    return answer;
}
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
bool is_num(const string& str){
    for(auto& ch:str) if(ch < '0' || ch > '9') return false;
    return true; 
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
bool is_permutation(const vui& vec){
    size_t n = vec.size();
    
    // A boolean vector to track which numbers we have seen
    // initialized to false
    vb seen(n, false);

    for(unsigned int x : vec){
        // 1. Range Check: Must be between 0 and n-1
        if(x >= n) return false;

        // 2. Duplication Check: If we've seen it before, it's not a permutation
        if(seen[x]) return false;

        // Mark this number as visited
        seen[x] = true;
    }

    // If we passed all checks, it is a permutation
    return true;
}
string join(const vs& seq){
    string answer;
    for(auto& str:seq) answer += (str + " ");
    return answer;
}
string substitute_save(const string& Original, const string& old, const string& New){
    vs seq = split_string_by_space(Original);
    string answer;
    for(auto& str:seq) if(str == old) answer += (New + " ");
    else answer += (str + " ");
    return answer;
}
string substitute_user(const string& Original, const string& old, const string& New){
    vpsb seq = tokenize(Original);
    string answer;
    for(auto& str:seq){
        if(str.first == old) answer += (New + " ");
        else if(str.first == ")" || str.first == "(") answer += str.first;
        else answer += (str.first + " ");
    }
    return answer;
}
/* string substitute_raw(string Original, const string& old, const string& New){// Dangerous because definitions may contain other definitions
//     // If searching for an empty string, return original to avoid infinite loop
//     if (old.empty()) return Original;

//     size_t pos = Original.find(old);

//     while (pos != string::npos) {
//         // Parameters: (start_index, length_to_remove, string_to_insert)
//         Original.replace(pos, old.size(), New);

//         // Move the search position forward by the length of the replacement string
//         // This prevents infinite loops if New contains old
//         pos = Original.find(old, pos + New.size());
//     }

//     return Original;
// }*/
string change_bounded(const string& Original, const string& old, const string& New, ui rank){// problematic in case of nested scoping
    vpsb seq = tokenize(Original);
    ui start;
    for(ui i=0; i<seq.size(); ++i){// find
        if(seq[i].first == "∀"){
            if(i >= seq.size()){
                cerr << RED << "change_bounded 1";
                exit(1);
            }
            if(seq[i+1].first == old){
                if(rank > 1){
                    --rank;
                    continue;
                }
                start = i+1;
                seq[i+1].first = New;
                break;
            }
        }
    }

    for(ui i=start; i<seq.size(); ++i){
        if(seq[i].first == "∀"){
            if(i >= seq.size()){
                cerr << RED << "change_bounded 2";
                exit(1);
            }
            if(seq[i+1].first == old) break;
        }
        if(seq[i].first == old) seq[i].first = New;
    }

    string answer;
    for(auto& word:seq){
        if(word.first != "(" && word.first != ")") answer += " ";
        answer += word.first;
    }
    return answer;
}

class term;
class formula;
class prop;
struct term_hash{ size_t operator()(const term& t) const;};
struct prop_hash{ size_t operator()(const prop& p) const;};
struct formula_hash{ size_t operator()(const formula& f) const;};
struct formula_ptr_eq{ bool operator()(const formula* a, const formula* b) const;};
struct formula_ptr_hash{ size_t operator()(const formula* f) const;};
struct prop_ptr_eq{ bool operator()(const prop* a, const prop* b) const;};
struct prop_ptr_hash{ size_t operator()(const prop* p) const;};
class language{
    public:
    vpuis f_arity;// arity, name
    vpuis r_arity;// arity, name
    msui function_map;// name -> index
    msui relation_map;// name -> index

    vpuis f_custom;// arity, name
    vpuis r_custom;// arity, name
    vpuis iota_arity;// arity(function), name
    msppuisu_pt function_custom;// name -> {{index, save_def}, term} // save_def may contain term names
    msppuisu_pf relation_custom;// name -> {{index, save_def}, formula} // save_def may contain quantifiers, connectives, term and formula names
    msppuisu_pf iota_map;// name -> {{index, save_def}, formula} // save_def may contain quantifiers, connectives, term and formula names
    
    msppssu_pt term_map;// name -> {{user def, save def}, term} // save_def may contain term names
    msppssu_pp prop_map;// name -> {{user def, save def}, prop} // save_def may contain prop names
    msppssu_pf formula_map;// name -> {{user def, save def}, formula} // save_def may contain quantifiers, connectives, term and formula names
    msppssu_pf proven_map;// name -> {{user def, save def}, formula} // save_def may contain quantifiers, connectives, term and formula names
    
    msFpbuif axioms;// name -> condition when a given formula is an axiom
    msFpbuiu_sf_f inference_rules;// name -> {set of premises, conclusion}
    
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
};
vu_pt copy_unique(const vu_pt& container);
// pvst_ parse_t2(const s_pl& L, const string& str);
// pvsf_ parse_f2(const s_pl& L, const string& str);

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
        if(type == g && index >= L->f_custom.size()){
            cerr << RED << "term::term 4";
            exit(1);
        }
        if(type == g && op.size() != L->f_custom[index].first){
            cerr << RED << "term::term 5";
            exit(1);
        }
        if(type == i && index >= L->iota_arity.size()){
            cerr << RED << "term::term 6";
            exit(1);
        }
        if(type == i && op.size() != L->iota_arity[index].first){
            cerr << RED << "term::term 7";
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
    bool operator!=(const term& t) const{ return !(*this == t);}
    term(term&& t) noexcept: op(std::move(t.op)), L(t.L), type(t.type), index(t.index){}
    term& operator=(term&& t) noexcept{
        if(L != t.L){
            cerr << RED << "term::= 1";
            exit(1);
        }
        type = t.type;
        index = t.index;
        op = std::move(t.op);
        return *this;
    }
    explicit operator string() const{
        string answer;
        switch(type){
            case d: return "d" + sub(index) + " ";
            case v: return "v" + sub(index) + " ";
            case c: return "c" + sub(index) + " ";
            case i:{
                answer = "i";
                break;
            }
            case f:{
                answer = "f";
                break;
            }
            case g: answer = "g";
        }
        answer += (sub(index) + " ");
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "term::string 1";
                exit(1);
            }   
            answer += string(*Term);
        }
        return answer;
    }
    friend ostream& operator<<(ostream& os, const term& obj){
        os << string(obj);
        return os;
    }
    string fancy() const{
        string answer;
        string Type;
        switch(type){
            case d: return "d" + sub(index) + " ";
            case v: return "v" + sub(index) + " ";
            case c: return "c" + sub(index) + " ";
            case i: Type = "i";
            case g: if(Type != "i") Type = "g";
            case f:{
                if(Type != "i" && Type != "g") Type = "f";
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::fancy() 1";
                        exit(1);
                    }
                }
                if(op.size() == 2) return "(" + op[0]->fancy() + Type + sub(index) + op[1]->fancy() + ")";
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
    vs save_def() const{
        vs answer;
        switch(type){
            case d: return {"d" + to_string(index)};
            case v: return {"v" + to_string(index)};
            case c: return {"c" + to_string(index)};
            case i: {
                answer = {"i" + to_string(index)};
                break;
            }
            case f:{
                answer = {"f" + to_string(index)};
                break;
            }
            case g: answer = {"g" + to_string(index)};
        }
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "term::vs 1";
                exit(1);
            }   
            for(auto& str:Term->save_def()) answer.push_back(str);
        }
        return answer;
    }

    sui free() const{
        switch(type){
            case d:
            case c: return {};
            case v: return {index};
            case i:
            case g:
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
            case d:
            case c:{
                if(!op.empty()){
                    cerr << RED << "term::valid 2";
                    exit(1);
                }
                return;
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
                return;
            }
            case i:{
                if(index >= L->iota_arity.size()){
                    cerr << RED << "term::valid 6";
                    exit(1); 
                }
                if(op.size() != L->iota_arity[index].first){
                    cerr << RED << "term::valid 7";
                    exit(1);
                }
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::valid 8";
                        exit(1);
                    }
                    Term->valid();
                }
                return;
            }
            case g:{
                if(index >= L->f_custom.size()){
                    cerr << RED << "term::valid 9";
                    exit(1); 
                }
                if(op.size() != L->f_custom[index].first){
                    cerr << RED << "term::valid 10";
                    exit(1);
                }
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::valid 11";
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
            case v: if(v_index == index) return new term(T);
            case d:
            case c: return new term(L, type, index);
            case i:
            case g:
            case f:{
                vu_pt new_op;
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::substitute 1";
                        exit(1); 
                    }
                    new_op.push_back(u_pt(Term->substitute(v_index, T)));
                }
                return new term(L, type, index, std::move(new_op));
            }
        }
        return nullptr;
    }
    term* dummy_substitute(const ui& d_index, const term& T) const{
        switch(type){
            case d: if(d_index == index) return new term(T);
            case v:
            case c: return new term(L, type, index);
            case i:
            case g:
            case f:{
                vu_pt new_op;
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "term::dummy_substitute 1";
                        exit(1); 
                    }
                    new_op.push_back(u_pt(Term->substitute(d_index, T)));
                }
                return new term(L, type, index, std::move(new_op));
            }
        }
        return nullptr;
    }
    void change_free(const ui& old, const ui& New){
        if(type == v && index == old) index = New;
        if(type == f || type == g || type == i) for(auto& Term:op){
            if(!Term){
                cerr << RED << "term::change_free 1";
                exit(1);
            }
            Term->change_free(old, New);
        }
    }
    ui unused1() const{// larger(not taking iota function into account)
        if(type == c || type == d) return 0;
        if(type == v) return 1 + index;
        ui answer = 0;
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "term::unused1 1";
                exit(1);
            }   
            answer = max(answer, Term->unused1());
        }
        return answer;
    }
    ui unused2() const{// smaller(not taking iota function into account)
        ui answer = 0;
        auto temp = free();
        while(belongs_to(answer, temp)) ++answer;
        return answer;
    }
    void unfold(){
        if(type != g) return;
        if(index >= L->f_custom.size()){
            cerr << RED << "term::unfold 1";
            exit(1);
        }
        string name = L->f_custom[index].second;
        auto it = L->function_custom.find(name);
        if(it == L->function_custom.end()){
            cerr << RED << "term::unfold 2";
            exit(1);
        }

        term* answer = new term(*it->second.second);
        term* temp;
        for(ui i=0; i<op.size(); ++i){
            if(!op[i]){
                cerr << RED << "term::unfold 3";
                exit(1);
            }
            temp = answer->dummy_substitute(i, *op[i]);
            delete answer;
            answer = temp;
        }
        swap(*this, *answer);
        delete answer;
    }
    bool operator==(const ui& i){// variable index
        if(type != v) return false;
        if(index != i) return false;
        return true;
    }
    bool operator!=(const ui& i){ return !(*this == i);}// variable index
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
            if(right){
                switch(index){
                    case 0: return left->truth(temp) || right->truth(temp);
                    case 1: return left->truth(temp) && right->truth(temp);
                    case 2: return !left->truth(temp) || right->truth(temp);
                    case 3: return left->truth(temp) == right->truth(temp);
                    default:{
                        cerr << RED << "prop::truth 1";
                        exit(1);
                    }
                }
            }
            return !left->truth(temp);
        }
        if(temp.find(index) == temp.end()){
            cerr << RED << "prop::truth 2";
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
    prop(prop&& p) noexcept:left(std::move(p.left)), right(std::move(p.right)), index(p.index){}
    prop& operator=(prop&& p) noexcept{
        left = std::move(p.left);
        right = std::move(p.right);
        index = p.index;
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
    bool operator!=(const prop& P) const{ return !(*this == P);}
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
    bool simplified() const{// redundant
        if(!left) return true;
        if(!left->simplified()) return false;
        if(!right) return true;
        if(index) return false;
        return right->simplified();

    }
    void simplify(){// redundant
        if(left) left->simplify();
        if(right) right->simplify();
        if(!left || !index) return;
        switch(index){
            case 1:{
                prop* p1 = new prop(std::move(left));
                prop* p2 = new prop(std::move(right));
                prop* p3 = new prop(u_pp(p1), u_pp(p2));
                right = nullptr;
                left = u_pp(p3);
                index = 0;
                return;
            }
            case 2:{
                prop* p1 = new prop(std::move(left));
                left = u_pp(p1);
                index = 0;
                return;
            }
            case 3:{// ¬(¬left ∨ right) ∨ ¬(left ∨ ¬right)
                prop P1 = *left;
                prop P2 = *right;
                prop* p1 = new prop(std::move(left));// ¬left
                prop* p2 = new prop(u_pp(p1), std::move(right));// ¬left ∨ right
                prop* p3 = new prop(u_pp(p2));// ¬(¬left ∨ right)
                prop* p4 = new prop(u_pp(&P2));// ¬right
                prop* p5 = new prop(u_pp(&P1), u_pp(p4));// left ∨ ¬right
                prop* p6 = new prop(u_pp(p5));// ¬(left ∨ ¬right)
                left = u_pp(p3);
                right = u_pp(p6);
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
            prop* answer = new prop(u_pp(L), u_pp(R));
            answer->index = index;
            return answer;
        }
        if(left){
            prop* L = left->substitute(old, P);
            return new prop(u_pp(L));
        }
        if(index == old){
            prop* temp = new prop(P);
            return temp;
        }
        return new prop(old);
    }
};

class formula{
    const s_pl L;
  public:
    bool quantifier;// false for ∀ and ¬ and predefined relations; true for ∃ and ∃! and user-defined relations
    vu_pt op;
    ui index;// 1 in case of ∧, 2 in case of ⇒, 3 in case of ⇔
    u_pf left;// nullptr in case of ∀ and ∃
    u_pf right;// nullptr in case of ¬ and ∃!
    formula(formula&& f) noexcept: L(f.L), op(std::move(f.op)), index(f.index),
    left(std::move(f.left)), right(std::move(f.right)), quantifier(f.quantifier){}
    formula& operator=(formula&& f) noexcept{
        if(L != f.L){
            cerr << RED << "formula::= 1";
            exit(1);
        }
        quantifier = f.quantifier;
        op = std::move(f.op);
        index = f.index;
        left = std::move(f.left);
        right = std::move(f.right);
        return *this;
    }
    formula(const s_pl L, vu_pt operands = {}, const ui& index = 0, bool q = false):
    L(L), index(index), left(nullptr), right(nullptr), op(std::move(operands)), quantifier(q){
        if(!L){
            cerr << RED << "formula::formula 1";
            exit(1);
        }
        if(!q && index >= L->r_arity.size()){
            cerr << RED << "formula::formula 2";
            exit(1);
        }
        if(!q && op.size() != L->r_arity[index].first){
            cerr << RED << "formula::formula 3";
            exit(1);
        }
        if(q && index >= L->r_custom.size()){
            cerr << RED << "formula::formula 4";
            exit(1);
        }
        if(q && op.size() != L->r_custom[index].first){
            cerr << RED << "formula::formula 5";
            exit(1);
        }
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::formula 6";
                exit(1);
            }
        }
    }
    formula(const s_pl L, u_pf right1 = nullptr, const ui& index = 0, u_pf left1 = nullptr, bool q = false):
    L(L), op(), index(index), left(std::move(left1)), right(std::move(right1)), quantifier(q){
        if(!L){
            cerr << RED << "formula::formula 5";
            exit(1);
        }
    }
    bool operator==(const formula& F) const{
        if(quantifier != F.quantifier) return false;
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
    bool operator!=(const formula& F) const{ return !(*this == F);}
    explicit operator string() const{
        if(!right){
            if(left){
                if(!quantifier) return "\u00AC" + string(*left);
                return "\u2203!v" + sub(index) + string(*right);
            }else{
                string answer = quantifier? "S": "R";
                answer += (sub(index) + " ");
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
        if(!left){
            if(quantifier) return "\u2203v" + sub(index) + string(*right);
            return "\u2200v" + sub(index) + string(*right);
        }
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
    vs save_def() const{
        vs answer;
        if(!right){
            if(left){
                if(!quantifier){
                    answer =  {"\u00AC"};
                    for(auto& str:left->save_def()) answer.push_back(str);
                    return answer;
                }
                answer = {"\u2203!", "v" + to_string(index)};
                for(auto& str:right->save_def()) answer.push_back(str);
                return answer;
            }else{
                answer = {"R" + to_string(index)};
                if(quantifier) answer[0][0] = 'S';
                for(auto& Term:op){
                    if(!Term){
                        cerr << RED << "formula::string 1";
                        exit(1);
                    }
                    for(auto& str:Term->save_def()) answer.push_back(str);
                }
                return answer;
            }
        }
        if(!left){
            if(quantifier){
                answer = {"\u2203", "v" + to_string(index)};
                for(auto& str:right->save_def()) answer.push_back(str);
                return answer;
            } 
            answer = {"\u2200", "v" + to_string(index)};
            for(auto& str:right->save_def()) answer.push_back(str);
            return answer;
        }
        switch(index){
            case 0: answer = {"\u2228"}; break;
            case 1: answer = {"\u2227"}; break;
            case 2: answer = {"\u21D2"}; break;
            case 3: answer = {"\u21D4"}; break;
            default: cerr << RED << "formula::string 1"; exit(1);
        }
        for(auto& str:left->save_def()) answer.push_back(str);
        for(auto& str:right->save_def()) answer.push_back(str);
        return answer;
    }
    friend ostream& operator<<(ostream& os, const formula& obj){
        os << string(obj);
        return os;
    }
    string fancy() const{
        if(!right){
            if(left){
                if(!quantifier) return "\u00AC" + left->fancy();
                return "\u2203!v" + sub(index) + "(" + left->fancy() + ")";
            }else{
                if(op.size() == 2){
                    if(!op[0] || !op[1]){
                        cerr << RED << "formula::string 1";
                        exit(1);
                    }
                    string symbol = "R";
                    if(quantifier) symbol = "S";
                    else if(index == 0) symbol = "=";
                    else if(index == 1) symbol = "∈";
                    // string symbol = index ? "R" + sub(index) : "=";
                    return "(" + op[0]->fancy() + symbol + op[1]->fancy() + ")";
                }
                string answer = quantifier ? "S" : "R";
                answer += (sub(index) + "(");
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
        if(!left){
            if(quantifier) return "\u2203v" + sub(index) + "(" + right->fancy() + ")";
            return "\u2200v" + sub(index) + "(" + right->fancy() + ")";
        }
        if(index == 1) "(" + left->fancy() + "\u2227" + right->fancy() + ")";
        if(index == 2) "(" + left->fancy() + "\u21D2" + right->fancy() + ")";
        if(index == 3) "(" + left->fancy() + "\u21D4" + right->fancy() + ")";
        return "(" + left->fancy() + "\u2228" + right->fancy() + ")";
    }
    ui unused1(ui answer = 0) const{// larger
        if(left) answer = max(answer, left->unused1());
        if(right) answer = max(answer, right->unused1());
        if(!left && right) answer = max(answer, index + 1);
        if(left && !right && quantifier) answer = max(answer, index + 1);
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
        swap(a.quantifier, b.quantifier);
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
        auto it = answer.find(index);
        if(it != answer.end()){
            if(left && !right && quantifier) answer.erase(it);
            else if(!left && right) answer.erase(it);
        }
        return answer;
    }
    sui bounded() const{
        sui answer;
        if(left) for(auto& i:left->bounded()) answer.insert(i);
        if(right) for(auto& i:right->bounded()) answer.insert(i);
        if(!left && right) answer.insert(index);
        else if(left && !right && quantifier) answer.insert(index);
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
            if(index >= L->r_custom.size()){
                cerr << RED << "formula::valid 3";
                exit(1);
            }
            if(op.size() != L->r_arity[index].first){
                cerr << RED << "formula::valid 4";
                exit(1);
            }
            for(auto& Term:op){
                if(!Term){
                    cerr << RED << "formula::valid 5";
                    exit(1);
                }
                Term->valid();
            }
            return;
        }
    }    
    void change_free(const ui& old, const ui& New){// replaces all free occurences of a particular variable without error
        if(left){
            if(right) right->change_free(old, New);
            else{
                if(!quantifier) left->change_free(old, New);
                else if(index != old && index != New) left->change_free(old, New);
            }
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
            if(right){
                left->change_bounded(old, New);
                right->change_bounded(old, New);
                return;
            }
            if(!quantifier) left->change_bounded(old, New);
            else if(index == old){
                if(belongs_to(New, free())){// If New is free variable then making old to New will lose truth.
                    cerr << RED << "formula::change_bounded 1";
                    exit(1);
                }
                index = New;
                left->change_free(old, New);
            }// 'ELSE' has been dropped here to account for nested scoping
            left->change_bounded(old, New);
            return;
        }
        if(right){
            if(index == old){
                if(belongs_to(New, free())){// If New is free variable then making old to New will lose truth.
                    cerr << RED << "formula::change_bounded 2";
                    exit(1);
                }
                index = New;
                right->change_free(old, New);
            }// 'ELSE' has been dropped here to account for nested scoping
            right->change_bounded(old, New);
        }
    }
    void change_bounded(const ui& old, const ui& New, ui& rank){
        if(!rank) return;
        if(left){
            if(right){
                left->change_bounded(old, New, rank);
                right->change_bounded(old, New, rank);
                return;
            }
            if(!quantifier) left->change_bounded(old, New, rank);
            else if(index == old){
                if(belongs_to(New, free())){// If New is free variable then making old to New will lose truth.
                    cerr << RED << "formula::change_bounded 1";
                    exit(1);
                }
                if(rank) --rank;
                if(!rank){
                    index = New;
                    left->change_free(old, New);
                }
            }// 'ELSE' has been dropped here to account for nested scoping
            left->change_bounded(old, New, rank);
            return;
        }
        if(right){
            if(index == old){
                if(belongs_to(New, free())){// If New is free variable then making old to New will lose truth.
                    cerr << RED << "formula::change_bounded 2";
                    exit(1);
                }
                if(rank) --rank;
                if(!rank){
                    index = New;
                    right->change_free(old, New);        
                }
            }// 'ELSE' has been dropped here to account for nested scoping
            right->change_bounded(old, New, rank);
        }
    }
    formula(const formula& F): index(F.index), L(F.L), op(copy_unique(F.op)), quantifier(F.quantifier){
        if(F.left) left = m_uf(*F.left);
        if(F.right) right = m_uf(*F.right);
    }
    formula& operator=(formula F){
        swap(*this, F);
        return *this;
    }
    formula* substitute(const ui& old, const term& T) const{
        if(left){
            if(!right && quantifier && index == old) return new formula(*this);
            formula* new_left = left->substitute(old, T);
            if(right){
                formula* new_right = right->substitute(old, T);
                return new formula(L, u_pf(new_right), index, u_pf(new_left));
            }
            return new formula(L, nullptr, index, u_pf(new_left), quantifier);
        }
        if(right){
            if(index == old) return new formula(*this);
            formula* new_right = right->substitute(old, T);
            formula* answer = new formula(L, u_pf(new_right), index);
            answer->quantifier = quantifier;
            return answer;
        }
        vu_pt new_op;
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::substitute 1";
                exit(1);
            }
            new_op.push_back(u_pt(Term->substitute(old, T)));
        }
        return new formula(L, std::move(new_op), index);
    }
    bool substitutable(const ui& old, const term& T) const{//CHECK ONCE
        if(left){
            if(!right && quantifier){
                if(!belongs_to(old, free())) return true;
                if(belongs_to(index, T.free())) return false;
                return left->substitutable(old, T);
            } 
            if(!left->substitutable(old, T)) return false;
            if(right) return right->substitutable(old, T);
        }
        if(!right) return true;
        if(!belongs_to(old, free())) return true;
        if(belongs_to(index, T.free())) return false;
        return right->substitutable(old, T);
    }
    void normalize(){// remove nested scoping of same variable except folded iota function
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
    
    prop* form(u_mf_u_pp& f_to_p, u_mp_u_pf& p_to_f, ui& size) const{// must have exist removed
        if(!exist_removed()){
            cerr << RED << "formula::form 1";
            exit(1);
        }
        if(left){// initially size = 0 and both maps are empty
            prop* left_p = left->form(f_to_p, p_to_f, size);
            if(right){
                prop* right_p = right->form(f_to_p, p_to_f, size);
                prop* answer = new prop(u_pp(left_p), u_pp(right_p));
                answer->index = index;
                return answer;
            }
            return new prop(u_pp(left_p));
        }
        auto it = f_to_p.find(this);
        if(it != f_to_p.end()) return new prop(*it->second);
        auto temp = new formula(*this);
        f_to_p.emplace(this, u_pp(new prop(size)));
        p_to_f.emplace(f_to_p.at(this).get(), u_pf(temp));
        ++size;//Check above for memory leak, error and optimisation
        return new prop(*f_to_p.at(this));
    }
    bool simplified() const{// redundant
        if(left && !left->simplified()) return false;
        if(right && !right->simplified()) return false;
        if(left && right) return index == 0;
        return true;
    }
    void simplify(){// redundant
        if(left) left->simplify();
        if(right) right->simplify();
        if(!left || !right || !index) return;
        // if(quantifier){
        //     cerr << RED << "formula::simplified 1";
        //     exit(1);
        // }
        switch(index){
            case 1:{
                formula* f1 = new formula(L, nullptr, 0, std::move(left));
                formula* f2 = new formula(L, nullptr, 0, std::move(right));
                formula* f3 = new formula(L, u_pf(f2), 0, u_pf(f1));
                right = nullptr;
                left = u_pf(f3);
                index = 0;
                return;
            }
            case 2:{
                formula* f1 = new formula(L, nullptr, 0, std::move(left));
                left = u_pf(f1);
                index = 0;
                return;
            }
            case 3:{// ¬(¬left ∨ right) ∨ ¬(left ∨ ¬right)
                formula* f7 = new formula(*left);
                formula* f8 = new formula(*right);
                formula* f1 = new formula(L, nullptr, 0, std::move(left));// ¬left
                formula* f2 = new formula(L, std::move(right), 0, u_pf(f1));// ¬left ∨ right
                formula* f3 = new formula(L, nullptr, 0, u_pf(f2));// ¬(¬left ∨ right)
                formula* f4 = new formula(L, nullptr, 0, u_pf(f7));// ¬right
                formula* f5 = new formula(L, u_pf(f4), 0, u_pf(f8));// left ∨ ¬right
                formula* f6 = new formula(L, nullptr, 0, u_pf(f5));// ¬(left ∨ ¬right)
                left = u_pf(f3);
                right = u_pf(f6);
                index = 0;
                return;
            }
            default:{
                cerr << RED << "formula::simplify 2";
                exit(1);
            }
        }
    }
    term* substitute(const ui& old, const formula& F) const{//CHECK ONCE
        if(L != F.L) return nullptr;
        if(quantifier != F.quantifier) return nullptr;
        if(index != F.index) return nullptr;
        
        if(left){
            if(!F.left) return nullptr;
            if(quantifier){
                // if(index == old){
                //     if(*this != F) return nullptr;
                //     return new term(L, v, index);
                // }
                if(right || F.right){
                    cerr << RED << "formula::substitute 4";
                    exit(1);
                }
                
                // if(F.index != index) return nullptr;
                return left->substitute(old, *F.right);
            }

            term* L_ = left->substitute(old, *F.left);
            
            if(!L_) return nullptr;
            if(right){
                if(!F.right){
                    delete L_;
                    return nullptr;
                }
                term* R_ = right->substitute(old, *F.right);
                if(!R_ || *L_ == *R_ || L_->type == d){
                    delete L_;
                    return R_;
                }
                if(R_->type == d){
                    delete R_;
                    return L_;
                }
                delete L_;
                delete R_;
                
                return nullptr;
            }
            if(!F.right){
                delete L_;
                return nullptr;
            }
            
            return L_;
        }
        if(F.left) return nullptr;

        if(right){
            if(!F.right) return nullptr;
            // if(index == old){
            //     if(*this != F) return nullptr;
            //     return new term(L, v, index);
            // }
            // if(F.index != index) return nullptr;
            
            return right->substitute(old, *F.right);
        }
        if(F.right) return nullptr;

        // if(index != F.index) return nullptr;
        if(op.size() != F.op.size()) return nullptr;
        // term* dummy = new term(L, v, old);
        term* answer = nullptr;
        for(ui i=0; i<op.size(); ++i){
            
            if(!op[i]){
                cerr << RED << "formula::substitute 5";
                exit(1);
            }
            if(!F.op[i]){
                cerr << RED << "formula::substitute 6";
                exit(1);
            }
            // if(*F.op[i] == old){
            //     // delete dummy;
            //     delete answer;
            //     return nullptr;
            // }
            if(*op[i] != old && *op[i] != *F.op[i]){
                // delete dummy;
                delete answer;
                return nullptr;
            }
            if(*op[i] == old){
                if(answer && *answer != *F.op[i]){
                    // delete dummy;
                    delete answer;
                    return nullptr;
                }
                if(!answer && *F.op[i] != old) answer = new term(*F.op[i]);
            }
            
        }
        // delete dummy;
        if(answer) return answer;
        return new term(L, d);
    }
    void remove_exist(ui& rank){
        if(!rank) return;
        if(right && !left && quantifier){
            --rank;
            left->remove_exist(rank);
            formula* f1 = new formula(L, nullptr, 0, std::move(right));
            formula* f2 = new formula(L, u_pf(f1), index);
            left = u_pf(f2);
            right = nullptr;
            quantifier = false;
            index = 0;
            return;
        }
        if(left) left->remove_exist(rank);// cant place these 2 lines above the if block because that
        if(right) right->remove_exist(rank);// would break the ranking system
    }
    void remove_unique(ui& rank){// (¬∀x ¬φ(x)) ∧ ∀x∀y(φ(x) ∧ φ(y) ⇒ x=y), y may get nested scope
        if(!rank) return;
        if(left && !right && quantifier){
            --rank;
            left->remove_unique(rank);
            formula* f1 = new formula(*left);// φ(x)
            formula* f2 = new formula(*left);// φ(x)
            ui new_index = unused1();// y
            f2->change_free(index, new_index);// φ(y)
            f1 = new formula(L, u_pf(f2), 1, u_pf(f1));// φ(x) ∧ φ(y)
            
            term* t1 = new term(L, v, index);// x
            term* t2 = new term(L, v, new_index);// y
            vu_pt op;
            op.push_back(u_pt(t1));
            op.push_back(u_pt(t2));
            f2 = new formula(L, std::move(op));// x = y
            f2 = new formula(L, u_pf(f2), 2, u_pf(f1));// φ(x) ∧ φ(y) ⇒ x=y
            f2 = new formula(L, u_pf(f2), new_index);// ∀y(φ(x) ∧ φ(y) ⇒ x=y)
            f2 = new formula(L, u_pf(f2), index);// ∀x∀y(φ(x) ∧ φ(y) ⇒ x=y)

            f1 = new formula(L, nullptr, 0, std::move(left));// ¬φ(x)
            f1 = new formula(L, u_pf(f1), index);// ∀ ¬φ(x)
            f1 = new formula(L, nullptr, 0, u_pf(f1));// ¬∀ ¬φ(x)
            left = u_pf(f1);
            right = u_pf(f2);
            index = 1;
            quantifier = false;
            return;
        }
        if(left) left->remove_unique(rank);
        if(right) right->remove_unique(rank);
    }
    void remove_all_quantifiers(){// y may get nested scope
        if(right && !left && quantifier){// remove ∃
            left->remove_all_quantifiers();
            formula* f1 = new formula(L, nullptr, 0, std::move(right));
            formula* f2 = new formula(L, u_pf(f1), index);
            left = u_pf(f2);
            right = nullptr;
            quantifier = false;
            index = 0;
            return;
        }
        if(left && !right && quantifier){// remove ∃!
            left->remove_all_quantifiers();
            formula* f1 = new formula(*left);// φ(x)
            formula* f2 = new formula(*left);// φ(x)
            ui new_index = unused1();// y
            f2->change_free(index, new_index);// φ(y)
            f1 = new formula(L, u_pf(f2), 1, u_pf(f1));// φ(x) ∧ φ(y)
            
            term* t1 = new term(L, v, index);// x
            term* t2 = new term(L, v, new_index);// y
            vu_pt op;
            op.push_back(u_pt(t1));
            op.push_back(u_pt(t2));
            f2 = new formula(L, std::move(op));// x = y
            f2 = new formula(L, u_pf(f2), 2, u_pf(f1));// φ(x) ∧ φ(y) ⇒ x=y
            f2 = new formula(L, u_pf(f2), new_index);// ∀y(φ(x) ∧ φ(y) ⇒ x=y)
            f2 = new formula(L, u_pf(f2), index);// ∀x∀y(φ(x) ∧ φ(y) ⇒ x=y)

            f1 = new formula(L, nullptr, 0, std::move(left));// ¬φ(x)
            f1 = new formula(L, u_pf(f1), index);// ∀ ¬φ(x)
            f1 = new formula(L, nullptr, 0, u_pf(f1));// ¬∀ ¬φ(x)
            left = u_pf(f1);
            right = u_pf(f2);
            index = 1;
            quantifier = false;
            return;
        }
        if(left) left->remove_all_quantifiers();
        if(right) right->remove_all_quantifiers();
    }
    bool exist_removed() const{
        if(left && !left->exist_removed()) return false;
        if(right && !right->exist_removed()) return false;
        return !quantifier || (!left && !right);
    }
    void dummy_substitute(const ui& d_index, const term& T){
        if(left) left->dummy_substitute(d_index, T);
        if(right) right->dummy_substitute(d_index, T);
        for(ui i=0; i<op.size(); ++i){
            if(!op[i]){
                cerr << "formula::dummy_substitute 1";
                exit(1);
            }
            if(op[i]->type == d && op[i]->index == d_index){
                term* temp = new term(T);
                swap(*op[i], *temp);// check for errors
                delete temp;
            }
        }
    }
    void unfold_relation(){// CHECK ONCE
        if(!quantifier || left || right) return;// must be user-defined relation
        if(index >= L->r_custom.size()){
            cerr << RED << "formula::unfold_relation 1";
            exit(1);
        }
        string name = L->r_custom[index].second;
        auto it = L->relation_custom.find(name);
        if(it == L->relation_custom.end()){
            cerr << RED << "formula::unfold_relation 2";
            exit(1);
        }
        if(!it->second.second){
            cerr << RED << "formula::unfold_relation 3";
            exit(1);
        }

        formula* F = new formula(*it->second.second);
        ui curr = 0;
        sui temp = free();
        for(auto& i:F->bounded()){
            while(belongs_to(curr, temp)) ++curr;
            F->change_bounded(i, curr);
            ++curr;
        }
        for(ui i=0; i<op.size(); ++i) F->dummy_substitute(i, *op[i]);        
        swap(*this, *F);
        delete F;
    }
    void remove_relation(ui& rank, const ui& s_index){
        if(!rank) return;
        if(quantifier && !left && !right && index == s_index){
            --rank;
            if(!rank) unfold_relation();
        }
        if(left) left->remove_relation(rank, s_index);
        if(right) right->remove_relation(rank, s_index);
    }
    void remove_function(ui& rank, const ui& g_index){
        if(!rank) return;
        for(ui i=0; i<op.size(); ++i){
            if(!rank) return;
            if(!op[i]){
                cerr << "formula::remove_function 1";
                exit(1);
            }
            if(op[i]->type == g && op[i]->index == g_index){
                --rank;
                if(!rank) op[i]->unfold();
            }
        }
        if(left) left->remove_function(rank, g_index);
        if(right) right->remove_function(rank, g_index);
    }
    void unfold_iota(const ui& op_index, ui& z){// *this = Ψ(iota_term, y)
        if(op.size() <= op_index){
            cerr << RED << "formula::unfold_iota 1";
            exit(1);
        }
        if(!op[op_index]){
            cerr << RED << "formula::unfold_iota 2";
            exit(1);
        }
        if(op[op_index]->type != i){
            cerr << RED << "formula::unfold_iota 3";
            exit(1);
        }
        if(L->iota_arity.size() <= op_index){
            cerr << RED << "formula::unfold_iota 4";
            exit(1);
        }
        if(L->iota_arity[op_index].first != op.size()){
            cerr << RED << "formula::unfold_iota 5";
            exit(1);
        }
        string name = L->iota_arity[op_index].second;
        auto it = L->iota_map.find(name);
        if(it == L->iota_map.end()){
            cerr << "formula::unfold_iota 6";
            exit(1);
        }

        formula* temp = new formula(*it->second.second);// ∃! u (Φ(u, d1))
        ui u = temp->index;
        formula* Φ2 = new formula(*temp->left);// Φ(u, d1)
        Φ2->change_bounded(u, z);// Φ(z, d1)
        formula* Φ1 = std::move(temp->left).get();// Φ(u, d1)
        delete temp;

        for(ui i=0; i<op.size(); ++i){
            if(!op[i]){
                cerr << RED << "formula::unfold_iota 7";
                exit(1);
            }
            if(i == op_index) continue;// z or u will be untouched
            Φ1->dummy_substitute(i, *op[i]);// Φ(u, y)
            Φ2->dummy_substitute(i, *op[i]);// Φ(z, y)
        }
        formula* Ψ = new formula(L, std::move(op), index, quantifier);// Ψ(iota_term, y)
        Ψ->op[op_index] = u_pt(new term(L, v, u));// Ψ(u, y)
        op.clear();

        term* t1 = new term(L, v, u); // u
        term* t2 = new term(L, v, z); // z
        vu_pt temp2;
        temp2.emplace_back(t2);
        temp2.emplace_back(t1);
        formula* f1 = new formula(L, std::move(temp2), 0);// z = u
        f1 = new formula(L, u_pf(f1), 2, u_pf(Φ2));// Φ(z, y) ⇒ z = u
        f1 = new formula(L, u_pf(f1), z, nullptr);// ∀y (Φ(z, y) ⇒ z = u)
        f1 = new formula(L, u_pf(f1), 1, u_pf(Φ1));// Φ(u, y) ∧ ∀y (Φ(z, y) ⇒ z = u)
        f1 = new formula(L, u_pf(Ψ), 1, u_pf(f1));// Φ(u, y) ∧ ∀y (Φ(z, y) ⇒ z = u) ∧ Ψ(u, y)
        right = u_pf(f1);
        index = u;
        quantifier = true;
    }
    void remove_iota(ui& rank, const ui& i_index, ui& z){//z will be unused1() of original formula
        if(!rank) return;
        for(ui i=0; i<op.size(); ++i){
            if(!rank) return;
            if(!op[i]){
                cerr << "formula::remove_iota 1";
                exit(1);
            }
            if(op[i]->type == i && op[i]->index == i_index){
                --rank;
                if(!rank) unfold_iota(i, z);
            }
        }
        if(left) left->remove_iota(rank, i_index, z);
        if(right) right->remove_iota(rank, i_index, z);
    }

    bool is_neg() const{
        if(right) return false;
        if(!left) return false;
        if(quantifier) return false;
        return true;
    }
    bool is_for_all() const{
        if(left) return false;
        if(!right) return false;
        if(quantifier) return false;
        return true;
    }
    bool is_exists() const{
        if(left) return false;
        if(!right) return false;
        if(!quantifier) return false;
        return true;
    }
    bool is_unique() const{
        if(right) return false;
        if(!left) return false;
        if(!quantifier) return false;
        return true;
    }
    bool is_or() const{
        if(!left) return false;
        if(!right) return false;
        if(index) return false;
        return true;
    }
    bool is_and() const{
        if(!left) return false;
        if(!right) return false;
        if(index != 1) return false;
        return true;
    }
    bool is_imply() const{
        if(!left) return false;
        if(!right) return false;
        if(index != 2) return false;
        return true;
    }
    bool is_iff() const{
        if(!left) return false;
        if(!right) return false;
        if(index != 3) return false;
        return true;
    }
    bool is_rel() const{
        if(left) return false;
        if(right) return false;
        if(quantifier) return false;
        return true;
    }
};

bool prop_ptr_eq::operator()(const prop* a, const prop* b) const{
    return *a == *b;
}
size_t prop_ptr_hash::operator()(const prop* p) const{
    return prop_hash{}(*p);   // dereference
}
bool formula_ptr_eq::operator()(const formula* a, const formula* b) const{
    return *a == *b;
}
size_t formula_ptr_hash::operator()(const formula* f) const{
    return formula_hash{}(*f);   // dereference
}
size_t term_hash::operator()(const term& t) const{
    size_t h = 0;
    hash_combine(h, std::hash<int>()(t.type));
    hash_combine(h, std::hash<unsigned>()(t.index));
    for(const auto& sub: t.op) hash_combine(h, operator()(*sub));
    return h;
}
size_t prop_hash::operator()(const prop& p) const{
    size_t h = 0;
    hash_combine(h, std::hash<unsigned>()(p.index));
    if(p.left) hash_combine(h, operator()(*p.left));
    if(p.right) hash_combine(h, operator()(*p.right));
    return h;
}
size_t formula_hash::operator()(const formula& f) const{
    size_t h = 0;
    hash_combine(h, std::hash<bool>()(f.quantifier));
    hash_combine(h, std::hash<unsigned>()(f.index));
    if(f.left) hash_combine(h, operator()(*f.left));
    if(f.right) hash_combine(h, operator()(*f.right));
    for(const auto& sub: f.op) hash_combine(h, term_hash{}(*sub));
    return h;
}

void remove_polish_term(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    // may contain brackets, function names and term names
    if(start >= size) return;
    while(curr < size){// recursion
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
    while(curr < end){// unary function(predefined, user-defined and iota)
        auto itf = L->function_map.find(seq[curr].first);
        auto itg = L->function_custom.find(seq[curr].first);
        auto iti = L->iota_map.find(seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 1)
        || (itg != L->function_custom.end() && L->f_custom[itg->second.first.first].first == 1)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.first.first].first == 1)){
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
    while(curr < end){// binary function(predefined, user-defined and iota)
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
        auto itg = L->function_custom.find(seq[curr].first);
        auto iti = L->iota_map.find(seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 2)
        || (itg != L->function_custom.end() && L->f_custom[itg->second.first.first].first == 2)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.first.first].first == 2)){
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
    while(curr < end){// make all crossed
        seq[curr].second = true;
        ++curr;
    }
    ++curr;
}
void remove_polish_prop(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    // may contain brackets and connectives
    if(start >= size) return;
    while(curr < size){// recursion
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
    while(curr < end){// ¬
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
    while(curr < end){// binary connectives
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
        if(seq[curr].first == "\u2228" || seq[curr].first == "\u2227"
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
    while(curr < end){// make all crossed
        seq[curr].second = true;
        ++curr;
    }
    ++curr;
}
void remove_polish_formula(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    // may contain brackets, quantifiers, connectives, function names, term names, relation names and formula names
    if(start >= size) return;
    while(curr < size){// recursion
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

    curr = start;
    while(curr < end){// dealing with quantifiers
        if(seq[curr].first == "\u2200" || seq[curr].first == "\u2203"
        || seq[curr].first == "\u2203!"){
            if(curr + 1 >= end){
                cerr << RED << "remove_polish 1";
                exit(1);
            }
            seq[curr].second = true;
            seq[curr + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    while(curr < end){// unary symbols(functions, relations and ¬)
        auto itf = L->function_map.find(seq[curr].first);
        auto itr = L->relation_map.find(seq[curr].first);
        auto itg = L->function_custom.find(seq[curr].first);
        auto its = L->relation_custom.find(seq[curr].first);
        auto iti = L->iota_map.find(seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 1)
        || (itr != L->relation_map.end() && L->r_arity[itr->second].first == 1)
        || (itg != L->function_custom.end() && L->f_custom[itg->second.first.first].first == 1)
        || (its != L->relation_custom.end() && L->r_custom[its->second.first.first].first == 1)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.first.first].first == 1)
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
    while(curr < end){// binary functions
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
        auto itg = L->function_custom.find(seq[curr].first);
        auto iti = L->iota_map.find(seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 2)
        || (itg != L->function_custom.end() && L->f_custom[itg->second.first.first].first == 2)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.first.first].first == 2)){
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
    while(curr < end){// binary relations(separately treating = and ∈)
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
        auto its = L->relation_custom.find(seq[curr].first);
        if((itr != L->relation_map.end() && L->r_arity[itr->second].first == 2)
        || (its != L->relation_custom.end() && L->r_custom[its->second.first.first].first == 2)
        || seq[curr].first == "=" || seq[curr].first == "∈"){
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
    while(curr < end){// binary connectives(∨, ∧, ⇒, ⇔)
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
    
    curr = start;
    while(curr < end){// make all crossed
        seq[curr].second = true;
        ++curr;
    }
    ++curr;
}
term* parse_t(const s_pl& L, const vs& seq, ui& curr, const ui& size){// may contain term names
    if(curr >= size){
        cerr << RED << "parse_t 1";
        exit(1);
    }
    if(L->term_map.find(seq[curr]) != L->term_map.end()){
        ++curr;
        return new term(*L->term_map.at(seq[curr - 1]).second);
    }
    te type;
    switch(seq[curr][0]){
        case 'd':{
            type = d;
            break;
        }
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
        case 'g':{
            type = g;
            break;
        }
        case 'i':{
            type = i;
            break;
        }
        default:{
            cerr << RED << "unknown symbol" << seq[curr];
            exit(1);
        }
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(type == v || type == c || type == d) return new term(L, type, index);
    // cout << YELLOW << seq[curr] << " " << index << " " << L->f_arity.size() << endl << RESET;
    if(type == f && index >= L->f_arity.size()){
        cerr << RED << "parse_t 2";
        exit(1);
    }
    if(type == g && index >= L->f_custom.size()){
        cerr << RED << "parse_t 3";
        exit(1);
    }
    if(type == i && index >= L->iota_arity.size()){
        cerr << RED << "parse_t 4";
        exit(1);
    }
    vu_pt op;
    if(type == f){
        for(ui i=0; i<L->f_arity[index].first; ++i){
            term* T = parse_t(L, seq, curr, size);
            op.push_back(u_pt(T));
        }
        return new term(L, f, index, std::move(op));
    }
    if(type == i){
        for(ui i=0; i<L->iota_arity[index].first; ++i){
            term* T = parse_t(L, seq, curr, size);
            op.push_back(u_pt(T));
        }
        return new term(L, i, index, std::move(op));
    }
    for(ui i=0; i<L->f_custom[index].first; ++i){
        term* T = parse_t(L, seq, curr, size);
        op.push_back(u_pt(T));
    }
    return new term(L, g, index, std::move(op));
}
pvst_ parse_t2(const s_pl& L, const string& str){// may contain brackets, function names and term names
    vpsb seq = tokenize(str);
    ui curr = 0;
    remove_polish_term(L, seq, 0, seq.size(), curr);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word.first << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word.first != "(" && word.first != ")"){
        auto itf = L->function_map.find(word.first);
        auto itg = L->function_custom.find(word.first);
        auto iti = L->iota_map.find(word.first);
        if(itf != L->function_map.end()) seq1.push_back("f" + to_string(itf->second));
        else if(itg != L->function_custom.end()) seq1.push_back("g" + to_string(itg->second.first.first));
        else if(iti != L->iota_map.end()) seq1.push_back("i" + to_string(iti->second.first.first)); 
        else seq1.push_back(word.first);
    }
    curr = 0;
    term* answer = parse_t(L, seq1, curr, seq1.size());// seq1 may contain term names
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    return {seq1, answer};
}
prop* parse_p(const s_pl& L, const vs& seq, ui& curr, const ui& size){// may contain prop names
    if(curr >= size){
        cerr << RED << "parse_p 1";
        exit(1);
    }
    if(seq[curr] == "\u00AC"){// NOT
        ++curr;
        prop* left = parse_p(L, seq, curr, size);
        return new prop(u_pp(left));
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
        prop* answer = new prop(u_pp(left), u_pp(right));
        answer->index = index;
        return answer;
    }
    if(L->prop_map.find(seq[curr]) != L->prop_map.end()){
        ++curr;
        return new prop(*L->prop_map.at(seq[curr - 1]).second);
    }
    if(seq[curr][0] != 'p'){
        cerr << RED << "parse_p 2";
        exit(1);
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    return new prop(index);
}
pvsp_ parse_p2(const s_pl& L, const string& str){// may contain brackets, connectives and prop names
    vpsb seq = tokenize(str);
    ui curr = 0;
    remove_polish_prop(L, seq, 0, seq.size(), curr);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word.first << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word.first != "(" && word.first != ")") seq1.push_back(word.first);
    curr = 0;// seq1 may contain connectives and prop names
    prop* answer = parse_p(L, seq1, curr, seq1.size());
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    return {seq1, answer};
}
formula* parse_f(const s_pl& L, const vs& seq, ui& curr, const ui& size){// may contain quantifier, connectives, formula and term names
    if(curr >= size){
        cerr << RED << "parse_f 1";
        exit(1);
    }
    if(seq[curr] == "\u00AC"){// NOT
        ++curr;
        formula* left = parse_f(L, seq, curr, size);
        return new formula(L, nullptr, 0, u_pf(left));
    }
    if(seq[curr] == "\u2200" || seq[curr] == "\u2203"
    || seq[curr] == "\u2203!"){// FOR ALL, THERE EXIST, UNIQUELY EXISTS
        bool quantifier = (seq[curr] != "\u2200");
        ++curr;
        ui index;
        if(curr >= seq.size()){
            cerr << RED << "parse_f 2";
            exit(1);
        }
        auto it = L->term_map.find(seq[curr]);
        if(it != L->term_map.end()){
            if(it->second.second->type != v){
                cerr << RED << "parse_f 3";
                exit(1);
            }
            index = it->second.second->index;
        }else{
            if(seq[curr][0] != 'v'){
                cerr << RED << "parse_f 4";
                exit(1);
            }
            index = to_num(seq[curr].substr(1));
        }
        ++curr;
        formula* next = parse_f(L, seq, curr, size);
        if(seq[curr] != "\u2203!") return new formula(L, u_pf(next), index, nullptr, quantifier);
        return new formula(L, nullptr, index, u_pf(next), true);
    }
    if(seq[curr] == "\u2228" || seq[curr] == "\u2227"
    || seq[curr] == "\u21D2" || seq[curr] == "\u21D4"){// OR, AND, IMPLY, IFF
        ui index = 0;
        if(seq[curr] == "\u2227") index = 1;
        if(seq[curr] == "\u21D2") index = 2;
        if(seq[curr] == "\u21D4") index = 3;
        ++curr;
        formula* left = parse_f(L, seq, curr, size);
        formula* right = parse_f(L, seq, curr, size);
        return new formula(L, u_pf(right), index, u_pf(left));
    }
    if(L->formula_map.find(seq[curr]) != L->formula_map.end()){
        ++curr;
        return new formula(*L->formula_map.at(seq[curr - 1]).second);
    }
    if(seq[curr][0] != 'R' && seq[curr][0] != 'S'){
        cerr << RED << "parse_f 5";
        exit(1);
    }
    bool quantifier = (seq[curr][0] == 'S');
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(!quantifier && index >= L->r_arity.size()){// R(pre-defined relation)
        cerr << RED << "parse_f 6";
        exit(1);
    }
    if(quantifier && index >= L->r_custom.size()){// S(user-defined relation)
        cerr << RED << "parse_f 7";
        exit(1);
    }
    vu_pt op;
    if(!quantifier){// R(pre-defined relation)
        for(ui i=0; i<L->r_arity[index].first; ++i){
            term* T = parse_t(L, seq, curr, size);
            op.push_back(u_pt(T));
        }
        return new formula(L, std::move(op), index);
    }
    for(ui i=0; i<L->r_custom[index].first; ++i){
        term* T = parse_t(L, seq, curr, size);
        op.push_back(u_pt(T));
    }
    return new formula(L, std::move(op), index, true);// S(user-defined relation)
}
pvsf_ parse_f2(const s_pl& L, const string& str){// may contain brackets, quantifiers, 
    // connectives, function names, term names, relation names, formula names
    vpsb seq = tokenize(str);
    ui curr = 0;
    remove_polish_formula(L, seq, 0, seq.size(), curr);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word.first << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word.first != "(" && word.first != ")"){
        auto itf = L->function_map.find(word.first);
        auto itg = L->function_custom.find(word.first);
        auto itr = L->relation_map.find(word.first);
        auto its = L->relation_custom.find(word.first);
        auto iti = L->iota_map.find(word.first);
        if(itf == L->function_map.end()){
            if(itr == L->relation_map.end()){
                if(itg == L->function_custom.end()){
                    if(its == L->relation_custom.end()){
                        if(iti == L->iota_map.end()){
                            if(word.first != "="){
                                if(word.first != "∈") seq1.push_back(word.first);
                                else seq1.push_back("R1");
                            }else seq1.push_back("R0");
                        }else seq1.push_back("i" + to_string(iti->second.first.first));
                    }else seq1.push_back("S" + to_string(its->second.first.first));
                }else seq1.push_back("g" + to_string(itg->second.first.first));
            }else seq1.push_back("R" + to_string(itr->second));
        }else seq1.push_back("f" + to_string(itf->second));
    }// seq1 may contain quantifiers, connectives, term names and formula names
    curr = 0;
    // cout << YELLOW << "Sending to parse_f:";
    // for(auto& str:seq1) cout << " " << str;
    // cout << RESET << endl;
    formula* answer = parse_f(L, seq1, curr, seq1.size());
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    return {seq1, answer};
}
void expand_prop_def(const s_pl& L, const vpsb& seq, vs& answer){// may contain brackets, connectives and prop names
    for(auto& word:seq){
        auto it = L->prop_map.find(word.first);
        if(it == L->prop_map.end()){
            answer.emplace_back(it->second.first.second);
            continue;
        }
        expand_prop_def(L, tokenize(it->second.first.second), answer);
    }
}// return type may contain brackets and connectives

void show_term(s_pl L, ofstream* coutt){
    if(coutt){
        for(auto& [str, p]:L->term_map) *coutt << str << ": " << p.first.first << ": " << *p.second << endl;
        coutt->close();
        coutt->open("terms.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->term_map) cout << str << ": " << p.first.first << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_prop(s_pl L, ofstream* coutp){
    if(coutp){
        for(auto& [str, p]:L->prop_map) *coutp << str << ": " << p.first.first << ": " << *p.second << endl;
        coutp->close();
        coutp->open("props.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->prop_map) cout << str << ": " << p.first.first << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_formula(s_pl L, ofstream* coutf){
    if(coutf){
        for(auto& [str, p]:L->formula_map) *coutf << str << ": " << p.first.first << ": " << *p.second << endl;
        coutf->close();
        coutf->open("formulae.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->formula_map) cout << str << ": " << p.first.first << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_proven(s_pl L, ofstream* coutP){
    if(coutP){
        for(auto& [str, p]:L->proven_map) *coutP << str << ": " << p.first.first << ": " << *p.second << endl;
        coutP->close();
        coutP->open("proven.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->proven_map) cout << str << ": " << p.first.first << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_function(s_pl L, ofstream* coutF){
    if(coutF){
        for(auto& [str, p]:L->function_custom) *coutF << str << ": " << p.first.first << ": " << *p.second << endl;
        coutF->close();
        coutF->open("functions.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->function_custom) cout << str << ": " << p.first.first << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_relation(s_pl L, ofstream* coutR){
    if(coutR){
        for(auto& [str, p]:L->relation_custom) *coutR << str << ": " << p.first.first << ": " << *p.second << endl;
        coutR->close();
        coutR->open("relations.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->relation_custom) cout << str << ": " << p.first.first << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_iota(s_pl L, ofstream* coutI){
    if(coutI){
        for(auto& [str, p]:L->iota_map) *coutI << str << ": " << p.first.first << ": " << *p.second << endl;
        coutI->close();
        coutI->open("iota.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->iota_map) cout << str << ": " << p.first.first << ": " << *p.second << endl;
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
void delete_proven(s_pl L, ofstream& coutP){
    string name;
    cin >> name;
    if(L->proven_map.find(name) == L->proven_map.end()){
        cerr << RED << "delete_proven 1";
        exit(1);
    }
    L->proven_map.erase(name);
    coutP.close();
    coutP.open("proven.txt");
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
    L->term_map.emplace(New, std::move(L->term_map.at(old)));
    L->term_map.erase(old);
    // auto it = L->term_map.find(old);
    // L->term_map.insert({New, std::move(it->second)});
    // L->term_map.erase(it);
    coutt.close();
    coutt.open("terms.txt");
    show_term(L, &coutt);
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
    L->prop_map.emplace(New, std::move(L->prop_map.at(old)));
    L->prop_map.erase(old);
    coutp.close();
    coutp.open("props.txt");
    show_prop(L, &coutp);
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
    L->formula_map.emplace(New, std::move(L->formula_map.at(old)));
    L->formula_map.erase(old);
    // auto it = L->formula_map.find(old);
    // L->formula_map.insert({New, std::move(it->second)});
    // L->formula_map.erase(it);
    coutf.close();
    coutf.open("formulae.txt");
    show_formula(L, &coutf);
}
void create_term(s_pl L, ofstream& coutt){
    string name, user_def;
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
    getline(cin, user_def);
    auto Pair = parse_t2(L, user_def);
    term* T = Pair.second;
    vs& seq1 = Pair.first;
    // cerr << RED << "check 1, user_def =" << user_def << ", *T = " << *T << ", name " << name << endl;
    // useless = getchar();
    string save_def = join(seq1);
    coutt << name << ":" << user_def << " : " << *T << endl;
    // L->term_map[name] = {user_def, *T};
    L->term_map.emplace(name, std::move(make_pair(make_pair(user_def, save_def), u_pt(T))));
    // L->term_map.insert({name, std::move(make_pair(user_def, *T))});user_def
    // L->term_map[name] = {str, std::move(*T)};
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void create_prop(s_pl L, ofstream& coutp){
    string name, user_def;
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
    getline(cin, user_def);
    auto Pair = parse_p2(L, user_def);
    prop* P = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->prop_map.emplace(name, std::move(make_pair(make_pair(user_def, save_def), u_pp(P))));
    coutp << name << ":" << user_def << " : " << *P << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void create_formula(s_pl L, ofstream& coutf){
    string name, user_def;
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
    getline(cin, user_def);
    auto Pair = parse_f2(L, user_def);
    formula* F = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->formula_map.emplace(name, std::move(make_pair(make_pair(user_def, save_def), u_pf(F))));
    coutf << name << ":" << user_def << " : " << *F << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void substitute_term(s_pl L, ofstream& coutt){
    string name, old, prev, next;// "name" is the new name, prev is substituted for next everywhere in old
    cin >> name >> prev >> old >> next;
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
    auto it1 = L->term_map.find(prev);
    if(it1 == L->term_map.end()){
        cerr << RED << "substitute_term 4";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_term 5";
        exit(1);
    }
    if(it1->second.second->type != v){
        cerr << RED << "substitute_term 6";
        exit(1);
    }
    ui index = it1->second.second->index;
    it1 = L->term_map.find(old);
    if(it1 == L->term_map.end()){
        cerr << RED << "substitute_term 7";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_ter, 8";
        exit(1);
    }
    auto it2 = L->term_map.find(next);
    if(it2 == L->term_map.end()){
        cerr << RED << "substitute_term 9";
        exit(1);
    }
    if(!it2->second.second){
        cerr << RED << "substitute_term 10";
        exit(1);
    }
    term* answer = it1->second.second->substitute(index, *it2->second.second);
    string user_def = "substitute v" + sub(index) + " in " + old + " by " + next;
    string save_def = substitute_save(it1->second.first.second, prev, next);
    L->term_map.emplace(name, std::move(make_pair(make_pair(user_def, save_def), u_pt(answer))));
    coutt << name << ":" << user_def << " : " << *answer << endl;
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void substitute_prop(s_pl L, ofstream& coutp){
    string name, old, prev, next;
    cin >> name >> prev >> old >> next;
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
    auto it1 = L->prop_map.find(prev);
    if(it1 == L->prop_map.end()){
        cerr << RED << "substitute_prop 4";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_prop 5";
        exit(1);
    }
    if(it1->second.second->left || it1->second.second->right){
        cerr << RED << "substitute_prop 6";
        exit(1);
    }
    ui index = it1->second.second->index;
    it1 = L->prop_map.find(old);
    if(it1 == L->prop_map.end()){
        cerr << RED << "substitute_prop 7";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_ter, 8";
        exit(1);
    }
    auto it2 = L->prop_map.find(next);
    if(it2 == L->prop_map.end()){
        cerr << RED << "substitute_prop 9";
        exit(1);
    }
    if(!it2->second.second){
        cerr << RED << "substitute_prop 10";
        exit(1);
    }
    prop* answer = it1->second.second->substitute(index, *it2->second.second);
    string user_def = "substitute p" + sub(index) + " in " + old + " by " + next;
    string save_def = substitute_save(it1->second.first.second, prev, next);
    L->prop_map.emplace(name, std::move(make_pair(make_pair(user_def, save_def), u_pp(answer))));
    coutp << name << ":" << user_def << " : " << *answer << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void substitute_formula(s_pl L, ofstream& coutf){
    string name, old, prev, next;// prev is variable, next is term, old and new are formula
    cin >> name >> prev >> old >> next;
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
    auto it0 = L->term_map.find(prev);
    if(it0 == L->term_map.end()){
        cerr << RED << "substitute_formula 4";
        exit(1);
    }
    if(!it0->second.second){
        cerr << RED << "substitute_formula 5";
        exit(1);
    }
    if(it0->second.second->type != v){
        cerr << RED << "substitute_formula 6";
        exit(1);
    }
    ui index = it0->second.second->index;
    auto it1 = L->formula_map.find(old);
    if(it1 == L->formula_map.end()){
        cerr << RED << "substitute_formula 7";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_ter, 8";
        exit(1);
    }
    auto it2 = L->term_map.find(next);
    if(it2 == L->term_map.end()){
        cerr << RED << "substitute_formula 9";
        exit(1);
    }
    if(!it2->second.second){
        cerr << RED << "substitute_formula 10";
        exit(1);
    }
    
    auto& temp2 = L->term_map.at(next).second;
    if(belongs_to(index, it1->second.second->free()))
        cerr << RED << "Warning: v" << sub(index) << " is a free variable in " << it1->second.first.first << RESET << endl;
    if(!it1->second.second->substitutable(index, *it2->second.second))
        cerr << RED << "Warning: v" << sub(index) << " is not substitutable" << RESET << endl;
    formula* answer = it1->second.second->substitute(index, *it2->second.second);
    string user_def = "substitute v" + sub(index) + " in " + old + " by " + next;
    string save_def = substitute_save(it1->second.first.second, prev, next);
    L->formula_map.emplace(name, std::move(make_pair(make_pair(user_def, save_def), u_pf(answer))));
    coutf << name << ":" << user_def << " : " << *answer << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void substitute_prop_formula(s_pl L, ofstream& coutf){
    string name, p_name, f_name;// name and p_name are of prop, f_name is of formula
    cin >> name >> p_name;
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
    
    // auto& temp = L->prop_map.at(name);
    auto it = L->prop_map.find(p_name);
    if(it == L->prop_map.end()){
        cerr << RED << "substitute_prop_formula 4";
        exit(1);
    }
    vs seq;
    expand_prop_def(L, tokenize(it->second.first.second), seq);
    sui indices = it->second.second->free();
    cout << YELLOW;
    for(auto& word:seq) cout << word << " ";
    cout << endl << RESET;
    muis p_to_f;
    for(auto& i:indices){
        cout << "P" << sub(i) << ": ";
        cin >> f_name;
        auto itf = L->formula_map.find(f_name);
        if(itf == L->formula_map.end()){
            cerr << RED << "substitute_prop_formula 5";
            exit(1);
        }
        p_to_f[i] = itf->second.first.second;
    }
    
    seq.clear();
    // f_name = "";
    for(auto& word:seq){
        if(word[0] == 'p'){
            ui index = to_num(word.substr(1));
            if(!belongs_to(index, indices)){
                cerr << RED << "substitute_prop_formula 6";
                exit(1);
            }
            // f_name += p_to_f[index];
            seq.push_back(p_to_f[index]);
        }else seq.push_back(word); //f_name += word;
        // f_name += " ";
    }
    
    ui curr = 0;
    formula* F = parse_f(L, seq, curr, seq.size());
    string user_def = "created from " + p_name;
    string save_def = join(seq);
    L->formula_map.emplace(name, std::move(make_pair(make_pair(user_def, save_def), u_pf(F))));
    coutf << name << ":" << save_def << " : " << *F << endl;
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
    auto temp = new formula(*L->formula_map.at(f1).second);
    pbui answer = L->axioms.at(a1)(*temp);
    if(!answer.first){
        cerr << RED << "use_axiom error_at " << answer.second;
        exit(1);
    }
    // L->proven_map[f1] = {L->formula_map.at(f1).first, *temp};
    L->proven_map.emplace(f1, std::move(make_pair(L->formula_map.at(f1).first, u_pf(temp))));
    // L->proven_map.insert({f1, make_pair(L->formula_map[f1].first, *temp)});
    coutP << f1 << ":" << L->proven_map.at(f1).first.first << " : " << *L->formula_map.at(f1).second << endl;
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
    u_sf_ prem;
    for(auto& word:seq) prem.insert(L->proven_map.at(word).second.get());
    pbui answer = L->inference_rules.at(ir1)(prem, *L->formula_map.at(conc).second);
    if(!answer.first){
        cerr << RED << "inference_rule error_at " << answer.second;
        exit(1);
    }
    u_pf temp = m_uf(*L->formula_map.at(conc).second);
    L->proven_map.emplace(conc, std::move(make_pair(L->formula_map.at(conc).first, std::move(temp))));
    coutP << conc << ":" << L->proven_map.at(conc).first.first << " : " << *L->formula_map.at(conc).second << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void define_function(s_pl L, ofstream& coutF){
    string new_name, function_def, term_name;
    getline(cin, function_def);// useless
    getline(cin, function_def);
    cin >> term_name;
    vs temp = split_string_by_space(function_def);
    mss mappings;
    if(!temp.size()){
        cerr << RED << "define_function 1";
        exit(1);
    }
    if(temp.size() == 3){
        new_name = temp[1];
        mappings[temp[0]] = "d0";
        mappings[temp[2]] = "d1";
    }
    else{
        new_name = temp[0];
        for(ui i=1; i<temp.size(); ++i) mappings[temp[i]] = "d" + to_string(i-1);
    }
    temp.clear();
    if(L->function_custom.count(new_name)){
        cerr << RED << "define_function 2";
        exit(1);
    }
    if(L->function_map.count(new_name)){
        cerr << RED << "define_function 3";
        exit(1);
    }
    if(L->iota_map.count(new_name)){
        cerr << RED << "define_function 4";
        exit(1);
    }
    auto it = L->term_map.find(term_name);
    if(it == L->term_map.end()){
        cerr << RED << "define_function 5";
        exit(1);
    }

    vpsb user_def_join = tokenize(it->second.first.first);
    for(auto& Pair:user_def_join){
        auto it1 = mappings.find(Pair.first);
        if(it1 != mappings.end()) Pair.first = it1->second;
    }
    vs save_def_join = split_string_by_space(it->second.first.second);
    for(auto& str:save_def_join){
        auto it1 = mappings.find(str);
        if(it1 != mappings.end()) str = it1->second;
    }
    ui curr = 0;
    term* T = parse_t(L, save_def_join, curr, save_def_join.size());
    L->function_custom.emplace(new_name, std::move(make_pair(make_pair(L->f_custom.size(), join(save_def_join)), u_pt(T))));
    L->f_custom.push_back({mappings.size(), new_name});
    coutF << new_name << ":";
    for(auto& Pair:user_def_join){
        if(Pair.first != "(" && Pair.first != ")") coutF << " ";
        coutF << Pair.first;
    }
    coutF << " : " << *T << endl;
    coutF.close();
    coutF.open("functions.txt", ios::app);
}
void define_relation(s_pl L, ofstream& coutR){
    string new_name, relation_def, formula_name;
    getline(cin, relation_def);// useless
    getline(cin, relation_def);
    cin >> formula_name;
    vs temp = split_string_by_space(relation_def);
    mss mappings;
    if(!temp.size()){
        cerr << RED << "define_relation 1";
        exit(1);
    }
    if(temp.size() == 3){
        new_name = temp[1];
        mappings[temp[0]] = "d0";
        mappings[temp[2]] = "d1";
    }
    else{
        new_name = temp[0];
        for(ui i=1; i<temp.size(); ++i) mappings[temp[i]] = "d" + to_string(i-1);
    }
    temp.clear();
    if(L->relation_custom.count(new_name)){
        cerr << RED << "define_relation 2";
        exit(1);
    }
    if(L->relation_map.count(new_name)){
        cerr << RED << "define_relation 3";
        exit(1);
    }

    auto it = L->formula_map.find(formula_name);
    if(it == L->formula_map.end()){
        cerr << RED << "define_relation 4";
        exit(1);
    }

    vpsb user_def_join = tokenize(it->second.first.first);
    for(auto& Pair:user_def_join){
        auto it1 = mappings.find(Pair.first);
        if(it1 != mappings.end()) Pair.first = it1->second;
    }
    vs save_def_join = split_string_by_space(it->second.first.second);
    for(auto& str:save_def_join){
        auto it1 = mappings.find(str);
        if(it1 != mappings.end()) str = it1->second;
    }
    ui curr = 0;
    formula* F = parse_f(L, save_def_join, curr, save_def_join.size());
    L->relation_custom.emplace(new_name, std::move(make_pair(make_pair(L->r_custom.size(), join(save_def_join)), u_pf(F))));
    L->r_custom.push_back({mappings.size(), new_name});
    coutR << new_name << ":";
    for(auto& Pair:user_def_join){
        if(Pair.first != "(" && Pair.first != ")") coutR << " ";
        coutR << Pair.first;
    }
    coutR << " : " << *F << endl;
    coutR.close();
    coutR.open("relations.txt", ios::app);
}
void define_iota(s_pl L, ofstream& coutI){
    string new_name, term_def, formula_name;
    getline(cin, term_def);// useless
    getline(cin, term_def);
    cin >> formula_name;
    vs temp = split_string_by_space(term_def);
    mss mappings;
    if(!temp.size()){
        cerr << RED << "define_iota 1";
        exit(1);
    }
    if(temp.size() == 3){
        new_name = temp[1];
        mappings[temp[0]] = "d0";
        mappings[temp[2]] = "d1";
    }
    else{
        new_name = temp[0];
        for(ui i=1; i<temp.size(); ++i) mappings[temp[i]] = "d" + to_string(i-1);
    }
    temp.clear();
    if(L->function_custom.count(new_name)){
        cerr << RED << "define_iota 2";
        exit(1);
    }
    if(L->function_map.count(new_name)){
        cerr << RED << "define_iota 3";
        exit(1);
    }
    if(L->iota_map.count(new_name)){
        cerr << RED << "define_iota 4";
        exit(1);
    }

    auto it = L->formula_map.find(formula_name);
    if(it == L->formula_map.end()){
        cerr << RED << "define_iota 5";
        exit(1);
    }
    vpsb user_def_join = tokenize(it->second.first.first);
    for(auto& Pair:user_def_join){
        auto it1 = mappings.find(Pair.first);
        if(it1 != mappings.end()) Pair.first = it1->second;
    }
    vs save_def_join = split_string_by_space(it->second.first.second);
    for(auto& str:save_def_join){
        auto it1 = mappings.find(str);
        if(it1 != mappings.end()) str = it1->second;
    }
    ui curr = 0;
    formula* F = parse_f(L, save_def_join, curr, save_def_join.size());
    L->iota_map.emplace(new_name, std::move(make_pair(make_pair(L->iota_arity.size(), join(save_def_join)), u_pf(F))));
    L->iota_arity.push_back({mappings.size(), new_name});
    coutI << new_name << ":";
    for(auto& Pair:user_def_join){
        if(Pair.first != "(" && Pair.first != ")") coutI << " ";
        coutI << Pair.first;
    }
    coutI << " : " << *F << endl;
    coutI.close();
    coutI.open("iota.txt", ios::app);
}
/* void iota(s_pl L, ofstream& coutI){// CHECK ONCE
//     string formula_name, new_name;
//     cin >> formula_name >> new_name;
//     if(new_name.empty()){
//         cerr << RED << "iota 1";
//         exit(1);
//     }
//     if(new_name[0] == ' '){
//         cerr << RED << "iota 2";
//         exit(1);
//     }
//     if(L->function_map.count(new_name)){
//         cerr << RED << "iota 3";
//         exit(1);
//     }
//     if(L->function_custom.count(new_name)){
//         cerr << RED << "iota 4";
//         exit(1);
//     }
//     if(L->iota_map.count(new_name)){
//         cerr << RED << "iota 5";
//         exit(1);
//     }
//     auto it = L->formula_map.find(formula_name);
//     if(it == L->formula_map.end()){
//         cerr << RED << "iota 6";
//         exit(1);
//     }
//     if(!it->second.second){
//         cerr << RED << "iota 7";
//         exit(1);
//     }
//     const formula& F = *it->second.second;
//     if(!F.quantifier || F.right || !F.left){// must be ∃!
//         cerr << RED << "iota 8";
//         exit(1);
//     }

//     msui mappings;
//     ui index = F.index;
//     ui arity = 0;
//     sui indices = F.free();
//     ui size = indices.size();
//     for(auto& i:indices){
//         mappings["v" + to_string(i)] = arity;
//         ++arity;
//     }
//     vs seq = F.save_def();
//     for(auto& str:seq){
//         auto it = mappings.find(str);
//         if(it != mappings.end()) str = mappings[str];
//     }// free variables have been replaced by whole numbers

//     cout << YELLOW << "rectified string: ";
//     for(auto& str:seq) cout << str << " ";
//     cout << RESET << endl;
//     vui index_seq(size);
//     for(ui i=0; i<size; ++i) cin >> index_seq[i];
//     if(!is_permutation(index_seq)){
//         cerr << RED << "iota 9";
//         exit(1);
//     }
//     for(auto& str:seq) if(is_num(str)) str = "d" + to_string(index_seq[to_num(str)]);
    
//     formula_name = "";
//     for(auto& str:seq) formula_name += (str + " ");
//     formula* F1 = parse_f2(L, formula_name);
//     L->iota_map[new_name] = {L->iota_arity.size(), u_pf(F1)};
//     L->iota_arity.push_back({arity, new_name});
//     coutI << new_name << ": " << formula_name << endl;
//     coutI.close();
//     coutI.open("iota.txt", ios::app);
// } */
void change_bounded(s_pl L, ofstream& coutP){
    string formula_name, old_var, new_var, new_name;
    ui rank;
    cin >> formula_name >> old_var >> new_var >> new_name >> rank;
    auto itf = L->formula_map.find(formula_name);
    auto ito = L->term_map.find(old_var);
    auto itn = L->term_map.find(new_var);
    if(itf == L->formula_map.end()){
        cerr << RED << "change_bounded 1";
        exit(1);
    }
    if(ito == L->term_map.end()){
        cerr << RED << "change_bounded 2";
        exit(1);
    }
    if(itn == L->term_map.end()){
        cerr << RED << "change_bounded 3";
        exit(1);
    }
    if(!itf->second.second){
        cerr << RED << "change_bounded 4";
        exit(1);
    }
    if(!ito->second.second){
        cerr << RED << "change_bounded 5";
        exit(1);
    }
    if(!itn->second.second){
        cerr << RED << "change_bounded 6";
        exit(1);
    }
    formula* F1 = new formula(*itf->second.second);
    formula* F2 = new formula(*F1);
    const term& T1 = *ito->second.second;
    const term& T2 = *itn->second.second;
    if(T1.type != v || T2.type != v){
        cerr << RED << "change_bounded 7";
        exit(1);
    }
    string user_def = change_bounded(itf->second.first.first, ito->second.first.first, itn->second.first.first, rank);
    F2->change_bounded(T1.index, T2.index, rank);
    if(rank){
        cerr << RED << "change_bounded 8";
        exit(1);
    }
    F1 = new formula(L, u_pf(F2), 3, u_pf(F1));
    // string user_def = "changed bounded " + old_var + " in " + formula_name + " to " + new_var;
    string save_def = join(F1->save_def());
    L->proven_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pf(F1))));
    coutP << new_name << ":" << user_def << " : " << *F1 << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void change_free(s_pl L, ofstream& coutP){
    string formula_name, old_var, new_var, new_name;
    cin >> formula_name >> old_var >> new_var >> new_name;
    auto itf = L->formula_map.find(formula_name);
    auto ito = L->term_map.find(old_var);
    auto itn = L->term_map.find(new_var);
    if(itf == L->formula_map.end()){
        cerr << RED << "change_free 1";
        exit(1);
    }
    if(ito == L->term_map.end()){
        cerr << RED << "change_free 2";
        exit(1);
    }
    if(itn == L->term_map.end()){
        cerr << RED << "change_free 3";
        exit(1);
    }
    if(!itf->second.second){
        cerr << RED << "change_free 4";
        exit(1);
    }
    if(!ito->second.second){
        cerr << RED << "change_free 5";
        exit(1);
    }
    if(!itn->second.second){
        cerr << RED << "change_free 6";
        exit(1);
    }
    formula* F1 = new formula(*itf->second.second);
    formula* F2 = new formula(*F1);
    const term& T1 = *ito->second.second;
    const term& T2 = *itn->second.second;
    if(T1.type != v || T2.type != v){
        cerr << RED << "change_free 7";
        exit(1);
    }
    F2->change_free(T1.index, T2.index);
    F1 = new formula(L, u_pf(F2), 3, u_pf(F1));
    string user_def = substitute_user(itf->second.first.first, ito->second.first.first, itn->second.first.first);
    string save_def = join(F1->save_def());
    L->proven_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pf(F1))));
    coutP << new_name << ":" << user_def << " : " << *F1 << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void fold(s_pl L, ofstream& coutP){
    string symbol_name, formula_name, new_name, ranks;
    vui rank_seq;
    cin >> symbol_name >> formula_name >> new_name;
    getline(cin, ranks);// useless
    getline(cin, ranks);
    for(auto& str:split_string_by_space(ranks)) rank_seq.push_back(to_num(str));
    if(new_name.empty()){
        cerr << RED << "fold 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "fold 2";
        exit(1);
    }
    if(L->proven_map.count(new_name)){
        cerr << RED << "fold 3";
        exit(1);
    }
    
    auto it1 = L->formula_map.find(formula_name);
    if(it1 == L->formula_map.end()){
        cerr << "fold 4 ";
        exit(1);
    }
    auto it2 = L->function_custom.find(symbol_name);
    auto it3 = L->relation_custom.find(symbol_name);
    auto it4 = L->iota_map.find(symbol_name);
    const formula& F = *it1->second.second;
    formula* F2 = new formula(F);
    formula* F3 = new formula(F);
    if(symbol_name == "∃") for(auto& rank:rank_seq) F3->remove_exist(rank);
    else if(symbol_name == "∃!") for(auto& rank:rank_seq) F3->remove_unique(rank);
    else if(it2 != L->function_custom.end()) for(auto& rank:rank_seq) F3->remove_function(rank, it2->second.first.first);
    else if(it3 != L->relation_custom.end()) for(auto& rank:rank_seq) F3->remove_relation(rank, it3->second.first.first);
    else if(it4 != L->iota_map.end()){
        ui temp = F3->unused1();
        for(auto& rank:rank_seq) F3->remove_iota(rank, it4->second.first.first, temp);
    }
    else if(symbol_name == "all") for(auto& rank:rank_seq) F3->remove_all_quantifiers();
    else{
        cerr << RED << "fold 5";
        exit(1);
    }

    F2 = new formula(L, u_pf(F3), 3, u_pf(F2));
    string user_def = ranks + " unfold " + symbol_name + " " + it1->second.first.first;
    L->proven_map.emplace(new_name, std::move(make_pair(make_pair(user_def, join(F2->save_def())), u_pf(F2))));
    coutP << new_name << ":" << L->proven_map.at(new_name).first.first << " : " << *F2 << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void save(s_pl L, ofstream& couts){
    ss_ keys;
    if(L->function_custom.size() != L->f_custom.size()) cerr << RED << "save 1" << RESET << endl;
    for(auto it=L->f_custom.begin(); it!=L->f_custom.end(); ++it) keys.insert(it->second);
    for(auto it=L->function_custom.begin(); it!=L->function_custom.end(); ++it){
        auto it2 = keys.find(it->first);
        if(it2 == keys.end()) cerr << RED << "save 2" << RESET << endl;
        else keys.erase(it2);
    }
    if(!keys.empty()) cerr << RED << "save 3" << RESET << endl;
    keys.clear();

    if(L->relation_custom.size() != L->r_custom.size()) cerr << RED << "save 4" << RESET << endl;
    for(auto it=L->r_custom.begin(); it!=L->r_custom.end(); ++it) keys.insert(it->second);
    for(auto it=L->relation_custom.begin(); it!=L->relation_custom.end(); ++it){
        auto it2 = keys.find(it->first);
        if(it2 == keys.end()) cerr << RED << "save 5" << RESET << endl;
        else keys.erase(it2);
    }
    if(!keys.empty()) cerr << RED << "save 6" << RESET << endl;
    keys.clear();

    if(L->iota_map.size() != L->iota_arity.size()) cerr << RED << "save 7" << RESET << endl;
    for(auto it=L->iota_arity.begin(); it!=L->iota_arity.end(); ++it) keys.insert(it->second);
    for(auto it=L->iota_map.begin(); it!=L->iota_map.end(); ++it){
        auto it2 = keys.find(it->first);
        if(it2 == keys.end()) cerr << RED << "save 8" << RESET << endl;
        else keys.erase(it2);
    }
    if(!keys.empty()) cerr << RED << "save 9" << RESET << endl;
    keys.clear();
    
    couts << L->f_custom.size() << endl;
    for(auto it=L->f_custom.begin(); it!=L->f_custom.end(); ++it){
        couts << it->first << endl;
        couts << it->second << endl;
    }
    couts << L->r_custom.size() << endl;
    for(auto it=L->r_custom.begin(); it!=L->r_custom.end(); ++it){
        couts << it->first << endl;
        couts << it->second << endl;
    }   
    couts << L->iota_arity.size() << endl;
    for(auto it=L->iota_arity.begin(); it!=L->iota_arity.end(); ++it){
        couts << it->first << endl;
        couts << it->second << endl;
    }
    
    couts << L->term_map.size() << endl;
    for(auto it=L->term_map.begin(); it!=L->term_map.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
    }
    couts << L->prop_map.size() << endl;
    for(auto it=L->prop_map.begin(); it!=L->prop_map.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
    }   
    couts << L->formula_map.size() << endl;
    for(auto it=L->formula_map.begin(); it!=L->formula_map.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
    }
    couts << L->proven_map.size() << endl;
    for(auto it=L->proven_map.begin(); it!=L->proven_map.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
    }
    
    couts << L->function_custom.size() << endl;
    for(auto it=L->function_custom.begin(); it!=L->function_custom.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
    }
    couts << L->relation_custom.size() << endl;
    for(auto it=L->relation_custom.begin(); it!=L->relation_custom.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
    }
    couts << L->iota_map.size() << endl;
    for(auto it=L->iota_map.begin(); it!=L->iota_map.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
    }

    couts.close();
    couts.open("save.txt", ios::app);
}
void load(s_pl L, ifstream& cins, ofstream& coutt, ofstream& coutp, ofstream& coutf, 
    ofstream& coutP, ofstream& coutF, ofstream& coutR, ofstream& coutI){
    L->proven_map.clear();
    L->formula_map.clear();
    L->iota_map.clear();
    L->iota_arity.clear();
    L->relation_custom.clear();
    L->r_custom.clear();
    L->function_custom.clear();
    L->f_custom.clear();
    L->prop_map.clear();
    L->term_map.clear();
    string First, Second, Third;
    ui count, arity;

    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// f_custom
        cins >> arity;
        cins.get(useless);
        getline(cins, Second);
        L->f_custom.push_back({arity, Second}); 
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// r_custom
        cins >> arity;
        cins.get(useless);
        getline(cins, Second);
        L->r_custom.push_back({arity, Second}); 
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// iota_arity
        cins >> arity;
        cins.get(useless);
        getline(cins, Second);
        L->iota_arity.push_back({arity, Second}); 
    }

    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// term_map
        cins >> First;
        cins.get(useless);
        getline(cins, Second);
        getline(cins, Third);
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        // cout << YELLOW << Third << endl << RESET;
        term* T = parse_t(L, seq, curr, seq.size());
        L->term_map.emplace(First, std::move(make_pair(make_pair(Second, Third), u_pt(T)))); 
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// prop_map
        cins >> First;
        cins.get(useless);
        getline(cins, Second);
        getline(cins, Third);
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        prop* P = parse_p(L, seq, curr, seq.size());
        L->prop_map.emplace(First, std::move(make_pair(make_pair(Second, Third), u_pp(P))));
    }   
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// formula_map
        cins >> First;
        cins.get(useless);
        getline(cins, Second);
        getline(cins, Third);
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        formula* F = parse_f(L, seq, curr, seq.size());
        L->formula_map.emplace(First, std::move(make_pair(make_pair(Second, Third), u_pf(F))));
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// proven_map
        cins >> First;
        cins.get(useless);
        getline(cins, Second);
        getline(cins, Third);
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        formula* F = parse_f(L, seq, curr, seq.size());
        L->proven_map.emplace(First, std::move(make_pair(make_pair(Second, Third), u_pf(F)))); 
    }

    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// function_custom
        cins >> First;
        cins.get(useless);
        cins >> arity;
        cins.get(useless);
        getline(cins, Third);
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        term* T = parse_t(L, seq, curr, seq.size());
        L->function_custom.emplace(First, std::move(make_pair(make_pair(arity, Third), u_pt(T)))); 
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// relation_custom
        cins >> First;
        cins.get(useless);
        cins >> arity;
        cins.get(useless);
        getline(cins, Third);
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        formula* F = parse_f(L, seq, curr, seq.size());
        L->relation_custom.emplace(First, std::move(make_pair(make_pair(arity, Third), u_pf(F))));  
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// iota_map
        cins >> First;
        cins.get(useless);
        cins >> arity;
        cins.get(useless);
        getline(cins, Third);
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        formula* F = parse_f(L, seq, curr, seq.size());
        L->relation_custom.emplace(First, std::move(make_pair(make_pair(arity, Third), u_pf(F))));
    }

    coutt.close();
    coutp.close();
    coutf.close();
    coutP.close();
    coutF.close();
    coutR.close();
    coutI.close();
    coutt.open("terms.txt");
    coutp.open("props.txt");
    coutf.open("formulae.txt");
    coutP.open("proven.txt");
    coutF.open("functions.txt");
    coutR.open("relations.txt");
    coutI.open("iota.txt");
    show_term(L, &coutt);
    show_prop(L, &coutp);
    show_formula(L, &coutf);
    show_proven(L, &coutP);
    show_function(L, &coutF);
    show_relation(L, &coutR);
    show_iota(L, &coutI);
}

pbui E1(const formula& F){// equality is reflexive
    ui error_index = 0;
    if(F.index || F.op.size() != 2) return {false, error_index}; else ++error_index;
    if(!F.op[0] || !F.op[1]){
        cerr << RED << "E1 1";
        exit(1);
    }
    return {*F.op[0] == *F.op[1], error_index};
}
pbui E2(const formula& F){// variable replacement in function
    ui error_index = 0;// (x1 = y1 ∧ ... xn = yn) ⇒ (f(x1, ... xn) = f(y1, ... yn))
    if(!F.is_imply()) return {false, error_index}; else ++error_index;
    formula* R = F.right.get();// f(x1, ... xn) = f(y1, ... yn)
    formula* L = F.left.get();// x1 = y1 ∧ ... xn = yn
    if(!L->is_and()) return {false, error_index}; else ++error_index;

    spuiui ass;
    vf_ prev, next = {L};
    while(!next.empty()){
        prev = std::move(next);
        next.clear();
        for(auto& F1:prev){
            if(F1->is_and()){
                next.push_back(F1->left.get());
                next.push_back(F1->right.get());
            }else if(F1->is_rel()){
                if(F1->index || F1->op.size()!=2 || !F1->op[0] || !F1->op[1]){
                    cerr << RED << "E2 1";
                    exit(1);
                }
                if(F1->op[0]->type != v || F1->op[1]->type != v) return {false, error_index}; else ++error_index;
                ass.insert({F1->op[0]->index, F1->op[1]->index});
                ass.insert({F1->op[1]->index, F1->op[0]->index});
            }else return {false, error_index};
            ++error_index;
        }
    }

    if(R->index || R->op.size() != 2) return {false, error_index}; else ++error_index;
    if(!R->op[0] || !R->op[1]){
        cerr << RED << "E2 2";
        exit(1);
    }
    term* f1 = R->op[0].get();
    term* f2 = R->op[1].get();

    if(f1->type != f || f2->type != f) return {false, error_index}; else ++error_index;
    if(f1->index != f2->index) return {false, error_index}; else ++error_index;
    ui n = f1->op.size();
    if(f2->op.size() != n) return {false, error_index}; else ++error_index;
    for(ui i=0; i<n; ++i){
        if(!f1->op[i] || !f2->op[i]){
            cerr << RED << "E2 3";
            exit(1);
        }
        if(f1->op[i]->type != v || f2->op[i]->type != v) return {false, error_index}; else ++error_index;
        auto it = ass.find({f1->op[i]->index, f2->op[i]->index});
        if(it == ass.end()) return {false, error_index}; else ++error_index;
        ass.erase(it);
    }
    return {true, error_index};
}
pbui E3(const formula& F){// variable replacement in relation
    ui error_index = 0;// (x1 = y1 ∧ ... xn = yn) ⇒ (R(x1, ... xn) ⇒ R(y1, ... yn))
    if(!F.is_imply()) return {false, error_index}; else ++error_index;
    formula* R = F.right.get();// R(x1, ... xn) ⇒ R(y1, ... yn)
    formula* L = F.left.get();// x1 = y1 ∧ ... xn = yn
    if(!L->is_and()) return {false, error_index}; else ++error_index;

    spuiui ass;
    vf_ prev, next = {L};
    while(!next.empty()){
        prev = std::move(next);
        next.clear();
        for(auto& F1:prev){
            if(F1->is_and()){
                next.push_back(F1->left.get());
                next.push_back(F1->right.get());
            }else if(F1->is_rel()){
                if(F1->index || F1->op.size()!=2 || !F1->op[0] || !F1->op[1]){
                    cerr << RED << "E3 1";
                    exit(1);
                }
                if(F1->op[0]->type != v || F1->op[1]->type != v) return {false, error_index}; else ++error_index;
                ass.insert({F1->op[0]->index, F1->op[1]->index});
                ass.insert({F1->op[1]->index, F1->op[0]->index});
            }else return {false, error_index};
            ++error_index;
        }
    }

    if(!R->is_imply()) return {false, error_index}; else ++error_index;
    L = R->left.get();// R(x1, ... xn)
    R = R->right.get();// R(y1, ... yn)
    if(!L->is_rel()) return {false, error_index}; else ++error_index;
    if(!R->is_rel()) return {false, error_index}; else ++error_index;
    if(L->index != R->index) return {false, error_index}; else ++error_index;

    ui n = L->op.size();
    if(R->op.size() != n) return {false, error_index}; else ++error_index;
    for(ui i=0; i<n; ++i){
        if(!L->op[i] || !R->op[i]){
            cerr << RED << "E3 2";
            exit(1);
        }
        if(L->op[i]->type != v || R->op[i]->type != v) return {false, error_index}; else ++error_index;
        auto it = ass.find({L->op[i]->index, R->op[i]->index});
        if(it == ass.end()) return {false, error_index}; else ++error_index;
        ass.erase(it);
    }
    return {true, error_index};
}
pbui Q1(const formula& F){// Universal instantiation ∀x φ ⇒ (x substituted for t in φ) if substitutable
    ui error_index = 0;
    if(!F.is_imply()) return {false, error_index}; else ++error_index;
    formula* R = F.right.get();// x substituted for t in φ if substitutable
    formula* L = F.left.get();// ∀x φ
    if(!L->is_for_all()) return {false, error_index}; else ++error_index;
    ui x = L->index;
    L = L->right.get();
    // L->simplify();
    // R->simplify();
    term* t = L->substitute(x, *R);
    if(!t) return {false, error_index}; else ++error_index;
    bool answer = R->substitutable(x, *t);
    delete t;
    return {answer, error_index};
}
pbui Q2(const formula& F){// Existential generalisation (x substituted for t in φ) ⇒ ∃x φ if substitutable
    ui error_index = 0;
    if(!F.is_imply()) return {false, error_index}; else ++error_index;
    formula* L = F.left.get();// x substituted for t in φ if substitutable
    formula* R = F.right.get();// ∃x φ
    L->simplify();
    R->simplify();
    // if(!L->left || L->right) return {false, error_index}; else ++error_index;
    // L = L->left.get();

    if(!R->is_exists()) return {false, error_index}; else ++error_index;
    ui index = R->index;
    R = R->right.get();
    term* t = R->substitute(index, *L);
    if(!t) return {false, error_index}; else ++error_index;
    bool answer = L->substitutable(index, *t);
    delete t;
    return {answer, error_index};
}
pbui PC(const u_sf_& prem, const formula& conc){// Propositional Calculus
    ui error_index = 0;
    u_mf_u_pp f_to_p;
    u_mp_u_pf p_to_f;
    ui size = 0;
    prop* final = conc.form(f_to_p, p_to_f, size);
    prop* prem_seq = nullptr;
    for(auto& F:prem){
        prop* temp = F->form(f_to_p, p_to_f, size);
        if(!prem_seq) prem_seq = temp;
        else{
            prem_seq = new prop(u_pp(temp), u_pp(prem_seq));
            prem_seq->index = 1;
        }
    }
    if(prem_seq){
        final = new prop(u_pp(prem_seq), u_pp(final));
        final->index = 2;
    }
    bool answer = final->truth();
    delete final;
    return {answer, error_index};
}
pbui QR1(const u_sf_& prem, const formula& conc){// {ψ ⇒ φ} ψ ⇒ (∀xφ) where x is not free in ψ and not bounded in φ
    ui error_index = 0;
    if(prem.size() != 1) return {false, error_index}; else ++error_index;
    const formula& L = **prem.begin();// ψ ⇒ φ
    if(!L.is_imply()) return {false, error_index}; else ++error_index;
    formula* φ = L.right.get();
    formula* ψ = L.left.get();
    
    if(!conc.is_imply()) return {false, error_index}; else ++error_index;
    if(*ψ != *conc.left) return {false, error_index}; else ++error_index;
    formula* R2 = conc.right.get();// ∀xφ
    ui x = R2->index;
    if(!R2->is_for_all()) return {false, error_index}; else ++error_index;
    R2 = R2->right.get();// φ
    cout << YELLOW << "x = " << x << " *R2 = " << *R2 << endl;
    cout << "R2->bounded() = ";
    for(auto& i:R2->bounded()) cout << i << " ";
    cout << endl << RESET;
    if(belongs_to(x, R2->bounded())) return {false, error_index}; else ++error_index;
    if(belongs_to(x, ψ->free())) return {false, error_index}; else ++error_index;
    if(!belongs_to(x, R2->free()))
        cerr << RED << "Warning! no such free variable" << endl << RESET;
    return {*φ == *R2, error_index};
}
pbui QR2(const u_sf_& prem, const formula& conc){// {φ ⇒ ψ} (∃xφ) ⇒ ψ where x is not free in ψ and not bounded in φ
    ui error_index = 0;
    if(prem.size() != 1) return {false, error_index}; else ++error_index;
    const formula& L = **prem.begin();// φ ⇒ ψ
    if(!L.is_imply()) return {false, error_index}; else ++error_index;
    formula* φ = L.left.get();
    formula* ψ = L.right.get();

    if(!conc.is_imply()) return {false, error_index}; else ++error_index;
    if(*ψ != *conc.right) return {false, error_index}; else ++error_index;
    formula* R1 = conc.left.get();// ∃xφ
    if(!R1->is_exists()) return {false, error_index}; else ++error_index;
    ui x = R1->index;
    R1 = R1->right.get();// φ
    if(belongs_to(x, R1->bounded())) return {false, error_index}; else ++error_index;
    if(belongs_to(x, ψ->free())) return {false, error_index}; else ++error_index;
    if(!belongs_to(x, R1->free()))
        cerr << RED << "Warning! no such free variable" << endl << RESET;
    return {*φ == *R1, error_index};
}

bool helper(const formula& F, const ui& first, const ui& second){// checks if F is first ∈ second
    if(!F.is_rel()) return false;
    if(F.index != 1) return false;
    if(F.op.size() != 2 || !F.op[0] || !F.op[1]){
        cerr << RED << "helper 1";
        exit(1);
    }
    return true;
}
pbui extension(const formula& F){// ∀x∀y[ ∀z(z∈x ⇔ z∈y) ⇒ x=y]
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui x = F.index;
    formula* G = F.right.get();// ∀y[ ∀z(z∈x ⇔ z∈y) ⇒ x=y]
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui y = G->index;
    G = G->right.get();// ∀z(z∈x ⇔ z∈y) ⇒ x=y
    if(!G->is_imply()) return {false, error_index}; else ++error_index;

    formula* H = G->right.get();// x=y
    if(!H->is_rel()) return {false, error_index}; else ++error_index;
    if(H->index) return {false, error_index}; else ++error_index;// =
    if(H->op.size() != 2 || !H->op[0] || !H->op[1]){
        cerr << RED << "extension 1";
        exit(1);
    }
    if(*H->op[0] != x) return {false, error_index}; else ++error_index;
    if(*H->op[1] != y) return {false, error_index}; else ++error_index;

    G = G->left.get();// ∀z(z∈x ⇔ z∈y)
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui z = G->index;
    G = G->right.get();// z∈x ⇔ z∈y
    if(!G->is_iff()) return {false, error_index}; else ++error_index;
    H = G->right.get();// z∈y
    G = G->left.get();// z∈x
    if(!helper(*H, z, y)) return {false, error_index}; else ++error_index;
    return {helper(*G, z, x), error_index};
}
pbui regularity(const formula& F){// ∀x[{∃a(a∈x)} ⇒ ∃y{y∈x ∧ ¬∃z(z∈y ∧ z∈x)}]
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui x = F.index;
    formula* G = F.right.get();// {∃a(a∈x)} ⇒ ∃y{y∈x ∧ ¬∃z(z∈y ∧ z∈x)}
    if(!G->is_imply()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// ∃y{y∈x ∧ ¬∃z(z∈y ∧ z∈x)}
    G = G->left.get();// ∃a(a∈x)
    if(!G->is_exists()) return {false, error_index}; else ++error_index;
    ui a = G->index;
    G = G->right.get();// a∈x
    if(!helper(*G, a, x)) return {false, error_index}; else ++error_index;

    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    ui y = H->index;
    H = H->right.get();// y∈x ∧ ¬∃z(z∈y ∧ z∈x)
    if(!H->is_and()) return {false, error_index}; else ++error_index;
    G = H->left.get();// y∈x
    if(!helper(*G, y, x)) return {false, error_index}; else ++error_index;
    H = H->right.get();// ¬∃z(z∈y ∧ z∈x)

    if(!H->is_neg()) return {false, error_index}; else ++error_index;
    H = H->left.get();// ∃z(z∈y ∧ z∈x)
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    ui z = H->index;
    H = H->right.get();// z∈y ∧ z∈x
    if(!H->is_and()) return {false, error_index}; else ++error_index;
    G = H->left.get();// z∈y
    if(!helper(*G, z, y)) return {false, error_index}; else ++error_index;
    H = H->right.get();// z∈x
    return {helper(*H, z, x), error_index};
}
pbui specification(const formula& F){// ∀z ∀w₁ ... ∀wₙ ∃y ∀x[x∈y ⇔ {(x∈z) ∧ φ(x, w₁, ... wₙ, z)}] where y is not free in φ
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui z = F.index;
    formula* G = F.right.get();// ∀w₁ ... ∀wₙ ∃y ∀x[x∈y ⇔ {(x∈z) ∧ φ(x, w₁, ... wₙ, z)}] where y is not free in φ
    sui w;
    while(G->is_for_all()){
        w.insert(G->index);
        G = G->right.get();
    }
    if(!G->is_exists()) return {false, error_index}; else ++error_index;// ∃y ∀x[x∈y ⇔ {(x∈z) ∧ φ(x, w₁, ... wₙ, z)}] where y is not free in φ
    ui y = G->index;
    G = G->right.get();// ∀x[x∈y ⇔ {(x∈z) ∧ φ(x, w₁, ... wₙ, z)}] where y is not free in φ
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui x = G->index;
    G = G->right.get();// x∈y ⇔ {(x∈z) ∧ φ(x, w₁, ... wₙ, z)} where y is not free in φ
    if(!G->is_iff()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// (x∈z) ∧ φ(x, w₁, ... wₙ, z) where y is not free in φ
    G = G->left.get();// x∈y
    if(!helper(*G, x, y)) return {false, error_index}; else ++error_index;

    if(!H->is_and()) return {false, error_index}; else ++error_index;
    G = H->left.get();// x∈z
    if(!helper(*G, x, z)) return {false, error_index}; else ++error_index;
    H = H->right.get();// φ(x, w₁, ... wₙ, z) where y is not free in φ
    w.insert(x);
    w.insert(z);
    if(belongs_to(y, w)) return {false, error_index}; else ++error_index;
    return {w == H->free(), error_index};
}
pbui pairing(const formula& F){// ∀x ∀y ∃z[(x∈z) ∧ (y∈z)]
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui x = F.index;
    formula* G = F.right.get();// ∀y ∃z[(x∈z) ∧ (y∈z)]
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui y = G->index;
    G = G->right.get();// ∃z[(x∈z) ∧ (y∈z)]
    if(!G->is_exists()) return {false, error_index}; else ++error_index;
    ui z = G->index;
    G = G->right.get();// (x∈z) ∧ (y∈z)
    if(!G->is_and()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// y∈z
    if(!helper(*H, y, z)) return {false, error_index}; else ++error_index;
    G = G->left.get();// x∈z
    return {helper(*G, x, z), error_index};
}
pbui Union(const formula& F){// ∀B ∃A ∀Y ∀x[(x∈Y ∧ Y∈B) ⇒ x∈A]
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui B = F.index;
    formula* G = F.right.get();// ∃A ∀Y ∀x[(x∈Y ∧ Y∈B) ⇒ x∈A]
    if(!G->is_exists()) return {false, error_index}; else ++error_index;
    ui A = G->index;
    G = G->right.get();// ∀Y ∀x[(x∈Y ∧ Y∈B) ⇒ x∈A]
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui Y = G->index;
    G = G->right.get();// ∀x[(x∈Y ∧ Y∈B) ⇒ x∈A]
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui x = G->index;
    G = G->right.get();// (x∈Y ∧ Y∈B) ⇒ x∈A
    if(!G->is_iff()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// x∈A
    if(!helper(*H, x, A)) return {false, error_index}; else ++error_index;
    G = G->left.get();// x∈Y ∧ Y∈B
    if(!G->is_and()) return {false, error_index}; else ++error_index;
    H = G->right.get();// Y∈B
    if(!helper(*H, Y, B)) return {false, error_index}; else ++error_index;
    G = G->left.get();// x∈Y
    return {helper(*G, x, Y), error_index};
}
pbui replacement(const formula& F){// ∀A ∀w₁ ... ∀wₙ[∀x(x∈A ⇒ ∃!y φ(x, y, A, w₁, ... wₙ))
    // ⇒ ∃B ∀x(x∈A ⇒ ∃y(y∈B ∧ φ(x, y, A, w₁, ... wₙ)))] where B is not free in φ
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui A = F.index;
    formula* G = F.right.get();// ∀w₁ ... ∀wₙ[∀x(x∈A ⇒ ∃!y φ(x, y, A, w₁, ... wₙ))
    // ⇒ ∃B ∀x(x∈A ⇒ ∃y(y∈B ∧ φ(x, y, A, w₁, ... wₙ)))] where B is not free in φ
    sui w;
    while(G->is_for_all()){// ∀x(x∈A ⇒ ∃!y φ(x, y, A, w₁, ... wₙ))
    // ⇒ ∃B ∀x(x∈A ⇒ ∃y(y∈B ∧ φ(x, y, A, w₁, ... wₙ))) where B is not free in φ
        w.insert(G->index);
        G = G->right.get();
    }
    if(!G->is_imply()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// ∃B ∀x(x∈A ⇒ ∃y(y∈B ∧ φ(x, y, A, w₁, ... wₙ))) where B is not free in φ
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    ui B = H->index;
    H = H->right.get();// ∀x(x∈A ⇒ ∃y(y∈B ∧ φ(x, y, A, w₁, ... wₙ))) where B is not free in φ
    if(!H->is_for_all()) return {false, error_index}; else ++error_index;
    ui x = H->index;
    H = H->right.get();// x∈A ⇒ ∃y(y∈B ∧ φ(x, y, A, w₁, ... wₙ)) where B is not free in φ
    if(!H->is_imply()) return {false, error_index}; else ++error_index;
    formula* I = H->right.get();// ∃y(y∈B ∧ φ(x, y, A, w₁, ... wₙ)) where B is not free in φ
    H = H->left.get();// x∈A
    if(!helper(*H, x, A)) return {false, error_index}; else ++error_index;
    if(!I->is_exists()) return {false, error_index}; else ++error_index;
    ui y = I->index;
    I = I->right.get();// y∈B ∧ φ(x, y, A, w₁, ... wₙ) where B is not free in φ
    if(!I->is_and()) return {false, error_index}; else ++error_index;
    H = I->left.get();// y∈B
    if(!helper(*H, y, B)) return {false, error_index}; else ++error_index;
    I = I->right.get();// φ(x, y, A, w₁, ... wₙ) where B is not free in φ
    w.insert(x);
    w.insert(y);
    w.insert(A);
    if(belongs_to(B, w)) return {false, error_index}; else ++error_index;
    if(w != I->free()) return {false, error_index}; else ++error_index;

    G = G->left.get();// ∀x2(x2 ∈ A ⇒ ∃!y2 φ(x2, y2, A, w₁, ... wₙ))
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui x2 = G->index;
    G = G->right.get();// x2 ∈ A ⇒ ∃!y2 φ(x2, y2, A, w₁, ... wₙ)
    if(!G->is_imply()) return {false, error_index}; else ++error_index;
    H = G->right.get();// ∃!y2 φ(x2, y2, A, w₁, ... wₙ)
    G = G->left.get();// x2 ∈ A
    if(!helper(*G, x2, A)) return {false, error_index}; else ++error_index;
    if(!H->is_unique()) return {false, error_index}; else ++error_index;
    ui y2 =  H->index;
    H = H->left.get();// φ(x2, y2, A, w₁, ... wₙ)
    formula J = *H;
    J.change_free(x2, x);
    J.change_free(y2, y);
    return {*I == J, error_index};// destructor of J will be called automatically so no memory leak
}
pbui infinity(const formula& F){// ∃I[∃o {o∈I ∧ ¬∃n(n∈o)} ∧ ∀x{x∈I ⇒ ∃y(y∈I ∧ ∀a[a∈y ⇔ {a∈x ∨ a=x}])}]
    ui error_index = 0;
    if(!F.is_exists()) return {false, error_index}; else ++error_index;
    ui I = F.index;
    formula* G = F.right.get();// ∃o {o∈I ∧ ¬∃n(n∈o)} ∧ ∀x{x∈I ⇒ ∃y(y∈I ∧ ∀a[a∈y ⇔ {a∈x ∨ a=x}])}
    if(!G->is_and()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// ∀x{x∈I ⇒ ∃y(y∈I ∧ ∀a[a∈y ⇔ {a∈x ∨ a=x}])}
    G = G->left.get();// ∃o {o∈I ∧ ¬∃n(n∈o)}
    if(!G->is_exists()) return {false, error_index}; else ++error_index;
    ui o = G->index;
    G = G->right.get();// o∈I ∧ ¬∃n(n∈o)
    formula* J = G->right.get();// ¬∃n(n∈o)
    G = G->left.get();// o∈I
    if(!helper(*G, o, I)) return {false, error_index}; else ++error_index;
    if(!J->is_neg()) return {false, error_index}; else ++error_index;
    J = J->left.get();// ∃n(n∈o)
    if(!J->is_exists()) return {false, error_index}; else ++error_index;
    ui n = J->index;
    J = J->right.get();// n∈o
    if(!helper(*J, n, o)) return {false, error_index}; else ++error_index;

    if(!H->is_for_all()) return {false, error_index}; else ++error_index;
    ui x = H->index;
    H = H->right.get();// x∈I ⇒ ∃y(y∈I ∧ ∀a[a∈y ⇔ {a∈x ∨ a=x}])
    if(!H->is_imply()) return {false, error_index}; else ++error_index;
    G = H->left.get();// x∈I
    if(!helper(*G, x, I)) return {false, error_index}; else ++error_index;
    H = H->right.get();// ∃y(y∈I ∧ ∀a[a∈y ⇔ {a∈x ∨ a=x}])
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    ui y = H->index;
    H = H->right.get();// y∈I ∧ ∀a[a∈y ⇔ {a∈x ∨ a=x}]
    if(!H->is_and()) return {false, error_index}; else ++error_index;
    G = H->left.get();// y∈I
    if(!helper(*G, y, I)) return {false, error_index}; else ++error_index;
    H = H->right.get();// ∀a[a∈y ⇔ {a∈x ∨ a=x}]
    if(!H->is_for_all()) return {false, error_index}; else ++error_index;
    ui a = H->index;
    H = H->right.get();// a∈y ⇔ {a∈x ∨ a=x}
    if(!H->is_iff()) return {false, error_index}; else ++error_index;
    G = H->left.get();// a∈y
    if(!helper(*G, a, y)) return {false, error_index}; else ++error_index;
    H = H->right.get();// a∈x ∨ a=x
    if(!H->is_or()) return {false, error_index}; else ++error_index;
    G = H->left.get();// a∈x
    if(!helper(*G, a, x)) return {false, error_index}; else ++error_index;
    H = H->right.get();// a=x
    if(H->is_rel()) return {false, error_index}; else ++error_index;
    if(H->op.size()!=2 || !H->op[0] || !H->op[1]){
        cerr << RED << "infinity 1";
        exit(1);
    }
    return {*H->op[0] == a && *H->op[1] == x, error_index};
}
pbui power(const formula& F){// ∀x ∃y ∀z[∀t {t∈z ⇒ t∈x} ⇒ z∈y]
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui x = F.index;
    formula* G = F.right.get();// ∃y ∀z[∀t {t∈z ⇒ t∈x} ⇒ z∈y]
    if(!G->is_exists()) return {false, error_index}; else ++error_index;
    ui y = G->index;
    G = G->right.get();// ∀z[∀t {t∈z ⇒ t∈x} ⇒ z∈y]
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui z = G->index;
    G = G->right.get();// ∀t {t∈z ⇒ t∈x} ⇒ z∈y
    if(!G->is_iff()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// z∈y
    if(!helper(*H, z, y)) return {false, error_index}; else ++error_index;
    G = G->left.get();// ∀t {t∈z ⇒ t∈x}
    if(!G->is_for_all()) return {false, error_index}; else ++error_index;
    ui t = G->index;
    G = G->right.get();// t∈z ⇒ t∈x
    if(!G->is_iff()) return {false, error_index}; else ++error_index;
    H = G->right.get();// t∈x
    if(!helper(*H, t, x)) return {false, error_index}; else ++error_index;
    G = G->left.get();// t∈z
    return {helper(*G, t, z), error_index};
}
pbui choice(const formula& F){// ∀x[∃e{e∈x ∧ ¬∃y(y∈e)} ∨ ∃a ∃b ∃c {a∈x ∧ b∈x ∧ c∈a ∧ c∈b ∧ ¬(a=b)}
    // ∨ ∃c ∀e {e∈x ⇒ ∃a(a∈e ∧ a∈c ∧ ∀b[{b∈e ∧ b∈c} ⇒ a=b])}]
    ui error_index = 0;
    if(!F.is_for_all()) return {false, error_index}; else ++error_index;
    ui x = F.index;
    formula* G = F.right.get();// ∃e{e∈x ∧ ¬∃y(y∈e)} ∨ ∃a ∃b ∃c {a∈x ∧ b∈x ∧ c∈a ∧ c∈b ∧ ¬(a=b)}
    // ∨ ∃c ∀e {e∈x ⇒ ∃a(a∈e ∧ a∈c ∧ ∀b[{b∈e ∧ b∈c} ⇒ a=b])}
    if(!G->is_or()) return {false, error_index}; else ++error_index;
    formula* H = G->right.get();// ∃c ∀e {e∈x ⇒ ∃a(a∈e ∧ a∈c ∧ ∀b[{b∈e ∧ b∈c} ⇒ a=b])}
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    ui c = H->index;
    H = H->right.get();// ∀e {e∈x ⇒ ∃a(a∈e ∧ a∈c ∧ ∀b[{b∈e ∧ b∈c} ⇒ a=b])}
    if(!H->is_for_all()) return {false, error_index}; else ++error_index;
    ui e = H->index;
    H = H->right.get();// e∈x ⇒ ∃a(a∈e ∧ a∈c ∧ ∀b[{b∈e ∧ b∈c} ⇒ a=b])
    if(!H->is_iff()) return {false, error_index}; else ++error_index;
    formula* I = H->right.get();// ∃a(a∈e ∧ a∈c ∧ ∀b[{b∈e ∧ b∈c} ⇒ a=b])
    H = H->left.get();// e∈x
    if(!helper(*H, e, x)) return {false, error_index}; else ++error_index;
    if(!I->is_exists()) return {false, error_index}; else ++error_index;
    ui a = I->index;
    I = I->right.get();// a∈e ∧ a∈c ∧ ∀b[{b∈e ∧ b∈c} ⇒ a=b]
    if(!I->is_and()) return {false, error_index}; else ++error_index;
    H = I->left.get();// a∈e ∧ a∈c
    I = I->right.get();// ∀b[{b∈e ∧ b∈c} ⇒ a=b]
    if(!I->is_for_all()) return {false, error_index}; else ++error_index;
    ui b = I->index;
    I = I->right.get();// {b∈e ∧ b∈c} ⇒ a=b
    if(!I->is_imply()) return {false, error_index}; else ++error_index;
    formula* J = I->right.get();// a=b
    if(!J->is_rel()) return {false, error_index}; else ++error_index;
    if(J->op.size()!=2 || !J->op[0] || !J->op[1]){
        cerr << "choice 1";
        exit(1);
    }
    if(*J->op[0] != a || *J->op[1] != b) return {false, error_index}; else ++error_index;
    I = I->left.get();// b∈e ∧ b∈c
    if(!I->is_and()) return {false, error_index}; else ++error_index;
    J = I->right.get();// b∈c
    if(!helper(*J, b, c)) return {false, error_index}; else ++error_index;
    I =  I->left.get();// b∈e;
    if(!helper(*I, b, e)) return {false, error_index}; else ++error_index;

    G = G->left.get();// ∃e{e∈x ∧ ¬∃y(y∈e)} ∨ ∃a ∃b ∃c {a∈x ∧ b∈x ∧ c∈a ∧ c∈b ∧ ¬(a=b)}
    if(!G->is_or()) return {false, error_index}; else ++error_index;
    H = G->right.get();// ∃a ∃b ∃c {a∈x ∧ b∈x ∧ c∈a ∧ c∈b ∧ ¬(a=b)}
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    a = H->index;
    H = H->right.get();// ∃b ∃c {a∈x ∧ b∈x ∧ c∈a ∧ c∈b ∧ ¬(a=b)}
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    b = H->index;
    H = H->right.get();// ∃c {a∈x ∧ b∈x ∧ c∈a ∧ c∈b ∧ ¬(a=b)}
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    c = H->index;
    H = H->right.get();// a∈x ∧ b∈x ∧ c∈a ∧ c∈b ∧ ¬(a=b)
    if(!H->is_and()) return {false, error_index}; else ++error_index;
    I = H->right.get();// ¬(a=b)
    if(!I->is_neg()) return {false, error_index}; else ++error_index;
    I = I->right.get();// a=b
    if(!I->is_rel()) return {false, error_index}; else ++error_index;
    if(I->op.size()!=2 || !I->op[0] || !I->op[1]){
        cerr << RED << "choice 2";
        exit(1);
    }
    if(*I->op[0] != a || *I->op[1] != b) return {false, error_index}; else ++error_index;
    H = H->left.get();// a∈x ∧ b∈x ∧ c∈a ∧ c∈b
    if(!H->is_and()) return {false, error_index}; else ++error_index;
    I = H->right.get();// c∈b
    if(!helper(*I, c, b)) return {false, error_index}; else ++error_index;
    H = H->left.get();// a∈x ∧ b∈x ∧ c∈a
    if(!H->is_and()) return {false, error_index}; else ++error_index;
    I = H->right.get();// c∈a
    if(!helper(*I, c, a)) return {false, error_index}; else ++error_index;
    H = H->left.get();// a∈x ∧ b∈x
    if(!H->is_and()) return {false, error_index}; else ++error_index;
    I = H->right.get();// b∈x
    if(!helper(*I, b, x)) return {false, error_index}; else ++error_index;
    H = H->left.get();// a∈x
    if(!helper(*H, a, x)) return {false, error_index}; else ++error_index;
    G = G->left.get();// ∃e{e∈x ∧ ¬∃y(y∈e)}
    if(!G->is_exists()) return {false, error_index}; else ++error_index;
    e = G->index;
    G = G->right.get();// e∈x ∧ ¬∃y(y∈e)
    if(!G->is_and()) return {false, error_index}; else ++error_index;
    H = G->right.get();// ¬∃y(y∈e)
    if(!H->is_neg()) return {false, error_index}; else ++error_index;
    H = H->left.get();// ∃y(y∈e)
    if(!H->is_exists()) return {false, error_index}; else ++error_index;
    ui y = H->index;
    H = H->right.get();// y∈e
    if(!helper(*H, y, e)) return {false, error_index}; else ++error_index;
    G = G->left.get();// e∈x
    return {helper(*G, e, x), error_index};
}

int main(){
    ofstream coutt("terms.txt");
    ofstream coutf("formulae.txt");
    ofstream coutP("proven.txt");
    ofstream coutp("props.txt"); 
    ofstream coutF("functions.txt");// user-defined
    ofstream coutR("relations.txt");// user-defined
    ofstream coutI("iota.txt");
    vui f_arity = {};
    vui r_arity = {2, 2};// equality, belongs_to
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
    L->axioms["extension"] = extension;
    L->axioms["regularity"] = regularity;
    L->axioms["specification"] = specification;
    L->axioms["pairing"] = pairing;
    L->axioms["Union"] = Union;
    L->axioms["replacement"] = replacement;
    L->axioms["infinity"] = infinity;
    L->axioms["power"] = power;
    L->axioms["choice"] = choice;
    
    
    string input = "Hello";
    while(input != "exit"){
        cout << MAGENTA << "ct, cf, cp, show_t, show_f, show_p, show_P, show_F, show_R, show_I, dt, df, dp, dP, def_f,"
        << " def_r, Cb, Cr, fold, st, sf, sp, rt, rf, rp, spf, ua, ir, iota, exit, load, save, save2, load2:" << RESET;
        cin >> input;
        if(input == "show_t") show_term(L, nullptr);
        if(input == "show_f") show_formula(L, nullptr);
        if(input == "show_p") show_prop(L, nullptr);
        if(input == "show_P") show_proven(L, nullptr);
        if(input == "show_F") show_function(L, nullptr);
        if(input == "show_R") show_relation(L, nullptr);
        if(input == "show_I") show_iota(L, nullptr);
        if(input == "dt") delete_term(L, coutt);
        if(input == "df") delete_formula(L, coutf);
        if(input == "dp") delete_prop(L, coutp);
        if(input == "dP") delete_proven(L, coutP);
        if(input == "fold") fold(L, coutP);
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
        if(input == "def_f") define_function(L, coutF);
        if(input == "def_r") define_relation(L, coutR);
        if(input == "iota") define_iota(L, coutI);
        if(input == "Cb") change_bounded(L, coutP);
        if(input == "Cf") change_free(L, coutP);
        if(input == "exit") break;
        if(input == "save"){
            ofstream couts("save.txt");
            save(L, couts);
        }
        if(input == "load"){
            ifstream cins("save.txt");
            load(L, cins, coutt, coutp, coutf, coutP, coutF, coutR, coutI);
        }
        if(input == "save2"){
            ifstream cins("save.txt");
            ofstream couts2("save2.txt");
            couts2 << cins.rdbuf();
            couts2.close();
            couts2.open("save2.txt", ios::app);
        }
        if(input == "load2"){
            ifstream cins2("save2.txt");
            ofstream couts("save.txt");
            couts << cins2.rdbuf();
            couts.close();
            couts.open("save.txt", ios::app);
        }
    }
    return 0;
}