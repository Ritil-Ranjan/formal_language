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
#define uc unsigned char
#define sc static_cast
#define ppsspuiu_pt pair<pss, puiu_pt>
#define ppsspuiu_pf pair<pss, puiu_pf>
#define msppsspuiu_pt map<string, ppsspuiu_pt>
#define msppsspuiu_pf map<string, ppsspuiu_pf>
#define ppsspuis pair<pss, puis>
#define msppsspuis map<string, ppsspuis>
#define psvpuis pair<string, vpuis>
#define pvsvpuis pair<vs, vpuis>
#define vs_it vs::iterator
#define vsc_it vs::const_iterator
#define cvs_it const vs_it
#define cvsc_it const vsc_it
// #define lcvsc_it list<cvsc_it>
// #define scvsc_it stack<cvsc_it>
// #define lcvsc_it_it lcvsc_it::iterator
// #define lcvsc_itc_it lcvsc_it::const_iterator
// #define clcvsc_it_it const lcvsc_it_it
// #define clcvsc_itc_it const lcvsc_itc_it
// #define sclcvsc_itc_it stack<clcvsc_itc_it>
#define lvsc_it list<vsc_it>
#define svsc_it stack<vsc_it>
#define lvsc_it_it lvsc_it::iterator
#define lvsc_itc_it lvsc_it::const_iterator
#define clvsc_it_it const lvsc_it_it
#define clvsc_itc_it const lvsc_itc_it
#define slvsc_itc_it stack<lvsc_itc_it>
#define pcvsc_itb pair<cvsc_it, bool>
#define vpcvsc_itb vector<pcvsc_itb>
#define pcvs_itb pair<cvs_it, bool>
#define vpcvs_itb vector<pcvs_itb>
// #define vcvs_it vector<cvs_it>
// #define vcvs_it_it vcvs_it::iterator
// #define vcvs_itc_it vcvs_it::const_iterator
// #define cvcvs_it_it const vcvs_it_it
// #define cvcvs_itc_it const vcvs_itc_it
#define pcvsc_itcvsc_it pair<cvsc_it, cvsc_it>
#define pvspcvsc_itcvsc_it pair<vs, pcvsc_itcvsc_it>
#define vvs_it vector<vs_it>
#define vvs_it_it vvs_it::iterator
#define vvs_itc_it vvs_it::const_iterator
#define cvvs_it_it const vvs_it_it
#define cvvs_itc_it const vvs_itc_it
#define msui_it msui::iterator
#define msuic_it msui::const_iterator
#define msppsspuiu_pf_it msppsspuiu_pf::iterator
#define msppsspuiu_pfc_it msppsspuiu_pf::const_iterator
#define pvsc_itb pair<vsc_it, bool>
#define vpvsc_itb vector<pvsc_itb>
#define vvsc_it vector<vsc_it>
#define vvsc_itc_it vvsc_it::const_iterator
#define cvvsc_itc_it const vvsc_itc_it

bool guide = true;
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
inline size_t utf8_len(unsigned char c){
    if(c < 0x80) return 1;
    if((c & 0xE0) == 0xC0) return 2;
    if((c & 0xF0) == 0xE0) return 3;
    if((c & 0xF8) == 0xF0) return 4;
    return 1;
}
// vs tokenize(const string& input){
//     // cout << YELLOW << input << endl;
//     vs answer;
//     string curr;
//     for(auto it = input.begin(); it != input.end();){
//         // for(auto& word:answer) cout << word << " ";
//         // cout << endl;
//         uc c = sc<uc>(*it);
//         cout << c << endl;
//         if(c == ' ' || c == '\n' || c == '\t' || c == ','){
//             if(!curr.empty()){
//                 answer.push_back(curr);
//                 curr = "";
//             }
//             ++it;
//         }else if(c == '(' || c == ')' || c == '=' || c == '%' || c == '^'
//         || c == '+' || c == '-' || c == '*' || c == '/' || c == '<' || c == '>'){
//             if(!curr.empty()){
//                 answer.push_back(curr);
//                 curr = "";
//             }
//             string delimiter(1, c);
//             answer.push_back(delimiter);
//             ++it;
//         }else if(c >= 0xF0 && c <= 0xF7){
//             if(!curr.empty()){
//                 answer.push_back(curr);
//                 curr = "";
//             }
//             for(ui j=0; j<4 && it!=input.end(); ++j) curr += *(it++);
//             if(curr == "∃" && it!=input.end() && *it=='!') curr += *(it++);// for uniquely exists
//             answer.push_back(curr);
//             curr = "";
//         } 
//         // 3. All other characters (ASCII, 2-byte, 3-byte)
//         else{
//             curr += c;
//             it++;
//         }
//     }
//     if(!curr.empty()) answer.push_back(curr);
//     return answer;
// }
vs tokenize(const string& input){
    vs answer;
    string curr;

    for(auto it = input.begin(); it != input.end();){
        unsigned char c = static_cast<unsigned char>(*it);

        // whitespace
        if(c == ' ' || c == '\n' || c == '\t' || c == ','){
            if(!curr.empty()){
                answer.push_back(curr);
                curr.clear();
            }
            ++it;
        }

        // delimiters
        else if(c == '(' || c == ')' || c == '=' || c == '%' || c == '^'
             || c == '+' || c == '-' || c == '*' || c == '/'
             || c == '<' || c == '>'){
            if(!curr.empty()){
                answer.push_back(curr);
                curr.clear();
            }
            answer.emplace_back(1, c);
            ++it;
        }

        // UTF-8 character (1–4 bytes)
        else{
            size_t len = utf8_len(c);

            if(len > 1){
                if(!curr.empty()){
                    answer.push_back(curr);
                    curr.clear();
                }

                string u(it, it + len);
                it += len;

                // special handling for ∃!
                if(u == "∃" && it != input.end() && *it == '!'){
                    u += *it;
                    ++it;
                }

                answer.push_back(u);
            }
            else{
                curr += *it;
                ++it;
            }
        }
    }

    if(!curr.empty()) answer.push_back(curr);
    return answer;
}
// vs raw_tokenize(const string& input){
//     vs answer;
//     string curr;
//     for(auto it = input.begin(); it != input.end();){
//         uc c = sc<uc>(*it);
//         if(c == ' ' || c == '\n' || c == '\t' || c == ','){
//             if(!curr.empty()){
//                 answer.push_back(curr);
//                 curr = "";
//             }
//             curr = c;
//             ++it;
//         }else if(c == '(' || c == ')' || c == '=' || c == '%' || c == '^'
//         || c == '+' || c == '-' || c == '*' || c == '/' || c == '<' || c == '>'){
//             if(!curr.empty()){
//                 answer.push_back(curr);
//                 curr = "";
//             }
//             string delimiter(1, c);
//             answer.push_back(delimiter);
//             ++it;
//         }else if(c >= 0xF0 && c <= 0xF7){
//             if(!curr.empty()){
//                 answer.push_back(curr);
//                 curr = "";
//             }
//             for(ui j=0; j<4 && it!=input.end(); ++j) curr += *(it++);
//             if(curr == "∃" && it!=input.end() && *it=='!') curr += *(it++);// for uniquely exists
//             answer.push_back(curr);
//             curr = "";
//         }else{
//             curr += c;
//             it++;
//         }
//     }
//     if(!curr.empty()) answer.push_back(curr);
//     return answer;
// }
vs raw_tokenize(const string& input){
    vs answer;
    string curr;

    for(auto it = input.begin(); it != input.end();){
        unsigned char c = static_cast<unsigned char>(*it);

        // whitespace
        if(c == ' ' || c == '\n' || c == '\t' || c == ','){
            if(!curr.empty()){
                answer.push_back(curr);
                curr.clear();
            }
            answer.emplace_back(1, c);
            ++it;
        }

        // delimiters
        else if(c == '(' || c == ')' || c == '=' || c == '%' || c == '^'
             || c == '+' || c == '-' || c == '*' || c == '/'
             || c == '<' || c == '>'){
            if(!curr.empty()){
                answer.push_back(curr);
                curr.clear();
            }
            answer.emplace_back(1, c);
            ++it;
        }

        // UTF-8 character (1–4 bytes)
        else{
            size_t len = utf8_len(c);

            if(len > 1){
                if(!curr.empty()){
                    answer.push_back(curr);
                    curr.clear();
                }

                string u(it, it + len);
                it += len;

                if(u == "∃" && it != input.end() && *it == '!'){
                    u += *it;
                    ++it;
                }

                answer.push_back(u);
            }
            else{
                curr += *it;
                ++it;
            }
        }
    }

    if(!curr.empty()) answer.push_back(curr);
    return answer;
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
    vs seq = raw_tokenize(Original);
    string answer;
    for(auto& str:seq){
        if(str == old) answer += New;
        else answer += str;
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
string remove_exist(const string& user_def, ui rank){
    string answer;
    vs seq = raw_tokenize(user_def);
    for(auto it=seq.begin(); it!=seq.end(); ++it){
        if(*it == "∃"){
            --rank;
            if(rank){
                answer += "∃";
                continue;
            }
            answer += "¬∀";
            ++it;
            while(*it == " "){
                answer += *it;
                ++it;
            }
            answer += *it;
            answer += " ¬";
        }else answer += *it;
    }
    return answer;
}
string colour_print(const string& input){
    static const vector<string> colors = {
        "\033[38;5;255m", // white
        "\033[38;5;81m",  // bright cyan
        "\033[38;5;75m",  // blue
        "\033[38;5;42m",  // green
        "\033[38;5;226m", // yellow
        "\033[38;5;196m", // red
        "\033[38;5;201m", // magenta
    };
    const string RESET = "\033[0m";
    string output;
    int depth = 0;
    output += colors[0];
    for(char c: input){
        if(c == '('){
            depth++;
            output += c;
            output += colors[depth % colors.size()];
        }else if(c == ')'){
            output += c;
            depth = max(0, depth - 1);
            output += colors[depth % colors.size()];
        }else output += c;
    }
    output += RESET;
    return output;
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
    ui var_count;
    vpuis f_arity;// arity, name
    vpuis r_arity;// arity, name
    msui function_map;// name -> index
    msui relation_map;// name -> index

    vpuis f_custom;// arity, name
    vpuis r_custom;// arity, name
    vpuis iota_arity;// arity(function i.e. excluding scoped variable), name
    msppsspuiu_pt function_custom;// name -> {{user_def, save_def}, {index, term}} // save_def may contain term names
    msppsspuiu_pf relation_custom;// name -> {{user_def, save_def}, {index, formula}} // save_def may contain quantifiers, connectives, term and formula names
    msppsspuiu_pf iota_map;// name -> {{user_def, save_def}, {index, formula}} // save_def may contain quantifiers, connectives, term and formula names
    
    msppssu_pt term_map;// name -> {{user def, save def}, term} // save_def may contain term names
    msppssu_pp prop_map;// name -> {{user def, save def}, prop} // save_def may contain prop names
    msppssu_pf formula_map;// name -> {{user def, save def}, formula} // save_def may contain quantifiers, connectives, term and formula names
    msppssu_pf proven_map;// name -> {{user def, save def}, formula} // save_def may contain quantifiers, connectives, term and formula names
    
    msFpbuif axioms;// name -> condition when a given formula is an axiom
    msFpbuiu_sf_f inference_rules;// name -> {set of premises, conclusion}
    
    language(const vpuis& f_arity = {}, const vpuis& r_arity = {}): f_arity(f_arity), r_arity(r_arity), var_count(0){
        for(ui i=0; i<f_arity.size(); ++i) function_map[f_arity[i].second] = i;
        for(ui i=0; i<r_arity.size(); ++i) relation_map[r_arity[i].second] = i;
    }
    language(const vui& f_arity1 = {}, const vui& r_arity1 = {}): var_count(0){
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
    bool valid_name(const string& str){
        if(term_map.count(str)) return false;
        if(formula_map.count(str)) return false;
        if(function_map.count(str)) return false;
        if(function_custom.count(str)) return false;
        if(relation_map.count(str)) return false;
        if(relation_custom.count(str)) return false;
        if(iota_map.count(str)) return false;
        return true;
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

        term* answer = new term(*it->second.second.second);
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
        // cout << YELLOW << "check formula 1 " << *this << RESET << endl;
        // useless = getchar();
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
        // cout << YELLOW << "check formula 2 " << *this << RESET << endl;
        // useless = getchar();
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
                return "\u2203!v" + sub(index) + string(*left);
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
    bool change_free(const ui& old, const ui& New){// true iff meaning is lost
        if(left){
            if(right){
                bool answer = left->change_free(old, New);
                return right->change_free(old, New) || answer;
            }
            if(!quantifier) return left->change_free(old, New);
            if(index != old && index != New) return left->change_free(old, New);
            if(index == New){
                left->change_free(old, New);
                return true;
            }
            return false;
        }
        if(right && index != old && index != New) return right->change_free(old, New);
        if(right && index == New){
            right->change_free(old, New);
            return true;
        }
        if(!right) for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::change_free 1";
                exit(1);
            }
            Term->change_free(old, New);
        }
        return false;
    }
    bool change_bounded(const ui& old, const ui& New){// true iff meaning is lost
        if(left){
            if(right){
                bool answer = left->change_bounded(old, New);
                return right->change_bounded(old, New) || answer;
            }
            if(!quantifier) return left->change_bounded(old, New);
            if(index == old){
                bool answer = belongs_to(New, free());
                index = New;
                return left->change_free(old, New) || answer;
            }
            return left->change_bounded(old, New);
        }
        if(right){
            if(index == old){
                bool answer = belongs_to(New, free());
                index = New;
                return right->change_free(old, New) || answer;
            }
            return right->change_bounded(old, New);
        }
        return false;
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
                if(rank) --rank;
                if(!rank){
                    if(belongs_to(New, free())){// If New is free variable then making old to New will lose truth.
                        cerr << RED << "formula::change_bounded 1";
                        exit(1);
                    }// This block becomes automatically covered in the only caller function it so it can be removed
                    index = New;
                    left->change_free(old, New);
                }
            }// 'ELSE' has been dropped here to account for nested scoping
            left->change_bounded(old, New, rank);
            return;
        }
        if(right){
            if(index == old){
                if(rank) --rank;
                if(!rank){
                    if(belongs_to(New, free())){// If New is free variable then making old to New will lose truth.
                        cerr << RED << "formula::change_bounded 2";
                        exit(1);
                    }
                    index = New;
                    right->change_free(old, New);        
                }
            }// 'ELSE' has been dropped here to account for nested scoping
            right->change_bounded(old, New, rank);
        }
    }
    bool change_all(const ui& old, const ui& New){// true iff meaning is lost
        if(left){
            if(right) return left->change_all(old, New) || right->change_all(old, New);
            if(!quantifier) return left->change_all(old, New);
            if(index == New && belongs_to(old, free())){
                left->change_all(old, New);
                return true;
            }
            return left->change_all(old, New);
        }
        if(right){
            if(index == New && belongs_to(old, free())){
                right->change_all(old, New);
                return true;
            }
            return left->change_all(old, New);
        }
        for(auto& Term:op){
            if(!Term){
                cerr << RED << "formula::change_all 1";
                exit(1);
            }
            Term->change_free(old, New);
        }
        return false;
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
            if(change_bounded(x, curr)){
                cerr << RED << "formula::normalize 1";
                exit(1);
            }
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
    void remove_unique(ui& rank, const ui& y){// (¬∀x ¬φ(x)) ∧ ∀x∀y(φ(x) ∧ φ(y) ⇒ x=y)
        // Here y is the new index given by user
        if(!rank) return;
        if(is_unique()){
            --rank;
            if(rank) return left->remove_unique(rank, y);
            formula* f1 = new formula(*left);// φ(x)
            formula* f2 = new formula(*left);// φ(x)
            if(f2->change_free(index, y)){// φ(y)
                cerr << RED << "formula::remove_unique 1";
                exit(1);
            }
            f1 = new formula(L, u_pf(f2), 1, u_pf(f1));// φ(x) ∧ φ(y)
            
            term* t1 = new term(L, v, index);// x
            term* t2 = new term(L, v, y);// y
            vu_pt op;
            op.push_back(u_pt(t1));
            op.push_back(u_pt(t2));
            f2 = new formula(L, std::move(op));// x = y
            f2 = new formula(L, u_pf(f2), 2, u_pf(f1));// φ(x) ∧ φ(y) ⇒ x=y
            f2 = new formula(L, u_pf(f2), y);// ∀y(φ(x) ∧ φ(y) ⇒ x=y)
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
        if(left) left->remove_unique(rank, y);
        if(right) right->remove_unique(rank, y);
    }
    void remove_all_quantifiers(vui::iterator& it, const vui::iterator& end){
        if(right && !left && quantifier){// remove ∃
            right->remove_all_quantifiers(it, end);
            formula* f1 = new formula(L, nullptr, 0, std::move(right));
            formula* f2 = new formula(L, u_pf(f1), index);
            left = u_pf(f2);
            right = nullptr;
            quantifier = false;
            index = 0;
            return;
        }
        if(left && !right && quantifier){// remove ∃!
            if(it == end){
                cerr << RED << "formula::remove_all_quantifiers 1";
                exit(1);
            }
            ui y = *(it++);
            left->remove_all_quantifiers(it, end);
            formula* f1 = new formula(*left);// φ(x)
            formula* f2 = new formula(*left);// φ(x)
            if(f2->change_free(index, y)){;// φ(y)
                cerr << RED << "formula::remove_all_quantifiers 2";
                exit(1);
            }
            f1 = new formula(L, u_pf(f2), 1, u_pf(f1));// φ(x) ∧ φ(y)
            
            term* t1 = new term(L, v, index);// x
            term* t2 = new term(L, v, y);// y
            vu_pt op;
            op.push_back(u_pt(t1));
            op.push_back(u_pt(t2));
            f2 = new formula(L, std::move(op));// x = y
            f2 = new formula(L, u_pf(f2), 2, u_pf(f1));// φ(x) ∧ φ(y) ⇒ x=y
            f2 = new formula(L, u_pf(f2), y);// ∀y(φ(x) ∧ φ(y) ⇒ x=y)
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
        if(left) left->remove_all_quantifiers(it, end);
        if(right) right->remove_all_quantifiers(it, end);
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
        if(!it->second.second.second){
            cerr << RED << "formula::unfold_relation 3";
            exit(1);
        }

        formula* F = new formula(*it->second.second.second);
        ui curr = 0;
        sui temp = free();
        for(auto& i:F->bounded()){
            while(belongs_to(curr, temp)) ++curr;
            if(F->change_bounded(i, curr)){
                cerr << RED << "formula::unfold_relation 4";
                exit(1);
            }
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
    void unfold_iota(const vu_pt::const_iterator& op_it, const ui& u, const ui& v){// CHECK ONCE
        // iota_term = g(y1, y2, ... yn) AND *this = Ψ(iota_term, z1, z2, ...zm)
        if(!*op_it){
            cerr << RED << "formula::unfold_iota 1";
            exit(1);
        }
        if((*op_it)->type != i){// the required index of Ψ must be the iota term
            cerr << RED << "formula::unfold_iota 2";
            exit(1);
        }
        ui iota_index = (*op_it)->index;
        if(L->iota_arity.size() <= iota_index){
            cerr << RED << "formula::unfold_iota 3";
            exit(1);
        }
        ui n = L->iota_arity[iota_index].first;
        if((*op_it)->op.size() != n){
            cerr << RED << "formula::unfold_iota 4";
            exit(1);
        }
        string name = L->iota_arity[iota_index].second;
        auto iti = L->iota_map.find(name);
        if(iti == L->iota_map.end()){
            cerr << RED << "formula::unfold_iota 5";
            exit(1);
        }
        if(!iti->second.second.second){
            cerr << RED << "formula::unfold_iota 6";
            exit(1);
        }

        formula* temp = new formula(*iti->second.second.second);// ∃!x (Φ(x, d0, d1, d2, ... dn-1))
        if(!temp->is_unique()){
            cerr << RED << "formula::unfold_iota 7";
            exit(1);
        }
        sui iota_var = temp->free();
        if(belongs_to(u, iota_var) || belongs_to(v, iota_var)){
            cerr << RED << "formula::unfold_iota 8";
            exit(1);
        }
        iota_var = temp->bounded();
        if(belongs_to(u, iota_var) || belongs_to(v, iota_var)){
            cerr << RED << "formula::unfold_iota 9";
            exit(1);
        }
        // x is temp->index;
        formula* Φ2 = new formula(*temp->left);// Φ(x, d0, d1, d2, ... dn-1)
        if(Φ2->change_free(temp->index, v)){// Φ(v, d0, d1, d2, ... dn-1)
            cerr << RED << "formula::unfold_iota 10";
            exit(1);
        }
        formula* Φ1 = std::move(temp->left).get();// Φ(x, d0, d1, d2, ... dn-1)
        if(Φ1->change_free(temp->index, u)){// Φ(u, d0, d1, d2, ... dn-1)
            cerr << RED << "formula::unfold_iota 11";
            exit(1);
        }
        delete temp;

        for(ui i=0; i<n; ++i){
            if(!(*op_it)->op[i]){
                cerr << RED << "formula::unfold_iota 12";
                exit(1);
            }
            // if(i == op_it) continue;// z or u will be untouched
            Φ1->dummy_substitute(i, *op[i]);// Φ(u, y1, y2, ... yn)
            Φ2->dummy_substitute(i, *op[i]);// Φ(v, y1, y2, ... yn)
        }
        ui iota_pos = op_it - op.begin();
        formula* Ψ = new formula(L, std::move(op), index, quantifier);// Ψ(iota_term, z1, z2, ... zm)
        Ψ->op[iota_pos] = u_pt(new term(L, te::v, u));// Ψ(u, z1, z2, ... zm)
        op.clear();

        term* t1 = new term(L, te::v, u); // u
        term* t2 = new term(L, te::v, v); // v
        vu_pt temp2;
        temp2.emplace_back(t2);
        temp2.emplace_back(t1);
        formula* f1 = new formula(L, std::move(temp2), 0);// v = u
        f1 = new formula(L, u_pf(f1), 2, u_pf(Φ2));// Φ(v, y's) ⇒ v = u
        f1 = new formula(L, u_pf(f1), v, nullptr);// ∀v (Φ(v, y's) ⇒ v = u)
        f1 = new formula(L, u_pf(f1), 1, u_pf(Φ1));// Φ(u, y's) ∧ ∀v (Φ(v, y's) ⇒ v = u)
        f1 = new formula(L, u_pf(Ψ), 1, u_pf(f1));// Φ(u, y's) ∧ ∀v (Φ(v, y's) ⇒ v = u) ∧ Ψ(u, z's)
        right = u_pf(f1);
        index = u;
        quantifier = true;
    }
    ui remove_iota(ui rank, const ui& i_index, const ui& u, const ui& v){//u and v are outer and inner indices respectively
        if(!rank) return op.size();
        // for(ui i=0; i<op.size(); ++i){
        //     if(!rank) return;
        //     if(!op[i]){
        //         cerr << "formula::remove_iota 1";
        //         exit(1);
        //     }
        //     if(op[i]->type == i && op[i]->index == i_index){
        //         --rank;
        //         if(!rank) unfold_iota(i, u, v);
        //     }
        // }
        ui answer = op.size();
        for(auto it=op.begin(); it!=op.end(); ++it){
            if(!rank) return false;
            if(!*it){
                cerr << "formula::remove_iota 1";
                exit(1);
            }
            if((*it)->type == i && (*it)->index == i_index){
                --rank;
                if(!rank){
                    unfold_iota(it, u, v);
                    answer = (it - op.begin());
                }
            }
        }
        if(left){
            ui temp = left->remove_iota(rank, i_index, u, v);
            if(answer == op.size()) answer = temp;
        }
        if(right){
            ui temp = right->remove_iota(rank, i_index, u, v);
            if(answer == op.size()) answer = temp;
        }
        return answer;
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

void next(const vs::const_iterator& end, vs::const_iterator& it){
    if(it == end){
        cerr << RED << "next reached end early" << RESET << endl;
        return;
    }
    ++it;
    while(it != end && (*it == " " || *it == "(" || *it == ")" || *it == ",")) ++it;
}
pbui find_repeat_term(const s_pl& L, const vs::const_iterator& end, const vs::const_iterator& it){// {is formula, index}
    if(it == end){
        cerr << RED << "find_repeat_term 1";
        exit(1);
    }
    auto itf = L->function_map.find(*it);
    auto itg = L->function_custom.find(*it);
    auto iti = L->iota_map.find(*it);
    auto itt = L->term_map.find(*it);
    if(itf == L->function_map.end()){
        if(itg == L->function_custom.end()){
            if(iti == L->iota_map.end()){
                if(itt == L->term_map.end()){
                    // cerr << RED << "find_repeat_term unknown symbol " << *it << RESET << endl;
                    return {true, 0};// for signalling that find_repeat_formula() should be used instead
                }else return {false, 0};
            }else return {false, iti->second.second.first};
        }else return {false, itg->second.second.first};
    }
    return {false, itf->second};
}
void term_end(const s_pl& L, const vs::const_iterator& end, vs::const_iterator& it){// will stop just before next term or at end
    while(it != end && (*it == " " || *it == "(" || *it == ")" || *it == ",")) ++it;
    if(it == end){
        cerr << RED << "term_end 1";
        exit(1);
    }
    pbui repeat = find_repeat_term(L, end, it);// time can be traded for space
    if(repeat.first){// must be a term
        cerr << RED << "term_end 2";
        exit(1);
    }
    for(ui i=0; i<repeat.second; ++i){
        ++it;
        term_end(L, end, it);
    }
    next(end, it);
    if(it == end) return;
    repeat = find_repeat_term(L, end, it);
    while(!repeat.first && repeat.second == 2){
        ++it;
        term_end(L, end, it);
        next(end, it);
        if(it == end) return;
        repeat = find_repeat_term(L, end, it);
    }
    --it;
}
pbui find_repeat_formula(const s_pl& L, const vs::const_iterator& end, const vs::const_iterator& it){// {is term, index}
    // false for term, true for formula
    if(it == end){
        cerr << RED << "find_repeat_formula 1";
        exit(1);
    }
    auto itr = L->relation_map.find(*it);
    auto its = L->relation_custom.find(*it);
    auto itf = L->formula_map.find(*it);
    if(itr == L->relation_map.end()){
        if(its == L->relation_custom.end()){
            if(itf == L->formula_map.end()){
                if(*it == "¬") return {true, 1};
                if(*it == "=" || *it == "∈") return {false, 2};
                if(*it == "∧" || *it == "∨" || *it == "⇒" || *it == "⇔") return {true, 2};
                if(*it == "∀" || *it == "∃" || *it == "∃!") return {true, 3};// a variable followed by formula
                //// cerr << RED << "find_repeat_formula unknown symbol " << *it << RESET << endl;
                return {true, 0};// for signalling that find_repeat_term() should be used instead
            }else return {false, 0};//// false or true does no matter
        }else return {false, its->second.second.first};
    }
    return {false, itr->second};
}
void formula_end(const s_pl& L, const vs::const_iterator& end, vs::const_iterator it){// will stop just before next formula or at end
    while(it != end && (*it == " " || *it == "(" || *it == ")" || *it == ",")) ++it;
    if(it == end){
        cerr << RED << "formula_end 1";
        exit(1);
    }
    pbui repeat = find_repeat_formula(L, end, it);
    if(repeat.first){
        if(!repeat.second){
            term_end(L, end, it);
            next(end, it);
            if(it == end){
                cerr << RED << "formula_end 2";
                exit(1);
            }
            if(find_repeat_formula(L, end, it) != make_pair(false, 2)){
                cerr << RED << "formula_end 3";
                exit(1);
            }
            ++it;
            term_end(L, end, it);
        }else if(repeat.second == 3){
            next(end, it);
            if(it == end){
                cerr << RED << "formula_end 4";
                exit(1);
            }
            auto itt = L->term_map.find(*it);
            if(itt == L->term_map.end()){
                cerr << RED << "formula_end 5";
                exit(1);
            }
            if(!itt->second.second){
                cerr << RED << "formula_end 6";
                exit(1);
            }
            if(itt->second.second->type != v){
                cerr << RED << "formula_end 7";
                exit(1);
            }
            ++it;
            formula_end(L, end, it);
        }else for(ui i=0; i<repeat.second; ++i){
            ++it;
            formula_end(L, end, it);
        }
    }else{
        for(ui i=0; i<repeat.second; ++i){
            ++it;
            term_end(L, end, it);
        }
    }
    next(end, it);
    if(it == end) return;
    repeat = find_repeat_formula(L, end, it);
    while(repeat.first || repeat.second == 2){
        ++it;
        formula_end(L, end, it);
        next(end, it);
        if(it == end) return;
        repeat = find_repeat_formula(L, end, it);
    }
    --it;
}
string change_bounded(const s_pl& L, const string& Original, const string& old, const string& New, ui rank){
    vs seq = raw_tokenize(Original);
    vs::iterator start;
    for(auto it=seq.begin(); it!=seq.end(); ++it){// find
        if(*it == "∀"){
            ++it;
            while(it!=seq.end() && (*it == " " || *it == "(" || *it == ")" || *it == ",")) ++it;
            if(it == seq.end()){
                cerr << RED << "change_bounded 1";
                exit(1);
            }
            if(*it == old){
                --rank;
                if(rank) continue;
                start = it;
                *it = New;
                break;
            }
        }
    }
    auto last = start;
    auto end = seq.end();
    formula_end(L, end, last);
    ++last;

    for(auto it=start; it!=last; ++it){
        if(*it == "∀"){
            ++it;
            while(it<last && (*it == " " || *it == "(" || *it == ")" || *it == ",")) ++it;
            if(it == last){
                cerr << RED << "change_bounded 2";
                exit(1);
            }
            if(*it == old){
                cerr << RED << "change_bounded nested scoping";
                exit(1);
            }
        }
        if(*it == old) *it = New;
    }

    string answer;
    for(auto& word:seq) answer += word;
    return answer;
}
string remove_unique(const s_pl& L, const string& user_def, ui rank, const string& y){
    string φ_x, φ_y, x, answer;
    vs tokenzisation = raw_tokenize(user_def);
    bool φ_reached = false;
    auto start = tokenzisation.begin();
    vs::iterator answer_begin;
    // ui x_index;
    for(; start!=tokenzisation.end(); ++start){
        if(φ_reached){
            if(*start == " " || *start == "(" || *start == ")" || *start == ",") continue;
            auto itt = L->term_map.find(*start);
            if(itt == L->term_map.end()){
                cerr << RED << "remove_unique 1";
                exit(1);
            }
            x = itt->first;
            if(!itt->second.second){
                cerr << RED << "remove_unique 2";
                exit(1);
            }
            if(itt->second.second->type != v){
                cerr << RED << "remove_unique 3";
                exit(1);
            }
            // x_index = itt->second.second->index;
            ++start;
            break;
        }
        if(*start != "∃!") continue;
        --rank;
        if(rank) continue;
        φ_reached = true;
        answer_begin = start;
    }
    if(rank){
        cerr << RED << "remove_unique 4";
        exit(1);
    }

    auto last = start;
    formula_end(L, tokenzisation.end(), last);
    ++last;
    for(auto it=start; it!=last; ++it) φ_x += *it;
    φ_y = substitute_user(φ_x, x, y);
    for(auto it=tokenzisation.begin(); it!=answer_begin; ++it) answer += *it;// ((¬∀x ¬(φ_x)) ∧ ∀x∀y((φ_x) ∧ (φ_y) ⇒ x=y))
    answer += "((¬∀" + x + " ¬(" + φ_x + ")) ∧ ∀" + x + "∀" + y;
    answer += "((" + φ_x + ") ∧ (" + φ_y + ") ⇒ " + x + "=" + y + "))";
    for(auto it=last; it!=tokenzisation.end(); ++it) answer += *it;
    return answer;

}
pbui find_arity(const s_pl& L, cvsc_it& end, cvsc_it& it){// {is_term, arity}
    if(it == end){
        cerr << RED << "find_arity 1";
        exit(1);
    }
    auto itf = L->function_map.find(*it);
    auto itg = L->function_custom.find(*it);
    auto iti = L->iota_map.find(*it);
    auto itT = L->term_map.find(*it);
    auto itr = L->relation_map.find(*it);
    auto its = L->relation_custom.find(*it);
    auto itF = L->formula_map.find(*it);
    if(itf == L->function_map.end()){
        if(itg == L->function_custom.end()){
            if(iti == L->iota_map.end()){
                if(itT == L->term_map.end()){
                    if(itr == L->relation_map.end()){
                        if(its == L->relation_custom.end()){
                            if(itF == L->formula_map.end()){
                                if(*it == "¬") return {false, 1};
                                if(*it == "=" || *it == "∈") return {false, 2};
                                if(*it == "∧" || *it == "∨" || *it == "⇒" || *it == "⇔") return {false, 2};
                                if(*it == "∀" || *it == "∃" || *it == "∃!") return {false, 3};
                                cerr << RED << "find_arity 2";
                                exit(1);
                            }else return {false, 0};
                        }else return {false, its->second.second.first};
                    }else return {false, itr->second};
                }else return {true, 0};
            }else return {true, iti->second.second.first};
        }else return {true, itg->second.second.first};
    }
    return {true, itf->second};
}
// lcvsc_it list_iterator(const s_pl& L, const vs& input){
//     lcvsc_it answer;
//     sclcvsc_itc_it last_bracket;
//     for(auto it=input.begin(); ; ++it){
//         while(it != input.end() && (*it == " " || *it == ",")) ++it;
//         if(it == input.end()) break;
//         if(*it == "("){
//             answer.push_back(it);
//             last_bracket.push(--answer.end());
//             continue;
//         }
//         if(*it == ")"){
//             if(!last_bracket.empty()){
//                 answer.erase(last_bracket.top());
//                 last_bracket.pop();
//             }
//             continue;
//         }
//         pbui temp = find_arity(L, input.end(), it);
//         if(temp.second != 2) answer.push_back(it);
//         else{
//             if(!last_bracket.empty()){
//                 auto it2 = last_bracket.top();
//                 ++it2;
//                 answer.insert(it2, it);
//             }else answer.push_front(it);
//         }
//     }
//     auto it1 = answer.begin();
//     while(it1 != answer.end()){
//         if(**it1 == "(") answer.erase(it1);
//         else ++it1;
//     }
//     return answer;
// }
void polish_iterator(const s_pl& L, vpvsc_itb& seq, const ui& start, const ui& size, ui& curr){
    // may contain brackets, quantifiers, connectives, function names, term names, relation names and formula names
    if(start >= size) return;
    while(curr < size){// recursion
        if(*seq[curr].first == "("){
            ++curr;
            ui temp = curr;
            polish_iterator(L, seq, temp, size, curr);
        }
        if(curr >= size) break;
        if(*seq[curr].first == ")") break;
        ++curr;
    }
    ui end = curr;
    if(end < size) seq[end].second = true;

    curr = start;
    while(curr < end){// dealing with quantifiers
        if(*seq[curr].first == "\u2200" || *seq[curr].first == "\u2203"
        || *seq[curr].first == "\u2203!"){
            if(curr + 1 >= end){
                cerr << RED << "polish_iterator 1";
                exit(1);
            }
            seq[curr].second = true;
            seq[curr + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    while(curr < end){// unary symbols(functions, relations and ¬)
        auto itf = L->function_map.find(*seq[curr].first);
        auto itr = L->relation_map.find(*seq[curr].first);
        auto itg = L->function_custom.find(*seq[curr].first);
        auto its = L->relation_custom.find(*seq[curr].first);
        auto iti = L->iota_map.find(*seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 1)
        || (itr != L->relation_map.end() && L->r_arity[itr->second].first == 1)
        || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 1)
        || (its != L->relation_custom.end() && L->r_custom[its->second.second.first].first == 1)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 1)
        || *seq[curr].first == "\u00AC"){
            ++curr;
            if(curr == end){
                cerr << RED << "polish_iterator 2";
                exit(1);
            }
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){// binary functions
        if(*seq[curr].first == "(") ++count;
        if(*seq[curr].first == ")"){
            if(!count){
                cerr << RED << "polish_iterator 3";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        auto itf = L->function_map.find(*seq[curr].first);
        auto itg = L->function_custom.find(*seq[curr].first);
        auto iti = L->iota_map.find(*seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 2)
        || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 2)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 2)){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "polish_iterator 4";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                // swap(seq[curr1].second, seq[curr1 + 1].second);
                // swap(*seq[curr1].first, *seq[curr1 + 1].first);
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start){
                // swap(seq[curr1].second, seq[curr1 + 1].second);
                // swap(*seq[curr1].first, *seq[curr1 + 1].first);
                swap(seq[curr1], seq[curr1 + 1]);
            }
            seq[curr1 + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){// binary relations(separately treating = and ∈)
        if(*seq[curr].first == "(") ++count;
        if(*seq[curr].first == ")"){
            if(!count){
                cerr << RED << "polish_iterator 5";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        auto itr = L->relation_map.find(*seq[curr].first);
        auto its = L->relation_custom.find(*seq[curr].first);
        if((itr != L->relation_map.end() && L->r_arity[itr->second].first == 2)
        || (its != L->relation_custom.end() && L->r_custom[its->second.second.first].first == 2)
        || *seq[curr].first == "=" || *seq[curr].first == "∈"){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "polish_iterator 6";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                // swap(seq[curr1].second, seq[curr1 + 1].second);
                // swap(*seq[curr1].first, *seq[curr1 + 1].first);
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start){
                // swap(seq[curr1].second, seq[curr1 + 1].second);
                // swap(*seq[curr1].first, *seq[curr1 + 1].first);
                swap(seq[curr1], seq[curr1 + 1]);
            }
            seq[curr1 + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){// binary connectives(∨, ∧, ⇒, ⇔)
        if(*seq[curr].first == "(") ++count;
        if(*seq[curr].first == ")"){
            if(!count){
                cerr << RED << "polish_iterator 7";
                exit(1);
            }
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        auto itr = L->relation_map.find(*seq[curr].first);
        if(*seq[curr].first == "\u2228" || *seq[curr].first == "\u2227"
        || *seq[curr].first == "\u21D2" || *seq[curr].first == "\u21D4"){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "polish_iterator 8";
                exit(1);
            }
            seq[curr + 1].second = true;
            while(curr1 >= start){
                if(!seq[curr1].second) break;
                // swap(seq[curr1].second, seq[curr1 + 1].second);
                // swap(*seq[curr1].first, *seq[curr1 + 1].first);
                swap(seq[curr1], seq[curr1 + 1]);
                --curr1;
            }
            if(curr1 >= start){
                // swap(seq[curr1].second, seq[curr1 + 1].second);
                // swap(*seq[curr1].first, *seq[curr1 + 1].first);
                swap(seq[curr1], seq[curr1 + 1]);
            }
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
vvsc_it iterator_list(const s_pl& L, vs& tokenization){
    vpvsc_itb seq;
    for(auto it=tokenization.begin(); it!=tokenization.end(); ++it)
        if(*it != " " && *it != ",") seq.push_back({it, false});
    auto answer2 = tokenization.end();    
    ui curr = 0;
    polish_iterator(L, seq, 0, seq.size(), curr);
    vvsc_it answer1;
    for(auto& [pos, visited]:seq) answer1.push_back(pos);
    return answer1;
}
cvvsc_itc_it find_iterator(const vvsc_it& List, const string& symbol_to_find, ui& rank){
    for(auto it=List.begin(); it!=List.end(); ++it){
        if(**it == symbol_to_find){
            if(rank) --rank;
            if(!rank) return it;
        }
    }
    cerr << RED << "find_iterator 1";
    exit(1);
    return List.begin();
}
string full_term(const s_pl& L, cvsc_it& end, vsc_it& it){
    while(it != end && (*it == " " || *it == "(" || *it == ")" || *it == ",")) ++it;
    if(it == end || *it == "¬" || *it == "∀" || *it == "∃" || *it == "∃!"){
        cerr << RED << "full_term 1";
        exit(1);
    }
    if(L->relation_map.count(*it) || L->relation_custom.count(*it) || L->formula_map.count(*it)){
        cerr << RED << "full_term 2";
        exit(1);
    }
    auto start = it;
    term_end(L, end, it);
    while(it != start && (*it == " " || *it == "(" || *it == ")" || *it == ",")) --it;
    ++it;
    string answer;
    for(auto it2=start; it2!=it; ++it2) answer += *it2;
    return answer;
}
vs find_operands(const s_pl& L, vvsc_itc_it List_it, const ui& arity, cvvsc_itc_it& List_end, cvsc_it& seq_end){
    vs answer;
    if(List_it == List_end){
        cerr << RED << "find_operands 1";
        exit(1);
    }
    ++List_it;// Originally it was pointing to the function itself
    for(ui i=0; i<arity; ++i){
        if(List_it == List_end){
            cerr << RED << "find_operands 2";
            exit(1);
        }
        vsc_it seq_it = *List_it;
        answer.push_back(full_term(L, seq_end, seq_it));
        ++List_it;
    }
    return answer;
}
pcvsc_itcvsc_it term_gap(const s_pl& L, vvsc_itc_it List_it, const ui& arity, cvvsc_itc_it& List_end, cvsc_it& seq_end){
    vsc_it start;
    vsc_it end;
    if(List_it == List_end){
        cerr << RED << "term_gap 1";
        exit(1);
    }
    if(arity != 2) start = *(List_it++);
    else start = *(++List_it);
    for(ui i=0; i<arity; ++i){
        if(List_it == List_end){
            cerr << RED << "term_gap 2";
            exit(1);
        }
        ++List_it;
    }
    --List_it;
    end = *List_it;
    term_end(L, seq_end, end);
    if(end == seq_end) --end;
    while(end > start && (*end == " " || *end == "(" || *end == ")" || *end == ",")) --end;
    if(end <= start){
        cerr << RED << "term_gap 3";
        exit(1);
    }
    ++end;
    return {start, end};
    // auto it1 = function_it;
    // auto it2 = function_it;
    // ++it1;
    // ++it2;
    // string temp;
    // for(ui i=0; i<arity; ++i){
    //     while(it1 != input.end() && (*it1 == " " || *it1 == "(" || *it1 == ")" || *it1 == ",")) ++it1;
    //     if(it1 == input.end()){
    //         cerr << RED << "find_operands 1";
    //         exit(1);
    //     }
    //     term_end(L, input.end(), it2);
    //     if(it2 == input.end()) --it2;
    //     while(it2 > it1 && (*it2 == " " || *it2 == "(" || *it2 == ")" || *it2 == ",")) --it2;
    //     if(it2 <= it1){
    //         cerr << RED << "find_operands 2";
    //         exit(1);
    //     }
    //     ++it2;
    //     while(it1 != it2){
    //         if(it1 == input.end()){
    //             cerr << RED << "find_operands 3";
    //             exit(1);
    //         }
    //         temp += *it1;
    //         ++it1;
    //     }
    //     answer.push_back(temp);
    //     temp.clear();
    // }
    // return {answer, {function_it, it2}};
}
string remove_function(const s_pl& L, const string& user_def, ui rank, const msppsspuiu_pt::iterator& itg){
    // First we search the starting iterator of the user-defined function which we want to remove in user_def
    string answer, function_name = itg->first;
    string function_user_def = itg->second.first.first;
    //* string function_save_def = itg->second.first.second;
    //* ui function_index = itg->second.second.first
    //* function_term = itg->second.second.second
    if(itg->second.second.first >= L->f_custom.size()){
        cerr << RED << "remove_function 1";
        exit(1);
    }
    ui function_arity = L->f_custom[itg->second.second.first].first;
    vs tokenization = raw_tokenize(user_def);
    vvsc_it List = iterator_list(L, tokenization);
    cvvsc_itc_it function_pos = find_iterator(List, function_name, rank);
    if(rank){
        cerr << RED << "remove_function 2";
        exit(1);
    }
    // Then we find all the strings of the operands of that user-defined function
    vs operands = find_operands(L, function_pos, function_arity, List.end(), tokenization.end());
    if(operands.size() != function_arity){
        cerr << RED << "remove_function 3";
        exit(1);
    }
    // Then we find the starting and ending iterator of the whole user-defined term
    auto temp1 = term_gap(L, function_pos, function_arity, List.end(), tokenization.end());
    cvsc_it& start = temp1.first;
    cvsc_it& end = temp1.second;
    // Then we get the definition of the user-defined function and substitute all dummy variables with operands
    for(ui i=0; i<function_arity; ++i)
        function_user_def = substitute_user(function_user_def, "d" + to_string(i), "(" + operands[i] + ")");
    // Then we insert the newly formed string in place of the whole user-defined term
    for(auto it=tokenization.begin(); it!=start; ++it) answer += *it;
    if(function_arity != 2) answer += function_user_def;
    else answer += "(" + function_user_def + ")";
    for(auto it=end; it!=tokenization.end(); ++it) answer += *it;
    return answer;    
    // vs operands(function_arity);
    // vs tokenization = raw_tokenize(user_def);
    // vs::iterator start, last, op_start;
    // for(start=tokenization.begin(); start!=tokenization.end(); ++start){
    //     if(*start == function_name){
    //         --rank;
    //         if(!rank) break;
    //     }
    // }
    // pvsvpuis framework1 = framework(L, user_def);
    // vpuis& arity_name = framework1.second;
    // for(auto it=arity_name.begin(); it!=arity_name.end(); ++it){
    //     if(it->second == function_name){
    //         --rank;
    //         if(!rank){
    //             function_pos = it - arity_name.begin();
    //             remaining_arity = it->first;
    //             break;
    //         }
    //     }
    // }
    // vs tokenization = raw_tokenize(user_def);
    // vs::iterator function_it;
    // for(function_it=tokenization.begin(); function_it!=tokenization.end(); ++function_it){
    //     if(*function_it == function_name){
    //         --rank;
    //         if(!rank) break;
    //     }
    // }
    // if(rank){
    //     cerr << RED << "remove_function 3";
    //     exit(1);
    // }
    // pvspII operands = function_arity == 2? find_binary_operands(L, tokenization, function_it):
    // find_operands(L, tokenization, function_it, function_arity);
    // if(operands.first.size() != function_arity){
    //     cerr << RED << "remove_function 4";
    //     exit(1);
    // }
}
string remove_relation(const s_pl& L, const string& user_def, ui rank, const msppsspuiu_pf::iterator& its){
    // First we search the starting iterator of the user-defined relation which we want to remove in user_def
    // cout << YELLOW << user_def << endl;
    string answer, relation_name = its->first;
    string relation_user_def = its->second.first.first;
    //* string relation_save_def = its->second.first.second;
    //* ui relation_index = its->second.second.first
    //* relation_term = its->second.second.second
    if(its->second.second.first >= L->r_custom.size()){
        cerr << RED << "remove_relation 1";
        exit(1);
    }
    ui relation_arity = L->r_custom[its->second.second.first].first;
    vs tokenization = raw_tokenize(user_def);
    vvsc_it List = iterator_list(L, tokenization);
    cvvsc_itc_it relation_pos = find_iterator(List, relation_name, rank);
    if(rank){
        cerr << RED << "remove_relation 2";
        exit(1);
    }
    // Then we find all the strings of the operands of that user-defined relation
    vs operands = find_operands(L, relation_pos, relation_arity, List.end(), tokenization.end());
    if(operands.size() != relation_arity){
        cerr << RED << "remove_relation 3";
        exit(1);
    }
    // Then we find the starting and ending iterator of the whole user-defined term
    auto temp1 = term_gap(L, relation_pos, relation_arity, List.end(), tokenization.end());
    cvsc_it& start = temp1.first;
    cvsc_it& end = temp1.second;
    ////cout << *start << " and " << *end << endl;
    ////for(auto& str:tokenization) cout << str << " ";
    // Then we get the definition of the user-defined relation and substitute all dummy variables with operands
    for(ui i=0; i<relation_arity; ++i)
        relation_user_def = substitute_user(relation_user_def, "d" + to_string(i), "(" + operands[i] + ")");
    // Then we insert the newly formed string in place of the whole user-defined term
    //* cout << answer << endl;
    for(auto it=tokenization.begin(); it!=start; ++it) answer += *it;
    //* cout << answer << endl;
    if(relation_arity != 2) answer += relation_user_def;
    else answer += "(" + relation_user_def + ")";
    //* cout  << answer << endl;
    for(auto it=end; it!=tokenization.end(); ++it) answer += *it;
    //* cout << answer << endl << RESET;
    return answer; 
    // string answer, relation_name = its->first;
    // string relation_user_def = its->second.first.first;
    // // string relation_save_def = its->second.first.second;
    // if(its->second.second.first >= L->r_custom.size()){
    //     cerr << RED << "remove_relation 1";
    //     exit(1);
    // }
    // if(!rank){
    //     cerr << RED << "remove_relation 2";
    //     exit(1);
    // }
    // ui relation_arity = L->r_custom[its->second.second.first].first;
    // vs tokenization = raw_tokenize(user_def);
    // vs::iterator relation_it;
    // for(relation_it=tokenization.begin(); relation_it!=tokenization.end(); ++relation_it){
    //     if(*relation_it == relation_name){
    //         --rank;
    //         if(!rank) break;
    //     }
    // }
    // if(rank){
    //     cerr << RED << "remove_relation 3";
    //     exit(1);
    // }
    // pvspII operands = relation_arity == 2? find_binary_operands(L, tokenization, relation_it):
    // find_operands(L, tokenization, relation_it, relation_arity);
    // if(operands.first.size() != relation_arity){
    //     cerr << RED << "remove_relation 4";
    //     exit(1);
    // }
    // for(ui i=0; i<relation_arity; ++i)
    //     relation_user_def = substitute_user(relation_user_def, "d" + to_string(i), "(" + operands.first[i] + ")");
    // for(auto it=tokenization.begin(); it!=operands.second.first; ++it) answer += *it;
    // answer += relation_user_def;
    // for(auto it=operands.second.second; it!=tokenization.end(); ++it) answer += *it;
    // return answer;
}
// pcvsc_itcvsc_it atomic_formula_gap(const s_pl& L, vvs_itc_it List_it, const ui& arity, cvcvs_itc_it& List_end, cvsc_it& seq_end){
//     vsc_it start;
//     vsc_it end;
//     if(List_it == List_end){
//         cerr << RED << "atomic_formula_gap 1";
//         exit(1);
//     }
//     if(arity != 2) start = *(List_it++);
//     else start = *(++List_it);
//     for(ui i=0; i<arity; ++i){
//         if(List_it == List_end){
//             cerr << RED << "atomic_formula_gap 2";
//             exit(1);
//         }
//         ++List_it;
//     }
//     --List_it;
//     end = *List_it;
//     term_end(L, seq_end, end);
//     if(end == seq_end) --end;
//     while(end > start && (*end == " " || *end == "(" || *end == ")" || *end == ",")) --end;
//     if(end <= start){
//         cerr << RED << "atomic_formula_gap 3";
//         exit(1);
//     }
//     ++end;
//     return {start, end};
// }
string remove_iota(const s_pl& L, const string& user_def, ui& rank, const msppsspuiu_pf::iterator& iti,
    const string& u, const string& v, const ui& term_pos){// We have to convert Ψ(g(y1, y2, ... yn), z1, z2, ...zm)
// into ∃u (Φ(u, y1, y2, ... yn) ∧ ∀v (Φ(v, y1, y2, ... yn) ⇒ v=u) ∧ Ψ(u, z1, z2, ... zm))
// using ∃!x Φ(x, d0, d1, ... dn-1)

// From iti, we will get the iota function name(g) and index as well as formula defintion(∃!x Φ(x, d0, d1, ... dn-1))
    string iota_name = iti->first;
    string iota_user_def = iti->second.first.first;
    if(iti->second.second.first >= L->iota_arity.size()){
        cerr << RED << "remove_iota 1";
        exit(1);
    }
// From iota index, we will get iota function arity (n)(excluding the scoped variable)
    ui n = L->iota_arity[iti->second.second.first].first;
// Then we will tokenize user_def and find its (List)
    vs tokenization = raw_tokenize(user_def);
    vvsc_it List = iterator_list(L, tokenization);
// Then we will find the starting iterator(iota_pos) of the iota function g in the List
    cvvsc_itc_it iota_pos = find_iterator(List, iota_name, rank);
    if(rank){
        cerr << RED << "remove_iota 2";
        exit(1);
    }
// Then we will iterate backward from iota_pos in the List till we get the starting iterator(start2) of relation Ψ
// by checking with relation_map, relation_custom, = and ∈
    vvsc_itc_it temp2 = iota_pos;
    msuic_it itr;
    msppsspuiu_pfc_it its;
    while(temp2 != List.begin()){
        itr = L->relation_map.find(**temp2);
        its = L->relation_custom.find(**temp2);
        if(**temp2 == "=" || **temp2 == "∈" || itr != L->relation_map.end() || its != L->relation_custom.end())
            break;
        else --temp2;
    }
    if(**temp2 != "=" && **temp2 != "∈" && itr == L->relation_map.end() && its == L->relation_custom.end()){
        cerr << RED << "remove_iota 3";
        exit(1);
    }
    cvvsc_itc_it Ψ_pos = temp2;
// We will find arity of Ψ(m+1) by checking from relation_map and relation_custom
    ui m = 1;
    if(itr != L->relation_map.end()){
        ui Ψ_index = itr->second;
        if(Ψ_index >= L->r_arity.size()){
            cerr << RED << "remove_iota 4";
            exit(1);
        }
        if(!L->r_arity[Ψ_index].first){
            cerr << RED << "remove_iota 5";
            exit(1);
        }
        m = L->r_arity[Ψ_index].first - 1;
    }
    if(its != L->relation_custom.end()){
        ui Ψ_index = its->second.second.first;
        if(Ψ_index >= L->r_custom.size()){
            cerr << RED << "remove_iota 6";
            exit(1);
        }
        if(!L->r_custom[Ψ_index].first){
            cerr << RED << "remove_iota 7";
            exit(1);
        }
        m = L->r_custom[Ψ_index].first - 1;
    }
//// Now we will iterate forward from start2 in List till we get another relation(both type) or formula or connective
//// or = or ∈ to get the ending iterator(end2)
//// while(temp2 != List.end()){
////     itr = L->relation_map.find(**temp2);
////     its = L->relation_custom.find(**temp2);
////     if(**temp2 == "=" || **temp2 == "∈" || itr != L->relation_map.end() || its != L->relation_custom.end()
////     || **temp2 == "∧" || **temp2 == "∨" || **temp2 == "⇒" || **temp2 == "⇔" || **temp2 == "¬"
////     || **temp2 == "∀" || **temp2 == "∃" || **temp2 == "∃!") break;
////     else ++temp2;
//// }
//// cvcvs_itc_it end2 = temp2;

// Now we find the strings of all (operands) of g
    vs operands = find_operands(L, iota_pos, n, List.end(), tokenization.end());
    if(operands.size() != n){
        cerr << RED << "remove_iota 8";
        exit(1);
    }
// Now we find the starting iterator(start) and ending iterator(end) of the whole iota term
    auto temp1 = term_gap(L, iota_pos, n, List.end(), tokenization.end());
    cvsc_it& start = temp1.first;
    cvsc_it& end = temp1.second;
// Now we use formula_gap to get starting(start3) and ending(end3) tokenization iterators of the whole Ψ formula
    auto temp3 = term_gap(L, Ψ_pos, m+1, List.end(), tokenization.end());
    cvsc_it& start3 = temp3.first;
    cvsc_it& end3 = temp3.second;
// Now we find the strings of all (operands2) of Ψ and except the one at position (term_pos) because it is iota term
    vs operands2 = find_operands(L, Ψ_pos, m+1, List.end(), tokenization.end());
    if(operands2.size() != m+1){
        cerr << RED << "remove_iota 9";
        exit(1);
    }
    if(term_pos >= m+1){
        cerr << RED << "remove_iota 10";
        exit(1);
    }
    operands2.erase(operands2.begin() + term_pos);
// Then remove "∃!x " from iota formula definition and substitute x with u
    vs tokenization2 = raw_tokenize(iota_user_def);
    auto it1 = tokenization2.begin();
    while(it1 != tokenization2.end() && !find_arity(L, tokenization2.end(), it1).first) ++it1;
    if(it1 == tokenization2.end()){
        cerr << RED << "remove_iota 11";
        exit(1);
    }
    const string x = *it1;
    ++it1;
    while(it1 != tokenization2.end() && *it1 == " ") ++it1;
    string Φ_u;
    while(it1 != tokenization2.end()){
        Φ_u += *it1;
        ++it1;
    }
    tokenization2.clear();
    Φ_u = substitute_user(Φ_u, x, u);
// Then we replace d_i-1 with y_i(operands) for i=1 to n in iota formula definition to get Φ(u, y1, y2, ... yn)
    for(ui i=0; i<n; ++i) Φ_u = substitute_user(Φ_u, "d" + to_string(i), "(" + operands[i] + ")");
// Then create a copy of above formed definition and substitute u with v Φ(v, y1, y2, ... yn)
    string Φ_v = substitute_user(Φ_u, u, v);//CHECK FOR ERROR
// Then we get the string from start3 to end3 and substitute the portion of start to end with u to get Ψ(u, z1, z2, ... zm)
    string Ψ;
    if(start <= start3){
        cerr << RED << "remove_iota 12";
        exit(1);
    }
    for(auto it=start3; it!=start; ++it) Ψ += *it;
    Ψ += u;
    if(end3 <= end){
        cerr << RED << "remove_iota 13";
        exit(1);
    }
    for(auto it=end; it!=end3; ++it) Ψ += *it;
// Finally we join to form the whole string.
    return "∃" + u + " (" + Φ_u + " ∧ ∀" + v + " (" + Φ_v + " ⇒ " + v + "=" + u + ") ∧ " + Ψ + ")";
}
string remove_brackets(string input){
    vs tokenization = raw_tokenize(input);
    if(tokenization.size() < 2) return input;
    string answer;
    for(auto it=tokenization.begin(); it!=tokenization.end() - 2; ++it){
        if(*it == "("){
            auto it2 = it + 2;
            if(*it2 == ")"){
                ++it;
                answer += *it;
                ++it;
            }else answer += *it;
        }else answer += *it;
    }
    answer += *(tokenization.end() - 2);
    answer += *(tokenization.end() - 1);

    input = answer;
    answer.clear();
    tokenization = raw_tokenize(input);
    ui last, progress = 0;
    vui to_remove;
    for(ui i=0; i<tokenization.size(); ++i){
        if(tokenization[i] == "("){
            last = i;
            if(!i || tokenization[i-1] != "(") progress = 1;
            else progress = 2;
        }
        if(tokenization[i] == ")"){
            if(progress == 2) ++progress;
            else if(progress == 3){
                if(!i){
                    cerr << RED << "remove_bracets 1";
                    exit(1);
                }
                if(tokenization[i-1] == ")"){
                    to_remove.push_back(last);
                    to_remove.push_back(i);
                }
                progress = 0;
            }else progress = 0;
        }
    }
    if(to_remove.empty()) return input;
    input.clear();
    for(ui i=0; i<to_remove[0]; ++i) answer += tokenization[i];
    for(ui j=1; j<to_remove.size(); ++j) for(ui i=to_remove[j-1]+1; i<to_remove[j]; ++i) answer += tokenization[i];
    for(ui i=to_remove.back()+1; i<tokenization.size(); ++i) answer += tokenization[i];
    return answer;
}

void remove_polish_term_helper(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    // may contain brackets, function names and term names
    if(start >= size) return;
    while(curr < size){// recursion
        if(seq[curr].first == "("){
            ++curr;
            ui temp = curr;
            remove_polish_term_helper(L, seq, temp, size, curr);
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
        || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 1)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 1)){
            ++curr;
            if(curr == end){
                cerr << RED << "remove_polish_term_helper 1";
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
                cerr << RED << "remove_polish_term_helper 2";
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
        || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 2)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 2)){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish_term_helper 3";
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
void remove_polish_prop_helper(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    // may contain brackets and connectives
    if(start >= size) return;
    while(curr < size){// recursion
        if(seq[curr].first == "("){
            ++curr;
            ui temp = curr;
            remove_polish_prop_helper(L, seq, temp, size, curr);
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
                cerr << RED << "remove_polish_prop_helper 1";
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
                cerr << RED << "remove_polish_prop_helper 2";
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
                cerr << RED << "remove_polish_prop_helper 3";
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
void remove_polish_formula_helper(const s_pl& L, vpsb& seq, const ui& start, const ui& size, ui& curr){
    // may contain brackets, quantifiers, connectives, function names, term names, relation names and formula names
    if(start >= size) return;
    while(curr < size){// recursion
        if(seq[curr].first == "("){
            ++curr;
            ui temp = curr;
            remove_polish_formula_helper(L, seq, temp, size, curr);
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
                cerr << RED << "remove_polish_formula_helper 1";
                exit(1);
            }
            seq[curr].second = true;
            seq[curr + 1].second = true;
        }
        ++curr;
    }

    curr = start;
    while(curr < end){// unary functions
        auto itf = L->function_map.find(seq[curr].first);
        //* auto itr = L->relation_map.find(seq[curr].first);
        auto itg = L->function_custom.find(seq[curr].first);
        //* auto its = L->relation_custom.find(seq[curr].first);
        auto iti = L->iota_map.find(seq[curr].first);
        if((itf != L->function_map.end() && L->f_arity[itf->second].first == 1)
        //* || (itr != L->relation_map.end() && L->r_arity[itr->second].first == 1)
        || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 1)
        //* || (its != L->relation_custom.end() && L->r_custom[its->second.second.first].first == 1)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 1)){
        //* || seq[curr].first == "\u00AC"
            ++curr;
            if(curr == end){
                cerr << RED << "remove_polish_formula_helper 2";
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
                cerr << RED << "remove_polish_formula_helper 3";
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
        || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 2)
        || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 2)){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish_formula_helper 4";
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
    while(curr < end){// unary relations
        //* auto itf = L->function_map.find(seq[curr].first);
        auto itr = L->relation_map.find(seq[curr].first);
        //* auto itg = L->function_custom.find(seq[curr].first);
        auto its = L->relation_custom.find(seq[curr].first);
        //* auto iti = L->iota_map.find(seq[curr].first);
        if(//* (itf != L->function_map.end() && L->f_arity[itf->second].first == 1) ||
        (itr != L->relation_map.end() && L->r_arity[itr->second].first == 1)
        //* || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 1)
        || (its != L->relation_custom.end() && L->r_custom[its->second.second.first].first == 1)){
        //* || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 1)
        //* || seq[curr].first == "\u00AC"
            ++curr;
            if(curr == end){
                cerr << RED << "remove_polish_formula_helper 5";
                exit(1);
            }
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){// binary relations(separately treating = and ∈)
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            if(!count){
                cerr << RED << "remove_polish_formula_helper 6";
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
        || (its != L->relation_custom.end() && L->r_custom[its->second.second.first].first == 2)
        || seq[curr].first == "=" || seq[curr].first == "∈"){
            ui curr1 = curr - 1;
            if(curr >= end){
                cerr << RED << "remove_polish_formula_helper 7";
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
    while(curr < end){// ¬
        // auto itf = L->function_map.find(seq[curr].first);
        // auto itr = L->relation_map.find(seq[curr].first);
        // auto itg = L->function_custom.find(seq[curr].first);
        // auto its = L->relation_custom.find(seq[curr].first);
        // auto iti = L->iota_map.find(seq[curr].first);
        if(// (itf != L->function_map.end() && L->f_arity[itf->second].first == 1)
        // || (itr != L->relation_map.end() && L->r_arity[itr->second].first == 1)
        // || (itg != L->function_custom.end() && L->f_custom[itg->second.second.first].first == 1)
        // || (its != L->relation_custom.end() && L->r_custom[its->second.second.first].first == 1)
        // || (iti != L->iota_map.end() && L->iota_arity[iti->second.second.first].first == 1) ||
        seq[curr].first == "\u00AC"){
            ++curr;
            if(curr == end){
                cerr << RED << "remove_polish_formula_helper 8";
                exit(1);
            }
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){// binary connectives(∨, ∧, ⇒, ⇔)
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            if(!count){
                cerr << RED << "remove_polish_formula_helper 9";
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
                cerr << RED << "remove_polish_formula_helper 10";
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
void remove_polish_term(const s_pl& L, vs& seq){
    vpsb seq1;
    for(auto& str:seq) seq1.push_back({str, false});
    seq.clear();
    ui curr = 0;
    remove_polish_term_helper(L, seq1, 0, seq1.size(), curr);
    for(auto& Pair:seq1) seq.push_back(Pair.first);
}
void remove_polish_formula(const s_pl& L, vs& seq){
    vpsb seq1;
    for(auto& str:seq) seq1.push_back({str, false});
    seq.clear();
    ui curr = 0;
    remove_polish_formula_helper(L, seq1, 0, seq1.size(), curr);
    for(auto& Pair:seq1) seq.push_back(Pair.first);
}
void remove_polish_prop(const s_pl& L, vs& seq){
    vpsb seq1;
    for(auto& str:seq) seq1.push_back({str, false});
    seq.clear();
    ui curr = 0;
    remove_polish_prop_helper(L, seq1, 0, seq1.size(), curr);
    for(auto& Pair:seq1) seq.push_back(Pair.first);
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
    vs seq = tokenize(str);
    // for(auto& word:seq) cout << word << " ";
    remove_polish_term(L, seq);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word != "(" && word != ")" && word != ","){
        auto itf = L->function_map.find(word);
        auto itg = L->function_custom.find(word);
        auto iti = L->iota_map.find(word);
        if(itf != L->function_map.end()) seq1.push_back("f" + to_string(itf->second));
        else if(itg != L->function_custom.end()) seq1.push_back("g" + to_string(itg->second.second.first));
        else if(iti != L->iota_map.end()) seq1.push_back("i" + to_string(iti->second.second.first)); 
        else seq1.push_back(word);
    }
    seq.clear();
    ui curr = 0;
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
    vs seq = tokenize(str);
    remove_polish_prop(L, seq);
    cout << YELLOW << "rectified string: ";
    for(auto& word:seq) cout << word << " ";
    cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word != "(" && word != ")" && word != ",") seq1.push_back(word);
    seq.clear();
    ui curr = 0;// seq1 may contain connectives and prop names
    prop* answer = parse_p(L, seq1, curr, seq1.size());
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    return {seq1, answer};
}
formula* parse_f(const s_pl& L, const vs& seq, ui& curr, const ui& size){// may contain quantifier, connectives, formula and term names
    if(curr >= size){
        cerr << RED << "parse_f 1";
        exit(1);
    }
    // cerr << YELLOW << "check 1" << seq[curr] << endl << RESET;
    // useless = getchar();
    if(seq[curr] == "\u00AC"){// NOT
        ++curr;
        formula* left = parse_f(L, seq, curr, size);
        return new formula(L, nullptr, 0, u_pf(left));
    }
    if(seq[curr] == "\u2200" || seq[curr] == "\u2203"
    || seq[curr] == "\u2203!"){// FOR ALL, THERE EXIST, UNIQUELY EXISTS
        bool quantifier = (seq[curr] != "\u2200");
        auto curr1 = curr;
        ++curr;
        ui index;
        if(curr >= seq.size()){
            cerr << RED << "parse_f 2";
            exit(1);
        }
        auto it = L->term_map.find(seq[curr]);
        if(it != L->term_map.end()){
            if(!it->second.second){
                cerr << RED << "parse_f 3";
                exit(1);
            }
            if(it->second.second->type != v){
                cerr << RED << "parse_f 4";
                exit(1);
            }
            index = it->second.second->index;
        }else{
            if(seq[curr][0] != 'v'){
                cerr << RED << "parse_f 5";
                exit(1);
            }
            index = to_num(seq[curr].substr(1));
        }
        ++curr;
        formula* next = parse_f(L, seq, curr, size);
        if(seq[curr1] != "\u2203!") return new formula(L, u_pf(next), index, nullptr, quantifier);
        // cout << YELLOW << "reached correctly" << endl << RESET;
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
        // cerr << YELLOW << "check abandoned region" << endl << RESET;
        // useless = getchar();
        ++curr;
        return new formula(*L->formula_map.at(seq[curr - 1]).second);
    }
    if(seq[curr][0] != 'R' && seq[curr][0] != 'S'){
        cerr << RED << "parse_f 6";
        exit(1);
    }
    // cerr << YELLOW << "check 2" << endl << RESET;
    // useless = getchar();
    bool quantifier = (seq[curr][0] == 'S');
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(!quantifier && index >= L->r_arity.size()){// R(pre-defined relation)
        cerr << RED << "parse_f 7";
        exit(1);
    }
    // cerr << YELLOW << "check 3" << endl << RESET;
    // useless = getchar();
    if(quantifier && index >= L->r_custom.size()){// S(user-defined relation)
        cerr << RED << "parse_f 8";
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
    // cerr << YELLOW << "check 4" << endl << RESET;
    // useless = getchar();
    for(ui i=0; i<L->r_custom[index].first; ++i){
        term* T = parse_t(L, seq, curr, size);
        op.push_back(u_pt(T));
    }
    formula* result = new formula(L, std::move(op), index, true);// S(user-defined relation)
    // cout << YELLOW << *result << endl << RESET;
    // useless = getchar();
    assert(result != nullptr);
    return result;
}
pvsf_ parse_f2(const s_pl& L, const string& str){// may contain brackets, quantifiers, 
    // connectives, function names, term names, relation names, formula names
    vs seq = tokenize(str);
    remove_polish_formula(L, seq);
    // cout << YELLOW << "rectified string: ";
    // for(auto& word:seq) cout << word << " ";
    // cout << endl << RESET;
    vs seq1;
    for(auto& word:seq) if(word != "(" && word != ")" && word != ","){
        auto itf = L->function_map.find(word);
        auto itg = L->function_custom.find(word);
        auto itr = L->relation_map.find(word);
        auto its = L->relation_custom.find(word);
        auto iti = L->iota_map.find(word);
        if(itf == L->function_map.end()){
            if(itr == L->relation_map.end()){
                if(itg == L->function_custom.end()){
                    if(its == L->relation_custom.end()){
                        if(iti == L->iota_map.end()){
                            if(word != "="){
                                if(word != "∈") seq1.push_back(word);
                                else seq1.push_back("R1");
                            }else seq1.push_back("R0");
                        }else seq1.push_back("i" + to_string(iti->second.second.first));
                    }else seq1.push_back("S" + to_string(its->second.second.first));
                }else seq1.push_back("g" + to_string(itg->second.second.first));
            }else seq1.push_back("R" + to_string(itr->second));
        }else seq1.push_back("f" + to_string(itf->second));
    }// seq1 may contain quantifiers, connectives, term names and formula names
    seq.clear();
    ui curr = 0;
    // cout << YELLOW << "Sending to parse_f:";
    // for(auto& str:seq1) cout << " " << str;
    // cout << RESET << endl;
    formula* answer = parse_f(L, seq1, curr, seq1.size());
    if(!answer){
        cerr << RED << "parse_f2 1";
        exit(1);
    }
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl;
    // cerr << YELLOW << "check parse_f2 1" << *answer << RESET << endl;
    // useless = getchar(); 
    return {seq1, answer};
}
void expand_prop_def(const s_pl& L, const vs& seq, vs& answer){// may contain brackets, connectives and prop names
    for(auto& word:seq){
        auto it = L->prop_map.find(word);
        if(it == L->prop_map.end()){
            answer.emplace_back(it->second.first.second);
            continue;
        }
        expand_prop_def(L, tokenize(it->second.first.second), answer);
    }
}// return type may contain brackets and connectives

void show_term(s_pl L, ofstream* coutt, ofstream* coutH){// show_t
    if(coutH) *coutH << "show_t" << endl;
    if(coutt){
        for(auto& [str, p]:L->term_map) *coutt << str << ": " << p.first.first << ": " << *p.second << endl;
        coutt->close();
        coutt->open("terms.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->term_map) cout << str << ": " << colour_print(p.first.first) << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_prop(s_pl L, ofstream* coutp, ofstream* coutH){
    if(coutH) *coutH << "show_p" << endl;
    if(coutp){
        for(auto& [str, p]:L->prop_map) *coutp << str << ": " << p.first.first << ": " << *p.second << endl;
        coutp->close();
        coutp->open("props.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->prop_map) cout << str << ": " << colour_print(p.first.first) << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_formula(s_pl L, ofstream* coutf, ofstream* coutH){
    if(coutH) *coutH << "show_f" << endl;
    if(coutf){
        for(auto& [str, p]:L->formula_map) *coutf << str << ": " << p.first.first << ": " << *p.second << endl;
        coutf->close();
        coutf->open("formulae.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->formula_map) cout << str << ": " << colour_print(p.first.first) << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_proven(s_pl L, ofstream* coutP, ofstream* coutH){
    if(coutH) *coutH << "show_P" << endl;
    if(coutP){
        for(auto& [str, p]:L->proven_map) *coutP << str << ": " << p.first.first << ": " << *p.second << endl;
        coutP->close();
        coutP->open("proven.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->proven_map) cout << str << ": " << colour_print(p.first.first) << ": " << *p.second << endl;
        cout << endl << RESET;
    }
}
void show_function(s_pl L, ofstream* coutF, ofstream* coutH){
    if(coutH) *coutH << "show_F" << endl;
    if(coutF){
        for(auto& [str, p]:L->function_custom) *coutF << str << ": " << p.first.first << ": " << *p.second.second << endl;
        coutF->close();
        coutF->open("functions.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->function_custom) cout << str << ": " << colour_print(p.first.first) << ": " << *p.second.second << endl;
        cout << endl << RESET;
    }
}
void show_relation(s_pl L, ofstream* coutR, ofstream* coutH){
    if(coutH) *coutH << "show_R" << endl;
    if(coutR){
        for(auto& [str, p]:L->relation_custom) *coutR << str << ": " << p.first.first << ": " << *p.second.second << endl;
        coutR->close();
        coutR->open("relations.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->relation_custom) cout << str << ": " << colour_print(p.first.first) << ": " << *p.second.second << endl;
        cout << endl << RESET;
    }
}
void show_iota(s_pl L, ofstream* coutI, ofstream* coutH){
    if(coutH) *coutH << "show_I" << endl;
    if(coutI){
        for(auto& [str, p]:L->iota_map) *coutI << str << ": " << p.first.first << ": " << *p.second.second << endl;
        coutI->close();
        coutI->open("iota.txt", ios::app);
    }else{
        cout << MAGENTA;
        for(auto& [str, p]:L->iota_map) cout << str << ": " << colour_print(p.first.first) << ": " << *p.second.second << endl;
        cout << endl << RESET;
    }
}
void delete_term(s_pl L, ofstream& coutt, ofstream& coutH){// dt
    string name;
    if(guide) cout << "Enter term name to be deleted ";
    cin >> name;
    if(L->term_map.find(name) == L->term_map.end()){
        cerr << RED << "delete_term 1";
        exit(1);
    }
    L->term_map.erase(name);
    coutt.close();
    coutt.open("terms.txt");
    show_term(L, &coutt, nullptr);
    coutH << "dt " << name << endl;
}
void delete_prop(s_pl L, ofstream& coutp, ofstream& coutH){
    string name;
    if(guide) cout << "Enter prop name to be deleted ";
    cin >> name;
    if(L->prop_map.find(name) == L->prop_map.end()){
        cerr << RED << "delete_prop 1";
        exit(1);
    }
    L->prop_map.erase(name);
    coutp.close();
    coutp.open("props.txt");
    show_prop(L, &coutp, nullptr);
    coutH << "dp " << name << endl;
}
void delete_formula(s_pl L, ofstream& coutf, ofstream& coutH){
    string name;
    if(guide) cout << "Enter formula name to be deleted ";
    cin >> name;
    if(L->formula_map.find(name) == L->formula_map.end()){
        cerr << RED << "delete_formula 1";
        exit(1);
    }
    L->formula_map.erase(name);
    coutf.close();
    coutf.open("formulae.txt");
    show_formula(L, &coutf, nullptr);
    coutH << "df " << name << endl;
}
void delete_proven(s_pl L, ofstream& coutP, ofstream& coutH){
    string name;
    if(guide) cout << "Enter proven statement's name to be deleted ";
    cin >> name;
    if(L->proven_map.find(name) == L->proven_map.end()){
        cerr << RED << "delete_proven 1";
        exit(1);
    }
    L->proven_map.erase(name);
    coutP.close();
    coutP.open("proven.txt");
    show_proven(L, &coutP, nullptr);
    coutH << "dP " << name << endl;
}
void rename_term(s_pl L, ofstream& coutt, ofstream& coutH){// rt
    string old, New;
    if(guide) cout << "Enter term's old name ";
    cin >> old;
    if(guide) cout << "Enter term's new name ";
    cin >> New;
    if(New.empty()){
        cerr << RED << "rename_term 1";
        exit(1);
    }
    if(New[0] == ' '){
        cerr << RED << "rename_term 2";
        exit(1);
    }
    if(!L->valid_name(New)){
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
    show_term(L, &coutt, nullptr);
    coutH << "rt " << old << " " << New << endl;
}
void rename_prop(s_pl L, ofstream& coutp, ofstream& coutH){
    string old, New;
    if(guide) cout << "Enter prop's old name ";
    cin >> old;
    if(guide) cout << "Enter prop's new name ";
    cin >> New;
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
    show_prop(L, &coutp, nullptr);
    coutH << "rp " << old << " " << New << endl;
}
void rename_formula(s_pl L, ofstream& coutf, ofstream& coutH){
    string old, New;
    if(guide) cout << "Enter formula's old name ";
    cin >> old;
    if(guide) cout << "Enter formula's new name ";
    cin >> New;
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
    if(!L->valid_name(New)){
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
    show_formula(L, &coutf, nullptr);
    coutH << "rf " << old << " " << New << endl;
}
void new_var(s_pl L, ofstream& coutt, ofstream& coutH){// new
    string new_name;
    if(guide) cout << "Enter the new variable's name ";
    cin >> new_name;
    if(new_name.empty()){
        cerr << RED << "new_var 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "new_var 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "new_var 3";
        exit(1);
    }
    if(guide) cout << "assigned index: " << L->var_count << endl;
    term* T = new term(L, v, L->var_count);
    L->term_map.emplace(new_name, std::move(make_pair(make_pair(new_name, "v" + to_string(L->var_count)), u_pt(T))));
    coutH << "new " << new_name << endl;
    coutt << new_name << ": " << new_name << " : " << *T << endl;
    coutt.close();
    coutt.open("terms.txt", ios::app);
    ++L->var_count;
}
void create_term(s_pl L, ofstream& coutt, ofstream& coutH){// ct
    string new_name, user_def;
    if(guide) cout << "Enter new term's name ";
    cin >> new_name;
    if(new_name.empty()){
        cerr << RED << "create_term 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "create_term 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "create_term 3";
        exit(1);
    }
    if(guide) cout << "Enter new term's definition ";
    getline(cin, user_def);// useless
    getline(cin, user_def);
    coutH << "ct " << new_name << " " << user_def << endl;
    auto Pair = parse_t2(L, user_def);
    term* T = Pair.second;
    L->var_count = max(L->var_count, T->unused1());
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    coutt << new_name << ": " << user_def << " : " << *T << endl;
    L->term_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pt(T))));
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void create_prop(s_pl L, ofstream& coutp, ofstream& coutH){
    string new_name, user_def;
    if(guide) cout << "Enter new prop's name ";
    cin >> new_name;
    if(new_name.empty()){
        cerr << RED << "create_prop 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "create_prop 2";
        exit(1);
    }
    if(L->prop_map.count(new_name)){
        cerr << RED << "create_prop 3";
        exit(1);
    }
    // if(L->formula_map.count(new_name)){
    //     cerr << RED << "create_prop 4";
    //     exit(1);
    // }
    // if(L->relation_map.count(new_name)){
    //     cerr << RED << "create_prop 5";
    //     exit(1);
    // }
    // if(L->relation_custom.count(new_name)){
    //     cerr << RED << "create_prop 6";
    //     exit(1);
    // }
    // if(L->formula_map.count(new_name)){
    //     cerr << RED << "create_prop 7";
    //     exit(1);
    // }
    if(guide) cout << "Enter new prop's definition ";
    getline(cin, user_def);// useless
    getline(cin, user_def);
    coutH << "cp " << new_name << " " << user_def << endl;
    auto Pair = parse_p2(L, user_def);
    prop* P = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->prop_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pp(P))));
    coutp << new_name << ": " << user_def << " : " << *P << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void create_formula(s_pl L, ofstream& coutf, ofstream& coutH){
    string new_name, user_def;
    if(guide) cout << "Enter new formula's name ";
    cin >> new_name;
    if(new_name.empty()){
        cerr << RED << "create_formula 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "create_formula 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "create_formula 3";
        exit(1);
    }
    if(guide) cout << "Enter new formula's definition ";
    getline(cin, user_def);// useless
    getline(cin, user_def);
    coutH << "cf " << new_name << " " << user_def << endl;
    auto Pair = parse_f2(L, user_def);
    formula* F = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->formula_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pf(F))));
    coutf << new_name << ": " << user_def << " : " << *F << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void create_term_full(s_pl L, ofstream& coutt, ofstream& coutH){// ctf
    string new_name, user_def_old, user_def_new;
    if(guide) cout << "Enter new term's name ";
    cin >> new_name;
    if(new_name.empty()){
        cerr << RED << "create_term_full 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "create_term_full 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "create_term_full 3";
        exit(1);
    }
    if(guide) cout << "Enter new term's defintion ";
    getline(cin, user_def_old);// useless
    getline(cin, user_def_old);
    coutH << "ct " << new_name << " " << user_def_old << endl;
    for(auto& str:raw_tokenize(user_def_old)){
        auto it = L->term_map.find(str);
        if(it == L->term_map.end()) user_def_new += str;
        else user_def_new += it->second.first.first;
    }

    auto Pair = parse_t2(L, user_def_new);
    term* T = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    coutt << new_name << ": " << user_def_new << " : " << *T << endl;
    L->term_map.emplace(new_name, std::move(make_pair(make_pair(user_def_new, save_def), u_pt(T))));
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void create_prop_full(s_pl L, ofstream& coutp, ofstream& coutH){
    string new_name, user_def_old, user_def_new;
    if(guide) cout << "Enter new prop's name ";
    cin >> new_name;
    if(new_name.empty()){
        cerr << RED << "create_prop_full 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "create_prop_full 2";
        exit(1);
    }
    if(L->prop_map.count(new_name)){
        cerr << RED << "create_prop_full 3";
        exit(1);
    }
    // if(L->formula_map.count(new_name)){
    //     cerr << RED << "create_prop_full 4";
    //     exit(1);
    // }
    // if(L->relation_map.count(new_name)){
    //     cerr << RED << "create_prop_full 5";
    //     exit(1);
    // }
    // if(L->relation_custom.count(new_name)){
    //     cerr << RED << "create_prop_full 6";
    //     exit(1);
    // }
    // if(L->formula_map.count(new_name)){
    //     cerr << RED << "create_prop_full 7";
    //     exit(1);
    // }
    if(guide) cout << "Enter new prop's definition ";
    getline(cin, user_def_old);// useless
    getline(cin, user_def_old);
    coutH << "cp " << new_name << " " << user_def_old << endl;
    for(auto& str:raw_tokenize(user_def_old)){
        auto it = L->prop_map.find(str);
        if(it == L->prop_map.end()) user_def_new += str;
        else user_def_new += it->second.first.first;
    }

    auto Pair = parse_p2(L, user_def_new);
    prop* P = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->prop_map.emplace(new_name, std::move(make_pair(make_pair(user_def_new, save_def), u_pp(P))));
    coutp << new_name << ": " << user_def_new << " : " << *P << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void create_formula_full(s_pl L, ofstream& coutf, ofstream& coutH){
    string new_name, user_def_old, user_def_new;
    if(guide) cout << "Enter new formula's name ";
    cin >> new_name;
    if(new_name.empty()){
        cerr << RED << "create_formula_full 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "create_formula_full 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "create_formula_full 1";
        exit(1);
    }
    if(guide) cout << "Enter new formula's definition ";
    getline(cin, user_def_old);// useless
    getline(cin, user_def_old);
    coutH << "cf " << new_name << " " << user_def_old << endl;

    for(auto& str:raw_tokenize(user_def_old)){
        auto itt = L->term_map.find(str);
        auto itf = L->formula_map.find(str);
        if(itt == L->term_map.end()){
            if(itf == L->formula_map.end()) user_def_new += str;
            else user_def_new += itf->second.first.first;
        }
        else user_def_new += itt->second.first.first;
    }

    auto Pair = parse_f2(L, user_def_new);
    formula* F = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->formula_map.emplace(new_name, std::move(make_pair(make_pair(user_def_new, save_def), u_pf(F))));
    // cout << YELLOW << "check 1 " << new_name << " " << user_def_new << " " << save_def << endl << *F << endl;
    coutf << new_name << ": " << user_def_new << " : " << *F << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void substitute_term(s_pl L, ofstream& coutt, ofstream& coutH){// st
    string new_name, original_term, var, new_term, user_def;
    if(guide) cout << "Enter newly formed term's name ";
    cin >> new_name;
    if(guide) cout << "Enter variable's name to be substituted ";
    cin >> var;
    if(guide) cout << "Enter the original term's name in which substituted will be done ";
    cin >> original_term;
    if(guide) cout << "Enter the term's name which is to be substituted in original term ";
    cin >> new_term;
    coutH << "st " << new_name << " " << var << " " << original_term << " " << new_term << endl;
    if(new_name.empty()){
        cerr << RED << "substitute_term 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "substitute_term 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "substitute_term 3";
        exit(1);
    }
    auto it1 = L->term_map.find(var);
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
    it1 = L->term_map.find(original_term);
    if(it1 == L->term_map.end()){
        cerr << RED << "substitute_term 7";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_term 8";
        exit(1);
    }
    auto it2 = L->term_map.find(new_term);
    if(it2 == L->term_map.end()){
        cerr << RED << "substitute_term 9";
        exit(1);
    }
    if(!it2->second.second){
        cerr << RED << "substitute_term 10";
        exit(1);
    }

    for(auto& str:raw_tokenize(it1->second.first.first)){
        if(str == var) user_def += new_term;
        else user_def += str;
    }
    term* answer = it1->second.second->substitute(index, *it2->second.second);
    // string user_def = "substitute v" + sub(index) + " in " + original_term + " by " + new_term;
    string save_def = substitute_save(it1->second.first.second, var, new_term);
    L->term_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pt(answer))));
    coutt << new_name << ":" << user_def << " : " << *answer << endl;
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void substitute_prop(s_pl L, ofstream& coutp, ofstream& coutH){
    string new_name, original_prop, var, new_prop, user_def;
    if(guide) cout << "Enter newly formed prop's name ";
    cin >> new_name;
    if(guide) cout << "Enter propositional variable's name to be substituted ";
    cin >> var;
    if(guide) cout << "Enter the original prop's name in which substituted will be done ";
    cin >> original_prop;
    if(guide) cout << "Enter the prop's name which is to be substituted in original prop ";
    cin >> new_prop;
    coutH << "sp " << new_name << " " << var << " " << original_prop << " " << new_prop << endl;
    if(new_name.empty()){
        cerr << RED << "substitute_prop 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "substitute_prop 2";
        exit(1);
    }
    if(L->prop_map.count(new_name)){
        cerr << RED << "substitute_prop 3";
        exit(1);
    }
    // if(L->formula_map.count(new_name)){
    //     cerr << RED << "substitute_prop 4";
    //     exit(1);
    // }
    // if(L->relation_map.count(new_name)){
    //     cerr << RED << "substitute_prop 5";
    //     exit(1);
    // }
    // if(L->relation_custom.count(new_name)){
    //     cerr << RED << "substitute_prop 6";
    //     exit(1);
    // }
    auto it1 = L->prop_map.find(var);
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
    it1 = L->prop_map.find(original_prop);
    if(it1 == L->prop_map.end()){
        cerr << RED << "substitute_prop 7";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_prop 8";
        exit(1);
    }
    auto it2 = L->prop_map.find(new_prop);
    if(it2 == L->prop_map.end()){
        cerr << RED << "substitute_prop 9";
        exit(1);
    }
    if(!it2->second.second){
        cerr << RED << "substitute_prop 10";
        exit(1);
    }

    for(auto& str:raw_tokenize(it1->second.first.first)){
        if(str == var) user_def += new_prop;
        else user_def += str;
    }
    prop* answer = it1->second.second->substitute(index, *it2->second.second);
    // user_def = "substitute p" + sub(index) + " in " + original_prop + " by " + new_prop;
    string save_def = substitute_save(it1->second.first.second, var, new_prop);
    L->prop_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pp(answer))));
    coutp << new_name << ":" << user_def << " : " << *answer << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void substitute_formula(s_pl L, ofstream& coutf, ofstream& coutH){
    string new_name, original_formula, var, new_term, user_def;
    if(guide) cout << "Enter newly formed term's name ";
    cin >> new_name;
    if(guide) cout << "Enter variable's name to be substituted ";
    cin >> var;
    if(guide) cout << "Enter the original formula's name in which substituted will be done ";
    cin >> original_formula;
    if(guide) cout << "Enter the term's name which is to be substituted in original formula ";
    cin >> new_term;
    coutH << "sf " << new_name << " " << var << " " << original_formula << " " << new_term << endl;
    if(new_name.empty()){
        cerr << RED << "substitute_formula 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "substitute_formula 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "substitute_formula 3";
        exit(1);
    }
    auto it0 = L->term_map.find(var);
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
    auto it1 = L->formula_map.find(original_formula);
    if(it1 == L->formula_map.end()){
        cerr << RED << "substitute_formula 7";
        exit(1);
    }
    if(!it1->second.second){
        cerr << RED << "substitute_formula 8";
        exit(1);
    }
    auto it2 = L->term_map.find(new_term);
    if(it2 == L->term_map.end()){
        cerr << RED << "substitute_formula 9";
        exit(1);
    }
    if(!it2->second.second){
        cerr << RED << "substitute_formula 10";
        exit(1);
    }
    
    for(auto& str:raw_tokenize(it1->second.first.first)){
        if(str == var) user_def += new_term;
        else user_def += str;
    }
    if(belongs_to(index, it1->second.second->free()))
        cerr << RED << "Warning: v" << sub(index) << " is a free variable in " << it1->second.first.first << RESET << endl;
    if(!it1->second.second->substitutable(index, *it2->second.second))
        cerr << RED << "Warning: v" << sub(index) << " is not substitutable" << RESET << endl;
    formula* answer = it1->second.second->substitute(index, *it2->second.second);
    // string user_def = "substitute v" + sub(index) + " in " + original_formula + " by " + new_term;
    string save_def = substitute_save(it1->second.first.second, var, new_term);
    L->formula_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pf(answer))));
    coutf << new_name << ":" << user_def << " : " << *answer << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void substitute_prop_formula(s_pl L, ofstream& coutf, ofstream& coutH){
    string new_name, prop_name, formula_name, user_def;
    if(guide) cout << "Enter the name of the newly formed term ";
    cin >> new_name;
    if(guide) cout << "Enter the original prop's name in which substitution will be done ";
    cin >> prop_name;
    coutH << "spf " << new_name << " " << prop_name;
    if(new_name.empty()){
        cerr << RED << "substitute_prop_formula 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "substitute_prop_formula 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "substitute_prop_formula 3";
        exit(1);
    }
    auto it = L->prop_map.find(prop_name);
    if(it == L->prop_map.end()){
        cerr << RED << "substitute_prop_formula 4";
        exit(1);
    }
    vs prop_save, save_def_join;
    expand_prop_def(L, tokenize(it->second.first.second), prop_save);
    sui indices = it->second.second->free();
    cout << YELLOW;
    for(auto& word:prop_save) cout << word << " ";
    cout << endl << RESET;
    muis p_to_f_save;
    muis p_to_f_user;
    for(auto& i:indices){
        cout << "P" << sub(i) << ": ";
        if(guide) cout << "Enter the formula's name which is to be substituted for propositional  variable " << i << " ";
        cin >> formula_name;
        coutH << formula_name << " ";
        auto itf = L->formula_map.find(formula_name);
        if(itf == L->formula_map.end()){
            cerr << RED << "substitute_prop_formula 5";
            exit(1);
        }
        p_to_f_save[i] = itf->second.first.second;
        p_to_f_user[i] = itf->second.first.first;
    }
    
    // prop_save.clear();
    // function_name = "";
    for(auto& word:prop_save){
        if(word[0] == 'p'){
            ui index = to_num(word.substr(1));
            if(!belongs_to(index, indices)){
                cerr << RED << "substitute_prop_formula 6";
                exit(1);
            }
            // function_name += p_to_f_save[index];
            save_def_join.push_back(p_to_f_save[index]);
        }else save_def_join.push_back(word); //function_name += word;
        // function_name += " ";
    }

    for(auto& str:raw_tokenize(it->second.first.first)){
        if(str[0] == 'p'){
            ui index = to_num(str.substr(1));
            if(!belongs_to(index, indices)){
                cerr << RED << "substitute_prop_formula 7";
                exit(1);
            }
            user_def += "(" + p_to_f_user[index] + ")";
        }else user_def += str;
    }
    
    coutH << endl;
    ui curr = 0;
    formula* F = parse_f(L, save_def_join, curr, save_def_join.size());
    // string user_def = "created from " + prop_name;
    L->formula_map.emplace(new_name, std::move(make_pair(make_pair(user_def, join(save_def_join)), u_pf(F))));
    coutf << new_name << ":" << user_def << " : " << *F << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void use_axiom(s_pl L, ofstream& coutP, ofstream& coutH){// ua
    string formula_name, axiom_name;
    if(guide) cout << "Enter the axiom name ";
    cin >> axiom_name;
    if(guide) cout << "Enter the formula's name which you want to prove";
    cin >> formula_name;
    coutH << "ua " << axiom_name << " " << formula_name << endl;
    auto itf = L->formula_map.find(formula_name);
    if(itf == L->formula_map.end()){
        cerr << RED << "use_axiom 1";
        exit(1);
    }
    auto ita = L->axioms.find(axiom_name);
    if(ita == L->axioms.end()){
        cerr << RED << "use_axioms 2";
        exit(1);
    }
    
    auto temp = new formula(*itf->second.second);
    pbui answer = ita->second(*temp);
    if(!answer.first){
        cerr << RED << "use_axiom error_at " << answer.second;
        exit(1);
    }
    L->proven_map.emplace(formula_name, std::move(make_pair(itf->second.first, u_pf(temp))));
    coutP << formula_name << ":" << itf->second.first.first << " : " << *temp << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void inference_rule(s_pl L, ofstream& coutP, ofstream& coutH){// ir
    string rule_name, str, conc;
    if(guide) cout << "Enter the name of inference rule ";
    cin >> rule_name;
    auto itf = L->inference_rules.find(rule_name);
    if(itf == L->inference_rules.end()){
        cerr << RED << "inference_rule 1";
        exit(1);
    }
    if(guide) cout << "Enter the name of all the premises separated by space; and then the formula's name to be proven ";
    getline(cin, str);// name of all premises, name of conclusion
    coutH << "ir " << rule_name << " " << str << endl;
    vs seq = split_string_by_space(str);
    if(seq.empty()){
        cerr << RED << "inference_rule 2";
        exit(1);
    }
    conc = seq.back();
    seq.pop_back();
    auto itc = L->formula_map.find(conc);
    for(auto& word:seq) if(!L->proven_map.count(word)){
        cerr << RED << "inference_rule 3";
        exit(1);
    }
    if(L->proven_map.count(conc)){
        cerr << RED << "inference_rule 4";
        exit(1);
    }
    if(itc == L->formula_map.end()){
        cerr << RED << "inference_rule 5";
        exit(1);
    }
    u_sf_ prem;
    for(auto& word:seq) prem.insert(L->proven_map.at(word).second.get());
    pbui answer = itf->second(prem, *itc->second.second);
    if(!answer.first){
        cerr << RED << "inference_rule error_at " << answer.second;
        exit(1);
    }
    u_pf temp = m_uf(*itc->second.second);
    L->proven_map.emplace(conc, std::move(make_pair(itc->second.first, std::move(temp))));
    coutP << conc << ":" << itc->second.first.first << " : " << *itc->second.second << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void define_function(s_pl L, ofstream& coutF, ofstream& coutH){// def_f
    string new_name, function_def, dummy_term_name, user_def;
    if(guide) cout << "Enter the way in which you will use the new function ";
    getline(cin, function_def);// useless
    getline(cin, function_def);
    cout << "Enter the dummy term's name which defines the new function ";
    cin >> dummy_term_name;
    coutH << "def_f" << endl << function_def << endl << dummy_term_name << endl;
    vs temp = tokenize(function_def);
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
    
    auto itt = L->term_map.find(dummy_term_name);
    if(itt == L->term_map.end()){
        cerr << RED << "define_function 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "define_function 3";
        exit(1);
    }
    for(auto itm=mappings.begin(); itm!=mappings.end(); ++itm){
        auto it1 = L->term_map.find(itm->first);
        if(it1 == L->term_map.end()){
            cerr << RED << "define_function 4";
            exit(1);
        }
        if(!it1->second.second){
            cerr << RED << "define_function 5";
            exit(1);
        }
        if(it1->second.second->type != v){
            cerr << RED << "define_function 6";
            exit(1);
        }
    }
    if(!itt->second.second){
        cerr << RED << "define_function 7";
        exit(1);
    }
    for(auto& i:itt->second.second->free()){
        if(!mappings.count(to_string(i))){
            cerr << RED << "define_function 8";
            exit(1);
        }
    }
    for(auto& str:raw_tokenize(itt->second.first.first)){
        auto itm = mappings.find(str);
        if(itm != mappings.end()) user_def += itm->second;
        else user_def += str;
    }
    vs save_def_join = split_string_by_space(itt->second.first.second);
    for(auto& str:save_def_join){
        auto itm = mappings.find(str);
        if(itm != mappings.end()) str = itm->second;
    }
    ui curr = 0;
    term* T = parse_t(L, save_def_join, curr, save_def_join.size());
    L->function_custom.emplace(new_name, std::move(make_pair(make_pair(
        user_def, join(save_def_join)), make_pair(L->f_custom.size(), u_pt(T)))));
    L->f_custom.push_back({mappings.size(), new_name});
    coutF << new_name << ":" << user_def << " : " << *T << endl;
    coutF.close();
    coutF.open("functions.txt", ios::app);
}
void define_relation(s_pl L, ofstream& coutR, ofstream& coutH){
    string new_name, relation_def, dummy_formula_name, user_def;
    if(guide) cout << "Enter the way in which you want to use the new relation ";
    getline(cin, relation_def);// useless
    getline(cin, relation_def);
    if(guide) cout << "Enter the dummy formula's name which contains the definition of the new relation ";
    cin >> dummy_formula_name;
    coutH << "def_r" << endl << relation_def << endl << dummy_formula_name << endl;
    vs temp = tokenize(relation_def);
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

    auto itf = L->formula_map.find(dummy_formula_name);
    if(itf == L->formula_map.end()){
        cerr << RED << "define_relation 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "define_relation 3";
        exit(1);
    }
    sui free_indices, bounded_indices = itf->second.second->bounded();
    for(auto itm=mappings.begin(); itm!=mappings.end(); ++itm){
        auto itt = L->term_map.find(itm->first);
        if(itt == L->term_map.end()){
            cerr << RED << "define_relation 4";
            exit(1);
        }
        if(!itt->second.second){
            cerr << RED << "define_relation 5";
            exit(1);
        }
        if(itt->second.second->type != v){
            cerr << RED << "define_relation 6";
            exit(1);
        }
        if(belongs_to(itt->second.second->index, bounded_indices)){
            cerr << RED << "define_relation 7";
            exit(1);
        }
        free_indices.insert(itt->second.second->index);
    }

    for(auto& i:itf->second.second->free()){
        // cout << i << endl;
        if(!belongs_to(i, free_indices)){
            cerr << RED << "define_relation 8";
            exit(1);
        }
    }
    for(auto& str:raw_tokenize(itf->second.first.first)){
        auto itm = mappings.find(str);
        if(itm != mappings.end()) user_def += itm->second;
        else user_def += str;
    }
    vs save_def_join = split_string_by_space(itf->second.first.second);
    for(auto& str:save_def_join){
        auto itm = mappings.find(str);
        if(itm != mappings.end()) str = itm->second;
    }
    ui curr = 0;
    formula* F = parse_f(L, save_def_join, curr, save_def_join.size());
    L->relation_custom.emplace(new_name, std::move(make_pair(make_pair(
        user_def, join(save_def_join)), make_pair(L->r_custom.size(), u_pf(F)))));
    L->r_custom.push_back({mappings.size(), new_name});
    coutR << new_name << ":" << user_def << " : " << *F << endl;
    coutR.close();
    coutR.open("relations.txt", ios::app);
}
void define_iota(s_pl L, ofstream& coutI, ofstream& coutH){
    string new_name, function_def, dummy_formula_name, user_def;
    if(guide) cout << "Enter the way in which you want to use the iota function ";
    getline(cin, function_def);// useless
    getline(cin, function_def);
    if(guide) cout << "Enter the uniquely existing formula's name ";
    cin >> dummy_formula_name;
    coutH << "iota" << endl << function_def << endl << dummy_formula_name << endl;
    vs temp = tokenize(function_def);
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
    auto itf = L->formula_map.find(dummy_formula_name);
    if(itf == L->formula_map.end()){
        cerr << RED << "define_iota 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "define_iota 3";
        exit(1);
    }
    
    sui bounded_indices = itf->second.second->bounded();
    for(auto itm=mappings.begin(); itm!=mappings.end(); ++itm){
        auto itt = L->term_map.find(itm->first);
        if(itt == L->term_map.end()){
            cerr << RED << "define_iota 4";
            exit(1);
        }
        if(!itt->second.second){
            cerr << RED << "define_iota 5";
            exit(1);
        }
        if(itt->second.second->type != v){
            cerr << RED << "define_iota 6";
            exit(1);
        }
        if(belongs_to(itt->second.second->index, bounded_indices)){
            cerr << RED << "define_iota 7";
            exit(1);
        }
    }
    if(!itf->second.second->is_unique()){
        cerr << RED << "define_iota 8";
        exit(1);
    }
    // vs user_def_join = tokenize(itf->second.first.first);
    for(auto& str:raw_tokenize(itf->second.first.first)){
        auto itm = mappings.find(str);
        if(itm != mappings.end()) user_def += itm->second;
        else user_def += str;
    }
    vs save_def_join = split_string_by_space(itf->second.first.second);
    for(auto& str:save_def_join){
        auto itm = mappings.find(str);
        if(itm != mappings.end()) str = itm->second;
    }
    ui curr = 0;
    formula* F = parse_f(L, save_def_join, curr, save_def_join.size());
    L->iota_map.emplace(new_name, std::move(make_pair(make_pair(
        user_def, join(save_def_join)), make_pair(L->iota_arity.size(), u_pf(F)))));
    L->iota_arity.push_back({mappings.size(), new_name});// mappings.size() is arity of function excluding scoped variable
    coutI << new_name << ":" << user_def << " : " << *F << endl;
    coutI.close();
    coutI.open("iota.txt", ios::app);
}
void change_bounded(s_pl L, ofstream& coutP, ofstream& coutH){// Cb
    string formula_name, old_var, new_var, new_name;
    ui rank;
    if(guide) cout << "Enter the name of the original formula ";
    cin >> formula_name;
    if(guide) cout << "Enter the old name of the bounded variable which you want to replace ";
    cin >> old_var;
    if(guide) cout << "Enter the new name of the bounded variable which you want to replace ";
    cin >> new_var;
    if(guide) cout << "Enter the name of the newly proven statement ";
    cin >> new_name;
    if(guide) cout << "Enter the position(rank) of the variable which you want to replace(1-based indexing) ";
    cin >> rank;
    coutH << "Cb " << formula_name << " " << old_var << " " << new_var << " " << new_name << " " << rank << endl;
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
    string user_def = change_bounded(L, itf->second.first.first, ito->second.first.first, itn->second.first.first, rank);
    F2->change_bounded(T1.index, T2.index, rank);
    if(rank){
        cerr << RED << "change_bounded 8";
        exit(1);
    }
    if(new_name.empty()){
        cerr << RED << "change_bounded 9";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "change_bounded 10";
        exit(1);
    }
    if(belongs_to(T2.index, F1->bounded())){
        cerr << RED << "change_bounded 11";
        exit(1);
    }
    if(belongs_to(T2.index, F1->free())){// to avoid nested scoping
        cerr << RED << "change_bounded 12";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "change_bounded 13";
        exit(1);
    }

    F1 = new formula(L, u_pf(F2), 3, u_pf(F1));
    if(belongs_to(T1.index, F2->free())){// if the old index already had nested scoping then user_def is modified
        cerr << YELLOW << "Warning! " + old_var + " was also free" << RESET << endl;
        // user_def = F1->fancy();
    }
    // string user_def = "changed bounded " + old_var + " in " + formula_name + " to " + new_var;
    string save_def = join(F1->save_def());
    L->proven_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pf(F1))));
    coutP << new_name << ":" << user_def << " : " << *F1 << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void change_all(s_pl L, ofstream& coutP, ofstream& coutH){
    string formula_name, old_var, new_var, new_name;
    if(guide) cout << "Enter the name of the original formula ";
    cin >> formula_name;
    if(guide) cout << "Enter the old name of the free variable which you want to replace ";
    cin >> old_var;
    if(guide) cout << "Enter the new name of the free variable which you want to replace ";
    cin >> new_var;
    if(guide) cout << "Enter the name of the newly proven statement ";
    cin >> new_name;
    coutH << "Cf " << formula_name << " " << old_var << " " << new_var << " " << new_name << endl;
    auto itf = L->formula_map.find(formula_name);
    auto ito = L->term_map.find(old_var);
    auto itn = L->term_map.find(new_var);
    if(itf == L->formula_map.end()){
        cerr << RED << "change_all 1";
        exit(1);
    }
    if(ito == L->term_map.end()){
        cerr << RED << "change_all 2";
        exit(1);
    }
    if(itn == L->term_map.end()){
        cerr << RED << "change_all 3";
        exit(1);
    }
    if(!itf->second.second){
        cerr << RED << "change_all 4";
        exit(1);
    }
    if(!ito->second.second){
        cerr << RED << "change_all 5";
        exit(1);
    }
    if(!itn->second.second){
        cerr << RED << "change_all 6";
        exit(1);
    }
    formula* F1 = new formula(*itf->second.second);
    formula* F2 = new formula(*F1);
    const term& T1 = *ito->second.second;
    const term& T2 = *itn->second.second;
    if(T1.type != v || T2.type != v){
        cerr << RED << "change_all 7";
        exit(1);
    }
    if(L->relation_custom.count(new_name)){
        cerr << RED << "change_all 8";
        exit(1);
    }
    if(new_name.empty()){
        cerr << RED << "change_all 9";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "change_all 10";
        exit(1);
    }
    if(F2->change_all(T1.index, T2.index)){
        cerr << RED << "change_all 11";
        exit(1);
    }
    if(!L->valid_name(new_name)){
        cerr << RED << "change_all 12";
        exit(1);
    }
    
    F1 = new formula(L, u_pf(F2), 3, u_pf(F1));
    string user_def = substitute_user(itf->second.first.first, ito->second.first.first, itn->second.first.first);
    string save_def = join(F1->save_def());
    // if(belongs_to(T2.index, F2->bounded())) user_def = F1->fancy();
    L->proven_map.emplace(new_name, std::move(make_pair(make_pair(user_def, save_def), u_pf(F1))));
    coutP << new_name << ":" << user_def << " : " << *F1 << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void fold(s_pl L, ofstream& coutP, ofstream& coutH){// fold
    string symbol_name, formula_name, new_name, ranks;
    vui rank_seq;
    if(guide) cout << "Enter the symbol to be unfolded ";
    cin >> symbol_name;
    if(guide) cout << "Enter the name of the formula which you want to unfold ";
    cin >> formula_name;
    if(guide) cout << "Enter the name of the newly proven statement ";
    cin >> new_name;
    if(guide) cout << "Enter the positions(ranks) of the places where you want to unfold that symbol(1-based indexing) ";
    getline(cin, ranks);// useless
    getline(cin, ranks);
    coutH << "fold " << symbol_name << " " << formula_name << " " << new_name << endl << ranks << endl;
    for(auto& str:split_string_by_space(ranks)) rank_seq.push_back(to_num(str));
    if(new_name.empty()){
        cerr << RED << "fold 1";
        exit(1);
    }
    if(new_name[0] == ' '){
        cerr << RED << "fold 2";
        exit(1);
    }
    if(!L->valid_name(new_name)){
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
    string user_def = it1->second.first.first;
    const formula& F = *it1->second.second;
    formula* F2 = new formula(F);
    formula* F3 = new formula(F);
    if(symbol_name == "∃") for(auto& rank:rank_seq){
        user_def = remove_exist(user_def, rank);
        F3->remove_exist(rank);
    }
    else if(symbol_name == "∃!") for(auto& rank:rank_seq){
        string new_var;
        if(guide) cout << "Enter the new variable name which will be formed on unfolding ∃! ";
        cin >> new_var;
        coutH << new_var << " ";
        auto itt = L->term_map.find(new_var);
        if(itt == L->term_map.end()){
            cerr << RED << "fold 5";
            exit(1);
        }
        if(!itt->second.second){
            cerr << RED << "fold 6";
            exit(1);
        }
        if(itt->second.second->type != v){
            cerr << RED << "fold 7";
            exit(1);
        }
        ui new_index = itt->second.second->index;
        if(belongs_to(new_index, F3->free()) || belongs_to(new_index, F3->bounded())){
            cerr << RED << "fold 8";
            exit(1);
        }
        user_def = remove_unique(L, user_def, rank, new_var);
        F3->remove_unique(rank, new_index);
    }
    else if(it2 != L->function_custom.end()) for(auto& rank:rank_seq){
        user_def = remove_function(L, user_def, rank, it2);
        F3->remove_function(rank, it2->second.second.first);
    }
    else if(it3 != L->relation_custom.end()) for(auto& rank:rank_seq){
        user_def = remove_relation(L, user_def, rank, it3);
        F3->remove_relation(rank, it3->second.second.first);
    }
    else if(it4 != L->iota_map.end()) for(auto& rank:rank_seq){
        string new_var1, new_var2;
        if(guide) cout << "Enter the new outer bounded variable name(u) which will be formed on unfolding iota function ";
        cin >> new_var1;
        coutH << new_var1 << " ";
        if(guide) cout << "Enter the new inner bounded variable name(v) which will be formed on unfolding iota function ";
        cin >> new_var2;
        coutH << new_var2 << " ";
        auto it5 = L->term_map.find(new_var1);
        if(it5 == L->term_map.end()){
            cerr << RED << "fold 9";
            exit(1);
        }
        if(!it5->second.second){
            cerr << RED << "fold 10";
            exit(1);
        }
        if(it5->second.second->type != v){
            cerr << RED << "fold 11";
            exit(1);
        }
        ui u = it5->second.second->index;
        auto it6 = L->term_map.find(new_var2);
        if(it6 == L->term_map.end()){
            cerr << RED << "fold 12";
            exit(1);
        }
        if(!it6->second.second){
            cerr << RED << "fold 13";
            exit(1);
        }
        if(it6->second.second->type != v){
            cerr << RED << "fold 14";
            exit(1);
        }
        ui v = it6->second.second->index;
        sui F3_var = F3->free();
        if(belongs_to(u, F3_var) || belongs_to(v, F3_var)){
            cerr << RED << "fold 15";
            exit(1);
        }
        F3_var = F3->bounded();
        if(belongs_to(v, F3_var) || belongs_to(v, F3_var)){
            cerr << RED << "fold 16";
            exit(1);
        }
        ui term_pos = F3->remove_iota(rank, it4->second.second.first, u, v);
        user_def = remove_iota(L, user_def, rank, it4, new_var1, new_var2, term_pos);
    }
    // else if(symbol_name == "all") for(auto& rank:rank_seq) F3->remove_all_quantifiers();
    // above was removed because its user_def will be very complicated
    else{
        cerr << RED << "fold 17";
        exit(1);
    }
    if((symbol_name == "∃!" || it4 != L->iota_map.end()) && !rank_seq.empty()) coutH << endl;

    F2 = new formula(L, u_pf(F3), 3, u_pf(F2));// folded ⇔ unfolded
    // cout << YELLOW << it1->second.first.first << endl;
    // cout << user_def << endl << RESET;
    user_def = "(" + it1->second.first.first + ") ⇔ (" + user_def + ")";
    user_def = remove_brackets(user_def);
    // string user_def = ranks + " unfold " + symbol_name + " " + it1->second.first.first;
    L->proven_map.emplace(new_name, std::move(make_pair(make_pair(user_def, join(F2->save_def())), u_pf(F2))));
    coutP << new_name << ": " << L->proven_map.at(new_name).first.first << " : " << *F2 << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void save(s_pl L, ofstream& couts, ofstream& coutH){// save
    coutH << "save" << endl;
    couts << L->var_count << endl;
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
        couts << it->second.second.first << endl;
    }
    couts << L->relation_custom.size() << endl;
    for(auto it=L->relation_custom.begin(); it!=L->relation_custom.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
        couts << it->second.second.first << endl;
    }
    couts << L->iota_map.size() << endl;
    for(auto it=L->iota_map.begin(); it!=L->iota_map.end(); ++it){
        couts << it->first << endl;
        couts << it->second.first.first << endl;
        couts << it->second.first.second << endl;
        couts << it->second.second.first << endl;
    }

    couts.close();
    couts.open("save.txt", ios::app);
}
void load(s_pl L, ifstream& cins, ofstream& coutt, ofstream& coutp, ofstream& coutf, 
    ofstream& coutP, ofstream& coutF, ofstream& coutR, ofstream& coutI, ofstream& coutH){
    coutH << "load" << endl;
    cins >> L->var_count;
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
        cins >> First;// name
        cins.get(useless);
        getline(cins, Second);// user_def
        getline(cins, Third);// save_def
        cins >> arity;// index
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        term* T = parse_t(L, seq, curr, seq.size());
        L->function_custom.emplace(First, std::move(make_pair(make_pair(Second, Third), make_pair(arity, u_pt(T))))); 
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// relation_custom
        cins >> First;
        cins.get(useless);
        getline(cins, Second);// user_def
        getline(cins, Third);// save_def
        cins >> arity;// index
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        formula* F = parse_f(L, seq, curr, seq.size());
        L->relation_custom.emplace(First, std::move(make_pair(make_pair(Second, Third), make_pair(arity, u_pf(F)))));  
    }
    cins >> count;
    cins.get(useless);
    for(ui i=0; i<count; ++i){// iota_map
        cins >> First;
        cins.get(useless);
        getline(cins, Second);// user_def
        getline(cins, Third);// save_def
        cins >> arity;// index
        vs seq = split_string_by_space(Third);
        ui curr = 0;
        formula* F = parse_f(L, seq, curr, seq.size());
        L->relation_custom.emplace(First, std::move(make_pair(make_pair(Second, Third), make_pair(arity, u_pf(F)))));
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
    show_term(L, &coutt, nullptr);
    show_prop(L, &coutp, nullptr);
    show_formula(L, &coutf, nullptr);
    show_proven(L, &coutP, nullptr);
    show_function(L, &coutF, nullptr);
    show_relation(L, &coutR, nullptr);
    show_iota(L, &coutI, nullptr);
}
void undo(s_pl L, ofstream& coutH, ofstream& coutt, ofstream& coutp, ofstream& coutf, 
    ofstream& coutP, ofstream& coutF, ofstream& coutR, ofstream& coutI){
    coutH.flush();
    ss_ actions = {"show_t", "show_f", "show_p", "show_P", "show_F", "show_R", "show_I", 
        "dt", "df", "dp", "dP", "fold", "rt", "rf", "rp", "ct", "cf", "cp", "st", "sf", "new",
        "sp", "spf", "ua", "ir", "def_f", "def_r", "iota", "Cb", "Cf", "guide", "exit", 
        "save", "load", "save2", "load2", "saveH", "loadH", "ctf", "cpf", "cff", "undo"};
    while(true){
        ifstream cinH("history.txt", ios::binary);
        if(!cinH) break;
        cinH.seekg(0, ios::end);
        streamoff size = cinH.tellg();
        if(size == 0) break; // file empty
        string last_line;
        streamoff pos = size - 1;
        // Skip trailing newline(s)
        char c;
        while(pos >= 0){
            cinH.seekg(pos);
            cinH.get(c);
            if (c != '\n') break;
            pos--;
        }
        if(pos < 0){
            // file contains only newlines → clear it
            cinH.close();
            ofstream("history.txt", ios::trunc).close();
            break;
        }
        // Read last line backwards
        while(pos >= 0){
            cinH.seekg(pos);
            cinH.get(c);
            if (c == '\n') break;
            last_line.push_back(c);
            pos--;
        }
        reverse(last_line.begin(), last_line.end());
        cinH.close();
        // Truncate file
        streamoff new_size = (pos < 0 ? 0 : pos + 1);
        filesystem::resize_file("history.txt", new_size);      
        // Call user function
        vs seq = split_string_by_space(last_line);
        if(seq.empty()){
            cerr << RED << "undo 1";
            exit(1);
        }
        if(belongs_to(seq[0], actions)){
            ss_ forbidden = {"rt", "rf", "rp", "dt", "df", "dp", "dP", "save", 
                "load", "save2", "load2", "saveH", "loadH", "undo", "exit"};
            ss_ remove_first = {"ct", "cp", "cf", "ctf", "cpf", "cff"};
            if(belongs_to(seq[0], forbidden)){// They can't be undone
                cerr << RED << "undo 2";
                exit(1);
            }else if(seq[0] == "fold"){
                if(seq.size() < 4){
                    cerr << RED << "undo 3";
                    exit(1);
                }
                auto it = L->proven_map.find(seq[3]);
                if(it == L->proven_map.end()){
                    cerr << RED << "undo 4";
                    exit(1);
                }
                L->proven_map.erase(it);
            }else if(belongs_to(seq[0], remove_first)){
                if(seq.size() != 3){
                    cerr << RED << "undo 5";
                    exit(1);
                }
                if(seq[0] == "ct" || seq[0] == "ctf"){
                    auto it = L->term_map.find(seq[1]);
                    if(it == L->term_map.end()){
                        cerr << RED << "undo 6";
                        exit(1);
                    }
                    L->term_map.erase(it);
                }
                if(seq[0] == "cp" || seq[0] == "cpf"){
                    auto it = L->prop_map.find(seq[1]);
                    if(it == L->prop_map.end()){
                        cerr << RED << "undo 7";
                        exit(1);
                    }
                    L->prop_map.erase(it);
                }
                if(seq[0] == "cf" || seq[0] == "cff"){
                    auto it = L->formula_map.find(seq[1]);
                    if(it == L->formula_map.end()){
                        cerr << RED << "undo 8";
                        exit(1);
                    }
                    L->formula_map.erase(it);
                }
            }else if(seq[0] == "st"){
                if(seq.size() != 5){
                    cerr << RED << "undo 9";
                    exit(1);
                }
                auto it = L->term_map.find(seq[1]);
                if(it == L->term_map.end()){
                    cerr << RED << "undo 10";
                    exit(1);
                }
                L->term_map.erase(it);
            }else if(seq[0] == "sp"){
                if(seq.size() != 5){
                    cerr << RED << "undo 11";
                    exit(1);
                }
                auto it = L->prop_map.find(seq[1]);
                if(it == L->prop_map.end()){
                    cerr << RED << "undo 12";
                    exit(1);
                }
                L->prop_map.erase(it);
            }else if(seq[0] == "sf"){
                if(seq.size() != 5){
                    cerr << RED << "undo 13";
                    exit(1);
                }
                auto it = L->formula_map.find(seq[1]);
                if(it == L->formula_map.end()){
                    cerr << RED << "undo 14";
                    exit(1);
                }
                L->formula_map.erase(it);
            }else if(seq[0] == "spf"){
                if(seq.size() != 3){
                    cerr << RED << "undo 15";
                    exit(1);
                }
                auto it = L->formula_map.find(seq[1]);
                if(it == L->formula_map.end()){
                    cerr << RED << "undo 16";
                    exit(1);
                }
                L->formula_map.erase(it);
            }else if(seq[0] == "ua"){
                if(seq.size() != 3){
                    cerr << RED << "undo 17";
                    exit(1);
                }
                auto it = L->proven_map.find(seq[1]);
                if(it == L->proven_map.end()){
                    cerr << RED << "undo 18";
                    exit(1);
                }
                L->proven_map.erase(it);
            }else if(seq[0] == "ir"){
                if(seq.size() < 3){
                    cerr << RED << "undo 19";
                    exit(1);
                }
                auto it = L->proven_map.find(seq.back());
                if(it == L->proven_map.end()){
                    cerr << RED << "undo 20";
                    exit(1);
                }
                L->proven_map.erase(it);
            }else if(seq[0] == "def_f"){
                if(L->f_custom.empty()){
                    cerr << RED << "undo 21";
                    exit(1);
                }
                auto it = L->function_custom.find(L->f_custom.back().second);
                if(it == L->function_custom.end()){
                    cerr << RED << "undo 22";
                    exit(1);
                }
                L->function_custom.erase(it);
                L->f_custom.pop_back();
            }else if(seq[0] == "def_r"){
                if(L->r_custom.empty()){
                    cerr << RED << "undo 23";
                    exit(1);
                }
                auto it = L->relation_custom.find(L->r_custom.back().second);
                if(it == L->relation_custom.end()){
                    cerr << RED << "undo 24";
                    exit(1);
                }
                L->relation_custom.erase(it);
                L->r_custom.pop_back();
            }else if(seq[0] == "iota"){
                if(L->iota_arity.empty()){
                    cerr << RED << "undo 25";
                    exit(1);
                }
                auto it = L->iota_map.find(L->iota_arity.back().second);
                if(it == L->iota_map.end()){
                    cerr << RED << "undo 26";
                    exit(1);
                }
                L->iota_map.erase(it);
                L->iota_arity.pop_back();
            }else if(seq[0] == "Cb"){
                if(seq.size() != 6){
                    cerr << RED << "undo 27";
                    exit(1);
                }
                auto it = L->proven_map.find(seq[4]);
                if(it == L->proven_map.end()){
                    cerr << RED << "undo 28";
                    exit(1);
                }
                L->proven_map.erase(it);
            }else if(seq[0] == "Cf"){
                if(seq.size() != 5){
                    cerr << RED << "undo 29";
                    exit(1);
                }
                auto it = L->proven_map.find(seq[4]);
                if(it == L->proven_map.end()){
                    cerr << RED << "undo 30";
                    exit(1);
                }
                L->proven_map.erase(it);
            }else if(seq[0] == "guide") guide = !guide;
            else if(seq[0] == "new"){
                if(seq.size() != 2){
                    cerr << RED << "undo 31";
                    exit(1);
                }
                auto it = L->term_map.find(seq[1]);
                if(it == L->term_map.end()){
                    cerr << RED << "undo 32";
                    exit(1);
                }
                L->term_map.erase(it);
                --L->var_count;
            }
            break;
        }
    }
    coutH.clear();
    coutH.seekp(0, ios::end);
    coutt.close();
    coutt.open("terms.txt");
    show_term(L, &coutt, nullptr);
    coutp.close();
    coutp.open("props.txt");
    show_prop(L, &coutp, nullptr);
    coutf.close();
    coutf.open("formulae.txt");
    show_formula(L, &coutf, nullptr);
    coutP.close();
    coutP.open("proven.txt");
    show_proven(L, &coutP, nullptr);
    coutF.close();
    coutF.open("functions.txt");
    show_function(L, &coutF, nullptr);
    coutR.close();
    coutR.open("relations.txt");
    show_relation(L, &coutR, nullptr);
    coutI.close();
    coutI.open("iota.txt");
    show_iota(L, &coutI, nullptr);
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
        cerr << YELLOW << "Warning! no such free variable" << endl << RESET;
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
    if(J.change_free(x2, x)) return {false, error_index}; else ++error_index;
    if(J.change_free(y2, y)) return {false, error_index}; else ++error_index;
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
    ofstream coutH("history.txt");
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
    while(1){
        cout << MAGENTA << ">> " << RESET;
        cin >> input;
        if(input == "show_t") show_term(L, nullptr, &coutH);
        if(input == "show_f") show_formula(L, nullptr, &coutH);
        if(input == "show_p") show_prop(L, nullptr, &coutH);
        if(input == "show_P") show_proven(L, nullptr, &coutH);
        if(input == "show_F") show_function(L, nullptr, &coutH);
        if(input == "show_R") show_relation(L, nullptr, &coutH);
        if(input == "show_I") show_iota(L, nullptr, &coutH);
        // if(input == "dt") delete_term(L, coutt, coutH);
        // if(input == "df") delete_formula(L, coutf, coutH);
        // if(input == "dp") delete_prop(L, coutp, coutH);
        // if(input == "dP") delete_proven(L, coutP, coutH);
        // if(input == "rt") rename_term(L, coutt, coutH);
        // if(input == "rf") rename_formula(L, coutf, coutH);
        // if(input == "rp") rename_prop(L, coutp, coutH);
        if(input == "new") new_var(L, coutt, coutH);
        if(input == "ct") create_term(L, coutt, coutH);
        if(input == "cf") create_formula(L, coutf, coutH);
        if(input == "cp") create_prop(L, coutp, coutH);
        if(input == "ctf") create_term_full(L, coutt, coutH);
        if(input == "cff") create_formula_full(L, coutf, coutH);
        if(input == "cpf") create_prop_full(L, coutp, coutH);
        if(input == "st") substitute_term(L, coutt, coutH);
        if(input == "sf") substitute_formula(L, coutf, coutH);
        if(input == "sp") substitute_prop(L, coutp, coutH);
        if(input == "spf") substitute_prop_formula(L, coutf, coutH);
        if(input == "ua") use_axiom(L, coutP, coutH);
        if(input == "ir") inference_rule(L, coutP, coutH);
        if(input == "def_f") define_function(L, coutF, coutH);
        if(input == "def_r") define_relation(L, coutR, coutH);
        if(input == "iota") define_iota(L, coutI, coutH);
        if(input == "Cb") change_bounded(L, coutP, coutH);
        if(input == "Cf") change_all(L, coutP, coutH);
        if(input == "fold") fold(L, coutP, coutH);
        if(input == "guide") guide = !guide;
        if(input == "exit") break;
        if(input == "undo") undo(L, coutH, coutt, coutp, coutf, coutP, coutF, coutR, coutI);
        if(input == "save"){
            ofstream couts("save.txt");
            save(L, couts, coutH);
        }
        if(input == "load"){
            ifstream cins("save.txt");
            load(L, cins, coutt, coutp, coutf, coutP, coutF, coutR, coutI, coutH);
        }
        if(input == "save2"){
            coutH << "save2" << endl;
            ifstream cins("save.txt");
            ofstream couts2("save2.txt");
            couts2 << cins.rdbuf();
            couts2.close();
            couts2.open("save2.txt", ios::app);
        }
        if(input == "load2"){
            coutH << "load2" << endl;
            ifstream cins2("save2.txt");
            ofstream couts("save.txt");
            couts << cins2.rdbuf();
            couts.close();
            couts.open("save.txt", ios::app);
        }
        if(input == "saveH"){
            coutH << "saveH" << endl;
            ifstream cinH("history.txt");
            ofstream coutH2("saveH.txt");
            coutH2 << cinH.rdbuf();
            coutH2.close();
            coutH2.open("saveH.txt", ios::app);
        }
        if(input == "loadH"){
            coutH << "loadH" << endl;
            ifstream cinH2("saveH.txt");
            ofstream coutH("history.txt");
            coutH << cinH2.rdbuf();
            coutH.close();
            coutH.open("history.txt", ios::app);
        }
    }
    return 0;
}