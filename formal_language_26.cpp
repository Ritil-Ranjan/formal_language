#include "bits/stdc++.h"
#include <cxxabi.h>
#include <execinfo.h>
#include <dlfcn.h>
#include <regex>
using namespace std;
template<class T>
concept Iterator =
requires(T it_prop){
    ++it_prop;
    *it_prop;
};
template<class T>
concept Streamable =
requires(ostream& os, const T& t){
    os << t;
} && !is_arithmetic_v<T>;
template<class T>
concept Iterable =
requires(T t){
    begin(t);
    end(t);
} && !is_same_v<decay_t<T>, string>;
template<class C, class It>
struct iter_wrap{
    const C* container;
    It it_prop;
};

bool guide = true;
inline constexpr const string RESET   = "\033[0m";
inline constexpr const string RED     = "\033[31m";
inline constexpr const string GREEN   = "\033[32m";
inline constexpr const string YELLOW  = "\033[33m";
inline constexpr const string BLUE    = "\033[34m";
inline constexpr const string MAGENTA = "\033[35m";
inline constexpr const string CYAN    = "\033[36m";
inline constexpr const string GRAY    = "\033[90m";
inline constexpr const string BOLD    = "\033[1m";
char useless;

#pragma region definition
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
// #define cvs_it const vs_it
// #define cvsc_it const vsc_it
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
// #define clvsc_it_it const lvsc_it_it
// #define clvsc_itc_it const lvsc_itc_it
#define slvsc_itc_it stack<lvsc_itc_it>
#define pcvsc_itb pair<const vsc_it, bool>
#define vpcvsc_itb vector<pcvsc_itb>
#define pcvs_itb pair<const vs_it, bool>
#define vpcvs_itb vector<pcvs_itb>
// #define vcvs_it vector<cvs_it>
// #define vcvs_it_it vcvs_it::iterator
// #define vcvs_itc_it vcvs_it::const_iterator
// #define cvcvs_it_it const vcvs_it_it
// #define cvcvs_itc_it const vcvs_itc_it
#define pcvsc_itcvsc_it pair<const vsc_it, const vsc_it>
#define pvspcvsc_itcvsc_it pair<vs, pcvsc_itcvsc_it>
#define vvs_it vector<vs_it>
#define vvs_it_it vvs_it::iterator
#define vvs_itc_it vvs_it::const_iterator
// #define cvvs_it_it const vvs_it_it
// #define cvvs_itc_it const vvs_itc_it
#define msui_it msui::iterator
#define msuic_it msui::const_iterator
#define msppsspuiu_pf_it msppsspuiu_pf::iterator
#define msppsspuiu_pfc_it msppsspuiu_pf::const_iterator
#define pvsc_itb pair<vsc_it, bool>
#define vpvsc_itb vector<pvsc_itb>
#define vvsc_it vector<vsc_it>
#define vvsc_itc_it vvsc_it::const_iterator
// #define cvvsc_itc_it const vvsc_itc_it
#pragma endregion
//#define NDEBUG
#ifndef NDEBUG
#define D_I_I [[maybe_unused]] size_t i = 0;
#define D_I_N ++i;
#define D_I i
string normalize_const(string s){
    // T const&  -> const T&
    s = regex_replace(s, regex(R"(([\w:<>]+)\s+const\s*&)", regex::optimize), "const $1&");
    // T const*  -> const T*
    s = regex_replace(s, regex(R"(([\w:<>]+)\s+const\s*\*)", regex::optimize), "const $1*");
    // T const   -> const T
    s = regex_replace(s, regex(R"(([\w:<>]+)\s+const\b)", regex::optimize), "const $1");
    return s;
}
string strip_std(string s){
    const string needle = "std::";
    size_t pos;
    while((pos = s.find(needle)) != string::npos) s.erase(pos, needle.size());
    return s;
}
string demangle(const char* name){
    int status = 0;
    char* dem = abi::__cxa_demangle(name, nullptr, nullptr, &status);
    string out = (status == 0 && dem)? dem: name;
    free(dem);
    out = strip_std(out);
    out = normalize_const(out);
    return out;
}
string pretty_type(string s) {
    // Remove namespace prefixes
    const vector<string> remove_prefixes = {"std::", "__1::", "class ", "struct "};
    for (auto& prefix : remove_prefixes) {
        size_t pos;
        while ((pos = s.find(prefix)) != string::npos) s.erase(pos, prefix.size());
    }

    // Normalize const placement: "T const" -> "const T"
    if (auto pos = s.find(" const"); pos != string::npos) {
        s.erase(pos, 6);
        s = "const " + s;
    }

    // Remove trailing reference markers
    while (!s.empty() && (s.back() == '&' || s.back() == '*')) s.pop_back();

    // Replace all occurrences of long string types with "string"
    const vector<string> string_variants = {
        "basic_string<char, char_traits<char>, allocator<char>>",
        "basic_string<char>",
        "char*",
        "const char*",
        "char const*"
    };
    for (auto& variant : string_variants) {
        size_t pos = 0;
        while ((pos = s.find(variant, pos)) != string::npos) {
            s.replace(pos, variant.length(), "string");
            pos += 6; // move past the replacement
        }
    }

    return s;
}
string shorten_type(string s){
    // Remove common namespaces
    vector<string> prefixes = {"__1::", "std::", "class ", "struct "};
    for(auto& p: prefixes){
        size_t pos;
        while((pos = s.find(p)) != string::npos) s.erase(pos, p.size());
    }

    // Replace basic_string with string
    const vector<string> string_variants = {
        "basic_string<char, char_traits<char>, allocator<char>>",
        "basic_string<char>",
        "char*",
        "const char*",
        "char const*"
    };
    for(auto& var: string_variants){
        size_t pos = 0;
        while((pos = s.find(var, pos)) != string::npos){
            s.replace(pos, var.length(), "string");
            pos += 6;
        }
    }

    // Recursively shorten templates like vector<...>, pair<...>, map<...>
    regex tpl(R"((\w+)<([^<>]+)>)"); // matches Container<args>
    smatch m;
    while(regex_search(s, m, tpl)){
        string container = m[1];
        string args = m[2];
        s.replace(m.position(), m.length(), container + "<" + shorten_type(args) + ">");
    }

    return s;
}
string demangle_short(const char* name){
    int status = 0;
    char* dem = abi::__cxa_demangle(name, nullptr, nullptr, &status);
    string out = (status == 0 && dem) ? dem : name;
    free(dem);
    return shorten_type(out);
}
void print_stacktrace(){
    constexpr int MAX = 64;
    void* frames[MAX];
    int n = backtrace(frames, MAX);
    cerr << "\n\033[1;35m==== STACK TRACE ====\033[0m\n";
    for(int i = 1; i < n; ++i){
        Dl_info info;
        if(dladdr(frames[i], &info) && info.dli_sname)
            cerr << "\033[36m#" << i << " \033[33m" << demangle_short(info.dli_sname) << "\033[0m\n";
        else cerr << "#" << i << " <unknown>\n";
    }
    cerr << "\033[1;35m=====================\033[0m\n";
}
class language;
class term;
class formula;
class prop;

string safe_dump(const term& t);
string safe_dump(const prop& p);
string safe_dump(const formula& f);
string safe_dump(const language& L);
template<class R, class... Args>
string safe_dump(const function<R(Args...)>& f);
inline string safe_dump(const char* s);
template<class T>
string safe_dump(T* p);
template<class T>
string safe_dump(const unique_ptr<T>& p);
template<class T>
string safe_dump(const unique_ptr<T>& p);
template<class T>
string safe_dump(const shared_ptr<T>& p);
template<Streamable T>
string safe_dump(const T& v);
template<Iterable C>
requires (!is_same_v<C,string>)
string safe_dump(const C& c);
template<class A,class B>
string safe_dump(const pair<A,B>& p);
template<class Tuple,size_t...I>
string dump_tuple(const Tuple& t,index_sequence<I...>);
template<class...Ts>
string safe_dump(const tuple<Ts...>& t);
template<class C, class It>
string safe_dump(const iter_wrap<C,It>& w);
template<Iterator It>
string safe_dump(const It&);
// template<class T>
// string safe_dump(const T& v);//// forward declaration

template<class R, class... Args>
string safe_dump(const function<R(Args...)>& f){
    if(!f) return "<function: empty>";

    string out = "<function ";
    out += demangle(typeid(R).name());
    out += "(";

    bool first=true;
    ((out += (first?"":", ") + demangle(typeid(Args).name()), first=false), ...);
    out += ")";

    // Try function pointer
    if(auto p = f.template target<R(*)(Args...)>()) {
        Dl_info info;
        if(dladdr((void*)*p, &info) && info.dli_sname) {
            out += " = ";
            out += demangle(info.dli_sname);
        }
    } else {
        // lambda / functor
        out += " ";
        out += demangle(f.target_type().name());
    }

    out += ">";
    return out;
}
template<class T>
requires is_arithmetic_v<T>
string safe_dump(T v){ return to_string(v);}// for arithmetic types
inline string safe_dump(const string& s){ return "\"" + s + "\"";}// for string1
inline string safe_dump(const char* s){// for string2
    if(!s) return "<null>";
    return "\"" + string(s) + "\"";
}
template<class T>
string safe_dump(T* p){// for raw pointers
    if(!p) return "<null>";
    return safe_dump(*p);
}
template<class T>
string safe_dump(const unique_ptr<T>& p){// for unique pointers
    if(!p) return "<null>";
    return safe_dump(*p);
}
template<class T>
string safe_dump(const shared_ptr<T>& p){// for shared pointers
    if(!p) return "<null>";
    return safe_dump(*p);
}
template<Streamable T>
string safe_dump(const T& v){// for types which have << operator overloaded
    try{
        ostringstream oss;
        oss << v;
        return oss.str();
    }catch(...){
        return "<unprintable>";
    }
}
template<Iterable C>
requires (!is_same_v<C,string>)
string safe_dump(const C& c){// for iterables like STL containers
    string out = "[";
    bool first = true;
    for(auto&& x: c){
        if(!first) out += ", ";
        first = false;
        out += safe_dump(x);
    }
    out += "]";
    return out;
}
template<class A,class B>
string safe_dump(const pair<A,B>& p) {// for pairs(STL)
    return "(" + safe_dump(p.first) + ", " + safe_dump(p.second) + ")";
}
template<class Tuple,size_t...I>
string dump_tuple(const Tuple& t,index_sequence<I...>){
    string s="(";
    ((s += safe_dump(get<I>(t)) + ", "),...);
    if(sizeof...(I)) s.erase(s.size()-2);
    s += ")";
    return s;
}
template<class...Ts>
string safe_dump(const tuple<Ts...>& t){// for tuples
    return dump_tuple(t,index_sequence_for<Ts...>{});
}
template<class C>
long dist_from_end(const iter_wrap<C, typename C::const_iterator>& w) {
    return std::distance(w.it_prop, w.container->cend());
}
template<class C, class It>
auto make_iter(const C& c, It it) {
    using CI = typename C::const_iterator;
    return iter_wrap<C, CI>{ &c, CI(it) };
}
template<class It>
string iterator_type_name() {
    return pretty_type(demangle(typeid(It).name()));
}
template<class C, class It>
string safe_dump(const iter_wrap<C,It>& w) {// for iterators + their container
    ostringstream out;

    auto end = w.container->end();
    bool is_end = (w.it_prop == end);

    out << "{ ";

    out << "state: " << (is_end ? "end()" : "valid");

    out << ", from_end: " << dist_from_end(w);

    if(!is_end) {
        out << ", value: ";
        try {
            out << safe_dump(*w.it_prop);
        } catch(...) {
            out << "<unprintable>";
        }
    }

    out << ", container: [";

    bool first = true;
    auto cit = w.it_prop;               // iterator or const_iterator
    auto cend = w.container->end();

    for(auto it_prop = w.container->begin(); it_prop != cend; ++it_prop) {
        if(!first) out << ", ";
        first = false;

        bool active = (!is_end && it_prop == cit);

        if(active) out << BOLD;

        try {
            out << safe_dump(*it_prop);
        } catch(...) {
            out << "<unprintable>";
        }

        if(active) out << RESET;
    }

    out << "]";

    out << " }";

    return out.str();
}
template<Iterator It>
string safe_dump(const It&) {// for plain iterators
    return "<iterator (use make_iter(container,it_prop))>";
}

inline vector<string> split_names(const string& s)
{
    vector<string> r;
    string cur;
    int depth = 0;

    for(char c : s)
    {
        if(c == ',' && depth == 0)
        {
            r.push_back(cur);
            cur.clear();
        }
        else
        {
            if(c=='<'||c=='('||c=='[') depth++;
            if(c=='>'||c==')'||c==']') depth--;
            cur += c;
        }
    }

    if(!cur.empty()) r.push_back(cur);

    for(auto& x : r)
    {
        while(!x.empty() && x.front()==' ') x.erase(x.begin());
        while(!x.empty() && x.back()==' ') x.pop_back();
    }

    return r;
}
template<class T>
void print_one(const string& name, const T& v)
{
    try {
        string type = pretty_type(demangle(typeid(T).name()));
        cerr << CYAN << "[" << type << "] " << RESET;
        cerr << name << " = " << safe_dump(v) << "\n";
    } catch(...) {
        cerr << name << " = <unprintable>\n";
    }
}
template<class... Ts>
void print_named_locals(const char* names_cstr, Ts&&... xs)
{
    auto names = split_names(names_cstr);
    size_t i = 0;

    (print_one(names[i++], xs), ...);
}
template<typename T>
void safe_print(const char* name, const T& value) {
    try{
        string type = pretty_type(demangle(typeid(T).name()));
        cerr << CYAN << "[" << type << "] " << RESET;
        cerr << name << " = " << safe_dump(value) << "\n";
    }catch(...){
        cerr << name << " = <unprintable>\n";
    }
}
template<typename T>
void safe_print(const char* /*name*/, T&& value) {
    try{
        string type = pretty_type(demangle(typeid(T).name()));
        cerr << CYAN << "[" << type << "] " << RESET;
        cerr << safe_dump(value) << "\n";
    }catch(...){
        cerr << "<unprintable>\n";
    }
}
template<class C, class It>
void safe_print(const char* name, const iter_wrap<C,It>& w) {
    try{
        cerr << CYAN << "[" << iterator_type_name<It>() << "] " << RESET;
        cerr << name << " = " << safe_dump(w) << "\n";
    }catch(...){
        cerr << "<unprintable>\n";
    }
}
template<class C, class It>
void safe_print(const char*, iter_wrap<C,It>&& w) {
    try{
        cerr << CYAN << "[" << iterator_type_name<It>() << "] " << RESET;
        cerr << safe_dump(w) << "\n";
    }catch(...){
        cerr << "<unprintable>\n";
    }
}
template<typename... Ts>
void print_locals(const char* names, Ts&&... args) {
    // names is a comma-separated string of variable names
    stringstream ss(names);
    string name;
    // size_t idx = 0;
    ((getline(ss, name, ','), safe_print(name.c_str(), args)), ...);
}
#define ASSERT(cond, ...)                                                   \
    do{                                                                    \
        if(cond){                                                      \
            cerr << "\n"                                               \
                      << BOLD << RED                                 \
                      << "ASSERTION FAILED"                                  \
                      << RESET << "\n\n";                                \
                                                                            \
            do{                                                        \
                constexpr const char* _cond_str = #cond;                \
                if(strcmp(_cond_str, "false") != 0){                      \
                    cerr << YELLOW << "Condition: "                 \
                    << RESET << _cond_str << "\n";                  \
                }                                                       \
            }while(0);                                                 \
                                                                            \
            cerr << YELLOW << "Location : "                         \
                      << RESET << __FILE__ << ":" << __LINE__ << "\n";  \
                                                                            \
            cerr << YELLOW << "Function : "                         \
                      << RESET << __func__ << "\n";                     \
                                                                            \
            print_named_locals(#__VA_ARGS__, __VA_ARGS__);                       \
            print_stacktrace();                                             \
            abort();                                                   \
        }                                                                   \
    }while(0)
#else
#define ASSERT(cond, ...) ((void)0)
#define D_I_I
#define D_I_N
#define D_I i
#endif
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
vs tokenize(const string& input){
    vs answer;
    string curr;

    for(auto it_prop = input.begin(); it_prop != input.end();){
        uc c = sc<uc>(*it_prop);

        // whitespace
        if(c == ' ' || c == '\n' || c == '\t' || c == ','){
            if(!curr.empty()){
                answer.push_back(curr);
                curr.clear();
            }
            ++it_prop;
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
            ++it_prop;
        }

        // UTF-8 character (1–4 bytes)
        else{
            size_t len = utf8_len(c);

            if(len > 1){
                if(!curr.empty()){
                    answer.push_back(curr);
                    curr.clear();
                }

                string u(it_prop, it_prop + len);
                it_prop += len;

                // special handling for ∃!
                if(u == "∃" && it_prop != input.end() && *it_prop == '!'){
                    u += *it_prop;
                    ++it_prop;
                }

                answer.push_back(u);
            }
            else{
                curr += *it_prop;
                ++it_prop;
            }
        }
    }

    if(!curr.empty()) answer.push_back(curr);
    return answer;
}
vs raw_tokenize(const string& input){
    vs answer;
    string curr;

    for(auto it_prop = input.begin(); it_prop != input.end();){
        uc c = sc<uc>(*it_prop);

        // whitespace
        if(c == ' ' || c == '\n' || c == '\t' || c == ','){
            if(!curr.empty()){
                answer.push_back(curr);
                curr.clear();
            }
            answer.emplace_back(1, c);
            ++it_prop;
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
            ++it_prop;
        }

        // UTF-8 character (1–4 bytes)
        else{
            size_t len = utf8_len(c);

            if(len > 1){
                if(!curr.empty()){
                    answer.push_back(curr);
                    curr.clear();
                }

                string u(it_prop, it_prop + len);
                it_prop += len;

                if(u == "∃" && it_prop != input.end() && *it_prop == '!'){
                    u += *it_prop;
                    ++it_prop;
                }

                answer.push_back(u);
            }
            else{
                curr += *it_prop;
                ++it_prop;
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
        ASSERT(str[i-1] < '0' || str[i-1] > '9', "not a digit between 0 and 9", i, str);
        answer = answer * 10 + (str[i-1] - '0');
    }
    return answer;
}
vvb pow_2_n(const ui& n){
    // if(n < 0 || n > 20){
    //     // Limit n to a reasonable number to prevent excessive memory usage (2^20 is about 1 million)
    //     cerr << RED << "Error: Size n must be between 0 and 20." << endl;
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

        // 2. Duplication Check: If we've seen it_prop before, it_prop's not a permutation
        if(seen[x]) return false;

        // Mark this number as visited
        seen[x] = true;
    }

    // If we passed all checks, it_prop is a permutation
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
// string remove_exist(const string& user_def, ui rank){
//     string answer;
//     vs seq = raw_tokenize(user_def);
//     for(auto it_prop=seq.begin(); it_prop!=seq.end(); ++it_prop){
//         if(*it_prop == "∃"){
//             --rank;
//             if(rank){
//                 answer += "∃";
//                 continue;
//             }
//             answer += "¬∀";
//             ++it_prop;
//             while(*it_prop == " "){
//                 answer += *it_prop;
//                 ++it_prop;
//             }
//             answer += *it_prop;
//             answer += " ¬";
//         }else answer += *it_prop;
//     }
//     return answer;
// }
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
    
    language(const vpuis& f_arity = {}, const vpuis& r_arity = {}): var_count(0), f_arity(f_arity), r_arity(r_arity){
        for(ui i=0; i<f_arity.size(); ++i) function_map[f_arity[i].second] = i;
        for(ui i=0; i<r_arity.size(); ++i) relation_map[r_arity[i].second] = i;
    }
    language(const vui& f_arity1 = {}, const vui& r_arity1 = {}): var_count(0){
        for(ui i=0; i<f_arity1.size(); ++i) f_arity.push_back({f_arity1[i], "f" + to_string(i)});//✅ should not be sub()
        for(ui i=0; i<r_arity1.size(); ++i) r_arity.push_back({r_arity1[i], "R" + to_string(i)});//✅ should not be sub()
        for(ui i=0; i<f_arity.size(); ++i) function_map[f_arity[i].second] = i;
        for(ui i=0; i<r_arity.size(); ++i) relation_map[r_arity[i].second] = i;
    }
    string print_safe() const{
        ostringstream os;
        for(ui i=0; i<f_arity.size(); ++i) os << safe_dump("f") << safe_dump(sub(i)) << safe_dump("(") <<
            safe_dump(f_arity[i].first) << " " << safe_dump(f_arity[i].second) << safe_dump(")") << endl;
        os << endl;
        for(ui i=0; i<r_arity.size(); ++i) os << safe_dump("r") << safe_dump(sub(i)) << safe_dump("(") <<
            safe_dump(r_arity[i].first) << " " << safe_dump(r_arity[i].second) << safe_dump(")") << endl;
        os << endl;
        for(auto& [str, i]:function_map) os << safe_dump(str) << safe_dump(": f") << safe_dump(sub(i)) << endl;
        os << endl;
        for(auto& [str, i]:relation_map) os << safe_dump(str) << safe_dump(": R") << safe_dump(sub(i)) << endl;
        os << endl;
        return os.str();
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

class term{
    const s_pl L;
  public:
    te type;
    ui index;
    vu_pt op;
    term(const s_pl& L, const te& type = c, const ui& index = 0, vu_pt operands = {}):
    L(L), type(type), index(index), op(std::move(operands)){
        ASSERT(!L, *this);
        ASSERT(type == f && index >= L->f_arity.size(), *this);
        ASSERT(type == f && op.size() != L->f_arity[index].first, *this);
        ASSERT(type == g && index >= L->f_custom.size(), *this);
        ASSERT(type == g && op.size() != L->f_custom[index].first, *this);
        ASSERT(type == i && index >= L->iota_arity.size(), *this);
        ASSERT(type == i && op.size() != L->iota_arity[index].first, *this);
        D_I_I;
        for(auto& Term:op) if(!Term) ASSERT(true, "nullptr operand", D_I, *this); else D_I_N;
    }
    bool operator==(const term& t1) const{
        if(type != t1.type) return false;
        if(index != t1.index) return false;
        if(op.size() != t1.op.size()) return false;
        auto it_prop = op.begin();
        auto it1 = t1.op.begin();
        while(it_prop != op.end()){
            ASSERT(!*it_prop, make_iter(op, it_prop), make_iter(t1.op, it1), *this);
            ASSERT(!*it1, make_iter(op, it_prop), make_iter(t1.op, it1), *this);
            if(**it_prop != **it1) return false;
            ++it_prop;
            ++it1;
        }
        return true;
    }
    bool operator!=(const term& t) const{ return !(*this == t);}
    term(term&& t) noexcept: L(t.L), type(t.type), index(t.index), op(std::move(t.op)){}
    term& operator=(term&& t) noexcept{
        ASSERT(L != t.L, L, t.L, *this, t);
        type = t.type;
        index = t.index;
        op = std::move(t.op);
        return *this;
    }
    string print_safe() const{
        string answer;
        switch(type){
            case d: return safe_dump("d" + sub(index) + " ");
            case v: return safe_dump("v" + sub(index) + " ");
            case c: return safe_dump("c" + sub(index) + " ");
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
        answer += safe_dump(sub(index) + " ");
        D_I_I;
        for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
            answer += safe_dump(string(*Term));
            D_I_N;
        }
        return answer;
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
                D_I_I;
                for(auto& Term:op) if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer, Type); else D_I_N;
                if(op.size() == 2) return "(" + op[0]->fancy() + Type + sub(index) + op[1]->fancy() + ")";
                answer = L->f_arity[index].second + "(";
                for(auto& Term:op) answer += (string(*Term) + ",");
            }
        }
        return answer + ")";
    }
    friend void swap(term& a, term& b) noexcept{
        using std::swap;
        ASSERT(a.L != b.L, a.L, b.L, a, b);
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
        D_I_I;
        for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
            for(auto& str:Term->save_def()) answer.push_back(str);
            D_I_N;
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
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
                    for(auto& i:Term->free()) answer.insert(i);
                    D_I_N;
                }
                return answer;
            }
        }
        return {};
    }
    void valid() const{
        ASSERT(!L, *this, L);
        switch(type){
            case v:
            case d:
            case c:{
                ASSERT(!op.empty(), *this);
                return;
            }
            case f:{
                ASSERT(index >= L->f_arity.size(), L->f_arity.size(), *this);
                ASSERT(op.size() != L->f_arity[index].first, L->f_arity[index], *this);
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this);
                    Term->valid();
                    D_I_N;
                }
                return;
            }
            case i:{
                ASSERT(index >= L->iota_arity.size(), L->iota_arity.size(), *this);
                ASSERT(op.size() != L->iota_arity[index].first, L->iota_arity[index], *this);
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this);
                    Term->valid();
                    D_I_N;
                }
                return;
            }
            case g:{
                ASSERT(index >= L->f_custom.size(), L->f_custom.size(), *this);
                ASSERT(op.size() != L->f_custom[index].first, L->f_custom[index], *this);
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this);
                    Term->valid();
                    D_I_N;
                }
                return;
            }
        }
    }
    term(const term& T): L(T.L), type(T.type), index(T.index), op(copy_unique(T.op)){}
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
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this, v_index, T, new_op);
                    new_op.push_back(u_pt(Term->substitute(v_index, T)));
                    D_I_N;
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
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this, d_index, T, new_op);
                    new_op.push_back(u_pt(Term->substitute(d_index, T)));
                    D_I_N;
                }
                return new term(L, type, index, std::move(new_op));
            }
        }
        return nullptr;
    }
    void change_free(const ui& old, const ui& New){
        if(type == v && index == old) index = New;
        D_I_I;
        if(type == f || type == g || type == i) for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", *this, old, New);
            Term->change_free(old, New);
            D_I_N;
        }
    }
    ui unused1() const{// larger(not taking iota function into account)
        if(type == c || type == d) return 0;
        if(type == v) return 1 + index;
        ui answer = 0;
        D_I_I;
        for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", *this, answer);
            answer = max(answer, Term->unused1());
            D_I_N;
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
        ASSERT(index >= L->f_custom.size(), L->f_custom.size(), *this);
        string name = L->f_custom[index].second;
        auto it_prop = L->function_custom.find(name);
        ASSERT(it_prop == L->function_custom.end(), *this, name, L->function_custom);

        term* answer = new term(*it_prop->second.second.second);
        term* temp;
        for(ui i=0; i<op.size(); ++i){
            ASSERT(!op[i], i, *this, answer, temp, name, it_prop);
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
    D_I_I;
    for(const auto& Term:container){
        if(!Term) ASSERT(true, "nullptr operand", D_I, container, answer);
        answer.push_back(m_ut(*Term));
        D_I_N;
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
                    default: ASSERT(true, "index > 3", *this, temp);
                }
            }
            return !left->truth(temp);
        }
        ASSERT(temp.find(index) == temp.end(), temp, *this);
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
            ASSERT(!left, *this);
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
    prop(prop&& p) noexcept: index(p.index), left(std::move(p.left)), right(std::move(p.right)){}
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
    string print_safe() const{
        if(!left) return safe_dump("P" + sub(index));
        if(!right) return safe_dump("\u00AC" + string(*left));
        string symbol;
        switch(index){
            case 0: symbol = safe_dump("\u2228"); break;
            case 1: symbol = safe_dump("\u2227"); break;
            case 2: symbol = safe_dump("\u21D2"); break;
            case 3: symbol = safe_dump("\u21D4"); break;
            default: ASSERT(true, "index > 3", symbol, *this);
        }
        return "(" + safe_dump(string(*left)) + symbol + safe_dump(string(*right)) + ")";
    }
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
        ASSERT(left && index, *this);
        ASSERT(right && !left, *this);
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
            default: ASSERT(true, "index > 3 or index == 0", *this);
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
            ASSERT(!left, *this);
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
    formula(formula&& f) noexcept: L(f.L), quantifier(f.quantifier), op(std::move(f.op)),
    index(f.index), left(std::move(f.left)), right(std::move(f.right)){}
    formula& operator=(formula&& f) noexcept{
        ASSERT(L != f.L, L, f.L, *this, f);
        quantifier = f.quantifier;
        op = std::move(f.op);
        index = f.index;
        left = std::move(f.left);
        right = std::move(f.right);
        return *this;
    }
    formula(const s_pl L, vu_pt operands = {}, const ui& index = 0, bool q = false):L(L),
    quantifier(q), op(std::move(operands)), index(index), left(nullptr), right(nullptr){
        // cout << YELLOW << "check formula 1 " << *this << RESET << endl;
        // useless = getchar();
        ASSERT(!L, *L, *this);
        ASSERT(!q && index >= L->r_arity.size(), L->r_arity.size(), *this);
        ASSERT(!q && op.size() != L->r_arity[index].first, L->r_arity[index], *this);
        ASSERT(q && index >= L->r_custom.size(), L->r_custom.size(), *this);
        ASSERT(q && op.size() != L->r_custom[index].first, L->r_custom[index], *this);
        D_I_I;
        for(auto& Term:op) if(!Term) ASSERT(true, "nullptr operand", D_I, *this); else D_I_N;
        // cout << YELLOW << "check formula 2 " << *this << RESET << endl;
        // useless = getchar();
    }
    formula(const s_pl L, u_pf right1 = nullptr, const ui& index = 0, u_pf left1 = nullptr, bool q = false):
    L(L), quantifier(q), op(), index(index), left(std::move(left1)), right(std::move(right1)){
        ASSERT(!L, *L, *this);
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
            ASSERT(!op[i], i, *this, F);
            ASSERT(!F.op[i], i, *this, F);
            if(*op[i] != *F.op[i]) return false;
        }
        return true;
    }
    bool operator!=(const formula& F) const{ return !(*this == F);}
    string print_safe() const{
        if(!right){
            if(left){
                if(!quantifier) return "\u00AC" + safe_dump(string(*left));
                return "\u2203!v" + sub(index) + safe_dump(string(*left));
            }else{
                string answer = quantifier? "S": "R";
                answer += safe_dump(sub(index) + " ");
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
                    answer += safe_dump(string(*Term));
                    D_I_N;
                }
                return answer;
            }
        }
        if(!left){
            if(quantifier) return "\u2203v" + sub(index) + safe_dump(string(*right));
            return "\u2200v" + sub(index) + safe_dump(string(*right));
        }
        string symbol;
        switch(index){
            case 0: symbol = "\u2228"; break;
            case 1: symbol = "\u2227"; break;
            case 2: symbol = "\u21D2"; break;
            case 3: symbol = "\u21D4"; break;
            default: ASSERT(true, "index > 3", this, symbol);
        }
        return symbol + safe_dump(string(*left)) + safe_dump(string(*right));
    }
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
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
                    for(auto& str:Term->save_def()) answer.push_back(str);
                    D_I_N;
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
            default: ASSERT(true, "index > 3", this, answer);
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
                    ASSERT(!op[0] || !op[1], *this);
                    string symbol = "R";
                    if(quantifier) symbol = "S";
                    else if(index == 0) symbol = "=";
                    else if(index == 1) symbol = "∈";
                    // string symbol = index ? "R" + sub(index) : "=";
                    return "(" + op[0]->fancy() + symbol + op[1]->fancy() + ")";
                }
                string answer = quantifier ? "S" : "R";
                answer += (sub(index) + "(");
                D_I_I;
                for(auto& Term:op){
                    if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
                    answer += (string(*Term) + ",");
                    D_I_N;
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
        D_I_I;
        for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
            answer = max(answer, Term->unused1());
            D_I_N;
        }
        return answer;
    }

    friend void swap(formula& a, formula& b) noexcept{
        using std::swap;
        ASSERT(a.L != b.L, *a.L, *b.L, a, b);
        swap(a.quantifier, b.quantifier);
        swap(a.index, b.index);
        swap(a.left, b.left);
        swap(a.right, b.right);
        swap(a.op, b.op);
    }
    sui free() const{
        sui answer;
        D_I_I;
        for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", D_I, *this, answer);
            for(auto& i:Term->free()) answer.insert(i);
            D_I_N;
        }
        if(left) for(auto& i:left->free()) answer.insert(i);
        if(right) for(auto& i:right->free()) answer.insert(i);
        auto it_prop = answer.find(index);
        if(it_prop != answer.end()){
            if(left && !right && quantifier) answer.erase(it_prop);
            else if(!left && right) answer.erase(it_prop);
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
        ASSERT(!L, *L, *this);
        if(!op.empty()){
            ASSERT(left || right, *this, op);
            ASSERT(!quantifier && index >= L->r_arity.size(), L->r_arity.size(), *this);
            ASSERT(quantifier && index >= L->r_custom.size(), L->r_custom.size(), *this);
            ASSERT(!quantifier && op.size() != L->r_arity[index].first, L->r_arity[index], *this);
            ASSERT(quantifier && op.size() != L->r_custom[index].first, L->r_custom[index], *this);
            D_I_I;
            for(auto& Term:op){
                if(!Term) ASSERT(true, "nullptr operand", D_I, *this);
                D_I_N;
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
        if(!right){
            D_I_I;
            for(auto& Term:op){
                if(!Term) ASSERT(true, "nullptr operand", D_I, *this, old, New);
                D_I_N;
                Term->change_free(old, New);
            }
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
                if(!rank){// If New is free variable then making old to New will lose truth.
                    ASSERT(belongs_to(New, free()), *this, old, New, rank, free());
                    // Above block becomes automatically covered in the only caller function it_prop so it_prop can be removed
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
                    // If New is free variable then making old to New will lose truth.
                    ASSERT(belongs_to(New, free()), *this, old, New, rank, free());
                    // Above block becomes automatically covered in the only caller function it_prop so it_prop can be removed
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
        D_I_I;
        for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", D_I, *this, old, New);
            D_I_N;
            Term->change_free(old, New);
        }
        return false;
    }
    formula(const formula& F): L(F.L), quantifier(F.quantifier), op(copy_unique(F.op)), index(F.index){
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
        D_I_I;
        for(auto& Term:op){
            if(!Term) ASSERT(true, "nullptr operand", D_I, *this, old, T, new_op);
            D_I_N;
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
            ASSERT(change_bounded(x, curr), *this, temp, curr, x, bounded());
            ++curr;
        }
    }
    
    prop* form(u_mf_u_pp& f_to_p, u_mp_u_pf& p_to_f, ui& size) const{// must have exist removed
        ASSERT(!exist_removed(), *this, f_to_p, p_to_f, size);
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
        auto it_prop = f_to_p.find(this);
        if(it_prop != f_to_p.end()) return new prop(*it_prop->second);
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
            default: ASSERT(true, "index > 3 or index == 0", *this);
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
                ASSERT(right || F.right, *this, old, F);
                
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
            ASSERT(!op[i], i, *this, old, F);
            ASSERT(!F.op[i], i, *this, old, F);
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
            ASSERT(f2->change_free(index, y), *this, y, f2, rank);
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
    void remove_all_quantifiers(vui::iterator& it_prop, const vui::iterator& end){
        if(right && !left && quantifier){// remove ∃
            right->remove_all_quantifiers(it_prop, end);
            formula* f1 = new formula(L, nullptr, 0, std::move(right));
            formula* f2 = new formula(L, u_pf(f1), index);
            left = u_pf(f2);
            right = nullptr;
            quantifier = false;
            index = 0;
            return;
        }
        if(left && !right && quantifier){// remove ∃!
            ASSERT(it_prop == end, *this);
            ui y = *(it_prop++);
            left->remove_all_quantifiers(it_prop, end);
            formula* f1 = new formula(*left);// φ(x)
            formula* f2 = new formula(*left);// φ(x)
            ASSERT(f2->change_free(index, y), *this, y, f1, f2, it_prop);// φ(y)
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
        if(left) left->remove_all_quantifiers(it_prop, end);
        if(right) right->remove_all_quantifiers(it_prop, end);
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
            ASSERT(!op[i], i, *this, d_index, T);
            if(op[i]->type == d && op[i]->index == d_index){
                term* temp = new term(T);
                swap(*op[i], *temp);// check for errors
                delete temp;
            }
        }
    }
    void unfold_relation(){// CHECK ONCE
        if(!quantifier || left || right) return;// must be user-defined relation
        ASSERT(index >= L->r_custom.size(), L->r_custom.size(), *this);
        string name = L->r_custom[index].second;
        auto it_prop = L->relation_custom.find(name);
        ASSERT(it_prop == L->relation_custom.end(), *this, name, L->relation_custom);
        ASSERT(!it_prop->second.second.second, it_prop, *this, name);

        formula* F = new formula(*it_prop->second.second.second);
        ui curr = 0;
        sui temp = free();
        for(auto& i:F->bounded()){
            while(belongs_to(curr, temp)) ++curr;
            ASSERT(F->change_bounded(i, curr), i, curr, F, temp, name, it_prop, *this);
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
            ASSERT(!op[i], i, *this, rank, g_index);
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
        ASSERT(!*op_it, *this, make_iter(op, op_it), u, v);
        ASSERT((*op_it)->type != i, make_iter(op, op_it), u, v, this);
        ui iota_index = (*op_it)->index;
        ASSERT(L->iota_arity.size() <= iota_index, L->iota_arity.size(), make_iter(op, op_it), iota_index, this, u, v);
        ui n = L->iota_arity[iota_index].first;
        ASSERT((*op_it)->op.size() != n, n, make_iter(op, op_it), iota_index, this);
        string name = L->iota_arity[iota_index].second;
        auto iti = L->iota_map.find(name);
        ASSERT(iti == L->iota_map.end(), n, name, L->iota_map, make_iter(op, op_it), u, v, this);
        ASSERT(!iti->second.second.second, make_iter(L->iota_map, iti), n, name, make_iter(op, op_it), this, u, v);

        formula* temp = new formula(*iti->second.second.second);// ∃!x (Φ(x, d0, d1, d2, ... dn-1))
        ASSERT(!temp->is_unique(), temp, make_iter(L->iota_map, iti), n, name, make_iter(op, op_it), this, u, v);
        sui iota_var = temp->free();
        ASSERT(belongs_to(u, iota_var) || belongs_to(v, iota_var), "1", iota_var, u, v,
        temp, make_iter(L->iota_map, iti), n, name, make_iter(op, op_it), this);
        iota_var = temp->bounded();
        ASSERT(belongs_to(u, iota_var) || belongs_to(v, iota_var), "2", iota_var, u, v,
        temp, make_iter(L->iota_map, iti), n, name, make_iter(op, op_it), this);
        // x is temp->index;
        formula* Φ2 = new formula(*temp->left);// Φ(x, d0, d1, d2, ... dn-1)
        ASSERT(Φ2->change_free(temp->index, v), v, temp, Φ2, u, make_iter(L->iota_map, iti),
        n, name, make_iter(op, op_it), this);// Φ(v, d0, d1, d2, ... dn-1)
        formula* Φ1 = std::move(temp->left).get();// Φ(x, d0, d1, d2, ... dn-1)
        ASSERT(Φ1->change_free(temp->index, u), u, temp, Φ2, v, make_iter(L->iota_map, iti),
        n, name, make_iter(op, op_it), this);// Φ(u, d0, d1, d2, ... dn-1)
        delete temp;

        for(ui i=0; i<n; ++i){
            ASSERT(!(*op_it)->op[i], i, make_iter(op, op_it), this, u, v, n, name, Φ1, Φ2);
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
        ui answer = op.size();
        for(auto it_prop=op.begin(); it_prop!=op.end(); ++it_prop){
            if(!rank) return false;
            ASSERT(!*it_prop, make_iter(op, it_prop), rank, i_index, u, v, answer);
            if((*it_prop)->type == i && (*it_prop)->index == i_index){
                --rank;
                if(!rank){
                    unfold_iota(it_prop, u, v);
                    answer = (it_prop - op.begin());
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

#ifndef NDEBUG
string safe_dump(const term& t){ return t.print_safe();}
string safe_dump(const prop& p){ return p.print_safe();}
string safe_dump(const formula& f){ return f.print_safe();}
string safe_dump(const language& L){ return L.print_safe();}
#endif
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

void next(const vs& container, vsc_it& it_prop){
    const vsc_it& end = container.end();
    ASSERT(it_prop == end, make_iter(container, it_prop));
    ++it_prop;
    while(it_prop != end && (*it_prop == " " || *it_prop == "(" || *it_prop == ")" || *it_prop == ",")) ++it_prop;
}
pbui find_repeat_term(const s_pl& L, const vs& container, const vsc_it& it_prop){// {is formula, index}
    const vsc_it& end = container.end();
    ASSERT(it_prop == end, make_iter(container, it_prop), L);
    auto itf = L->function_map.find(*it_prop);
    auto itg = L->function_custom.find(*it_prop);
    auto iti = L->iota_map.find(*it_prop);
    auto itt = L->term_map.find(*it_prop);
    if(itf == L->function_map.end()){
        if(itg == L->function_custom.end()){
            if(iti == L->iota_map.end()){
                if(itt == L->term_map.end()){
                    // cerr << RED << "find_repeat_term unknown symbol " << *it_prop << RESET << endl;
                    return {true, 0};// for signalling that find_repeat_formula() should be used instead
                }else return {false, 0};
            }else return {false, iti->second.second.first};
        }else return {false, itg->second.second.first};
    }
    return {false, itf->second};
}
void term_end(const s_pl& L, const vs& container, vsc_it& it_prop){// will stop just before next term or at end
    const vsc_it& end = container.end();
    while(it_prop != end && (*it_prop == " " || *it_prop == "(" || *it_prop == ")" || *it_prop == ",")) ++it_prop;
    ASSERT(it_prop == end, make_iter(container, it_prop), L);
    pbui repeat = find_repeat_term(L, container, it_prop);// time can be traded for space
    ASSERT(repeat.first, repeat, make_iter(container, it_prop), L);// must be a term
    for(ui i=0; i<repeat.second; ++i){
        ++it_prop;
        term_end(L, container, it_prop);
    }
    next(container, it_prop);
    if(it_prop == end) return;
    repeat = find_repeat_term(L, container, it_prop);
    while(!repeat.first && repeat.second == 2){
        ++it_prop;
        term_end(L, container, it_prop);
        next(container, it_prop);
        if(it_prop == end) return;
        repeat = find_repeat_term(L, container, it_prop);
    }
    --it_prop;
}
pbui find_repeat_formula(const s_pl& L, const vs& container, const vsc_it& it_prop){// {is term, index}
    // false for term, true for formula
    const vsc_it& end = container.end();
    ASSERT(it_prop == end, make_iter(container, it_prop), L);
    auto itr = L->relation_map.find(*it_prop);
    auto its = L->relation_custom.find(*it_prop);
    auto itf = L->formula_map.find(*it_prop);
    if(itr == L->relation_map.end()){
        if(its == L->relation_custom.end()){
            if(itf == L->formula_map.end()){
                if(*it_prop == "¬") return {true, 1};
                if(*it_prop == "=" || *it_prop == "∈") return {false, 2};
                if(*it_prop == "∧" || *it_prop == "∨" || *it_prop == "⇒" || *it_prop == "⇔") return {true, 2};
                if(*it_prop == "∀" || *it_prop == "∃" || *it_prop == "∃!") return {true, 3};// a variable followed by formula
                //// cerr << RED << "find_repeat_formula unknown symbol " << *it_prop << RESET << endl;
                return {true, 0};// for signalling that find_repeat_term() should be used instead
            }else return {false, 0};//// false or true does no matter
        }else return {false, its->second.second.first};
    }
    return {false, itr->second};
}
void formula_end(const s_pl& L, const vs& container, vsc_it it_prop){// will stop just before next formula or at end
    const vs::const_iterator& end = container.end();
    while(it_prop != end && (*it_prop == " " || *it_prop == "(" || *it_prop == ")" || *it_prop == ",")) ++it_prop;
    ASSERT(it_prop == end, make_iter(container, it_prop), L);
    pbui repeat = find_repeat_formula(L, container, it_prop);
    if(repeat.first){
        if(!repeat.second){
            term_end(L, container, it_prop);
            next(container, it_prop);
            ASSERT(it_prop == end, "1", repeat, make_iter(container, it_prop), L);
            auto temp = find_repeat_formula(L, container, it_prop);
            ASSERT(temp != make_pair(false, 2), temp, make_iter(container, it_prop), repeat);
            ++it_prop;
            term_end(L, container, it_prop);
        }else if(repeat.second == 3){
            next(container, it_prop);
            ASSERT(it_prop == end, "2", repeat, make_iter(container, it_prop), L);
            auto itt = L->term_map.find(*it_prop);
            ASSERT(itt == L->term_map.end(), make_iter(container, it_prop), repeat, L->term_map);
            ASSERT(!itt->second.second, make_iter(L->term_map, itt), make_iter(container, it_prop), repeat);
            ASSERT(itt->second.second->type != v, make_iter(L->term_map, itt), make_iter(container, it_prop), repeat);
            ++it_prop;
            formula_end(L, container, it_prop);
        }else for(ui i=0; i<repeat.second; ++i){
            ++it_prop;
            formula_end(L, container, it_prop);
        }
    }else{
        for(ui i=0; i<repeat.second; ++i){
            ++it_prop;
            term_end(L, container, it_prop);
        }
    }
    next(container, it_prop);
    if(it_prop == end) return;
    repeat = find_repeat_formula(L, container, it_prop);
    while(repeat.first || repeat.second == 2){
        ++it_prop;
        formula_end(L, container, it_prop);
        next(container, it_prop);
        if(it_prop == end) return;
        repeat = find_repeat_formula(L, container, it_prop);
    }
    --it_prop;
}
string change_bounded(const s_pl& L, const string& Original, const string& old, const string& New, ui rank){
    vs seq = raw_tokenize(Original);
    vs::iterator start = seq.begin();// initialisation avoids runtime error(UB) which may happen in ASSERT macro
    for(auto it_prop=seq.begin(); it_prop!=seq.end(); ++it_prop){// find
        if(*it_prop == "∀"){
            ++it_prop;
            while(it_prop!=seq.end() && (*it_prop == " " || *it_prop == "(" || *it_prop == ")" || *it_prop == ",")) ++it_prop;
            ASSERT(it_prop == seq.end(), make_iter(seq, start), rank, New, old, Original, L);
            if(*it_prop == old){
                --rank;
                if(rank) continue;
                start = it_prop;
                *it_prop = New;
                break;
            }
        }
    }
    auto last = start;
    // auto end = seq.end();
    formula_end(L, seq, last);
    ++last;

    for(auto it_prop=start; it_prop!=last; ++it_prop){
        if(*it_prop == "∀"){
            ++it_prop;
            while(it_prop<last && (*it_prop == " " || *it_prop == "(" || *it_prop == ")" || *it_prop == ",")) ++it_prop;
            ASSERT(it_prop == last, make_iter(seq, last), make_iter(seq, start), rank, New, old, Original, L);
            ASSERT(*it_prop == old, make_iter(seq, last), make_iter(seq, start), rank, New, old, Original, L, make_iter(seq, it_prop));
        }
        if(*it_prop == old) *it_prop = New;
    }

    string answer;
    for(auto& word:seq) answer += word;
    return answer;
}
string remove_exist(const s_pl& L, const string& user_def, ui rank){
    vs tokenization = raw_tokenize(user_def);
    vs::const_iterator last = tokenization.begin();
    string answer;
    for(auto it_prop=tokenization.begin(); it_prop!=tokenization.end(); ++it_prop){
        if(!rank && it_prop == last) answer += ")";
        if(*it_prop == "∃"){
            --rank;
            if(rank){
                answer += "∃";
                continue;
            }
            answer += "¬∀";
            ++it_prop;
            while(*it_prop == " "){
                answer += *it_prop;
                ++it_prop;
            }
            answer += *it_prop;
            answer += " ¬(";
            last = it_prop;
            next(tokenization, last);
            formula_end(L, tokenization, it_prop);
            while(*last == " " || *last == "(" || *last == ")" || *last == ",") --last;
            ++last;
        }else answer += *it_prop;
    }
    return answer;
}
string remove_unique(const s_pl& L, const string& user_def, ui rank, const string& y){
    string φ_x, φ_y, x, answer;
    vs tok = raw_tokenize(user_def);
    bool φ_reached = false;
    auto tok_s = tok.begin();
    vs::iterator answer_begin;
    // ui x_index;
    for(; tok_s!=tok.end(); ++tok_s){
        if(φ_reached){
            if(*tok_s == " " || *tok_s == "(" || *tok_s == ")" || *tok_s == ",") continue;
            auto itt = L->term_map.find(*tok_s);
            ASSERT(itt == L->term_map.end(), make_iter(tok, tok_s), L->term_map, answer_begin, x,
                φ_reached, y, rank, user_def);
            x = itt->first;
            ASSERT(!itt->second.second, "x = itt->first", x, L->term_map,
                answer_begin, φ_reached, make_iter(tok, tok_s), y, rank, user_def);
            ASSERT(itt->second.second->type != v, "x = itt->first", x, L->term_map, answer_begin,
                φ_reached, make_iter(tok, tok_s), y, rank, user_def);
            // x_index = itt->second.second->index;
            ++tok_s;
            break;
        }
        if(*tok_s != "∃!") continue;
        --rank;
        if(rank) continue;
        φ_reached = true;
        answer_begin = tok_s;
    }
    ASSERT(rank, rank, L->term_map, answer_begin, x, φ_reached, make_iter(tok, tok_s), y, user_def);

    auto last = tok_s;
    formula_end(L, tok, last);
    ++last;
    for(auto it_prop=tok_s; it_prop!=last; ++it_prop) φ_x += *it_prop;
    φ_y = substitute_user(φ_x, x, y);
    for(auto it_prop=tok.begin(); it_prop!=answer_begin; ++it_prop) answer += *it_prop;// ((¬∀x ¬(φ_x)) ∧ ∀x∀y((φ_x) ∧ (φ_y) ⇒ x=y))
    answer += "((¬∀" + x + " ¬(" + φ_x + ")) ∧ ∀" + x + "∀" + y;
    answer += "((" + φ_x + ") ∧ (" + φ_y + ") ⇒ " + x + "=" + y + "))";
    for(auto it_prop=last; it_prop!=tok.end(); ++it_prop) answer += *it_prop;
    return answer;
}
pbui find_arity(const s_pl& L, const vs& container, const vsc_it& it_prop){// {is_term, arity}
    const vsc_it& end = container.end();
    ASSERT(it_prop == end, make_iter(container, it_prop), L);
    auto itf = L->function_map.find(*it_prop);
    auto itg = L->function_custom.find(*it_prop);
    auto iti = L->iota_map.find(*it_prop);
    auto itT = L->term_map.find(*it_prop);
    auto itr = L->relation_map.find(*it_prop);
    auto its = L->relation_custom.find(*it_prop);
    auto itF = L->formula_map.find(*it_prop);
    if(itf == L->function_map.end()){
        if(itg == L->function_custom.end()){
            if(iti == L->iota_map.end()){
                if(itT == L->term_map.end()){
                    if(itr == L->relation_map.end()){
                        if(its == L->relation_custom.end()){
                            if(itF == L->formula_map.end()){
                                if(*it_prop == "¬") return {false, 1};
                                if(*it_prop == "=" || *it_prop == "∈") return {false, 2};
                                if(*it_prop == "∧" || *it_prop == "∨" || *it_prop == "⇒" || *it_prop == "⇔") return {false, 2};
                                if(*it_prop == "∀" || *it_prop == "∃" || *it_prop == "∃!") return {false, 3};
                                ASSERT(true, "unknown symbol", make_iter(container, it_prop), make_iter(L->function_map, itf),
                                    make_iter(L->function_custom, itg), make_iter(L->iota_map, iti),
                                    make_iter(L->term_map, itT), make_iter(L->relation_map, itr), 
                                    make_iter(L->relation_custom, its), make_iter(L->formula_map, itF), L);
                            }else return {false, 0};
                        }else return {false, its->second.second.first};
                    }else return {false, itr->second};
                }else return {true, 0};
            }else return {true, iti->second.second.first};
        }else return {true, itg->second.second.first};
    }
    return {true, itf->second};
}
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
            ASSERT(curr + 1 >= end, curr, end, start, size, seq[curr], seq, L);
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
            ASSERT(curr == end, curr, start, size, seq[curr], seq, L);
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){// binary functions
        if(*seq[curr].first == "(") ++count;
        if(*seq[curr].first == ")"){
            ASSERT(!count, count, curr, end, start, size, seq[curr], seq, L);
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
            ASSERT(curr >= end, curr, curr1, count, end, start, size, seq[curr], seq, L);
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
            ASSERT(!count, count, curr, end, start, size, seq[curr], seq, L);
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
            ASSERT(curr >= end, count, curr, end, curr1, start, size, seq[curr], seq, L);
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
            ASSERT(!count, count, curr, end, start, size, seq[curr], seq, L);
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        if(*seq[curr].first == "\u2228" || *seq[curr].first == "\u2227"
        || *seq[curr].first == "\u21D2" || *seq[curr].first == "\u21D4"){
            ui curr1 = curr - 1;
            ASSERT(curr >= end, count, curr, end, start, size, seq[curr], seq, L);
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
vvsc_it iterator_list(const s_pl& L, vs& tok){
    vpvsc_itb seq;
    for(auto it_prop=tok.begin(); it_prop!=tok.end(); ++it_prop)
        if(*it_prop != " " && *it_prop != ",") seq.push_back({it_prop, false});
    // auto answer2 = tok.end();    
    ui curr = 0;
    polish_iterator(L, seq, 0, seq.size(), curr);
    vvsc_it answer1;
    for(auto& [pos, visited]:seq) answer1.push_back(pos);
    return answer1;
}
const vvsc_itc_it find_iterator(const vvsc_it& List, const string& symbol_to_find, ui& rank){
    for(auto it_prop=List.begin(); it_prop!=List.end(); ++it_prop){
        if(**it_prop == symbol_to_find){
            if(rank) --rank;
            if(!rank) return it_prop;
        }
    }
    ASSERT(true, "symbol not found", symbol_to_find, rank, List);
    return List.begin();
}
string full_term(const s_pl& L, const vs& container, vsc_it& it_prop){
    const vsc_it& end = container.end();
    while(it_prop != end && (*it_prop == " " || *it_prop == "(" || *it_prop == ")" || *it_prop == ",")) ++it_prop;
    ASSERT(it_prop == end || *it_prop == "¬" || *it_prop == "∀" || *it_prop == "∃" || *it_prop == "∃!", make_iter(container, it_prop), L);
    ASSERT(L->relation_map.count(*it_prop) || L->relation_custom.count(*it_prop) || L->formula_map.count(*it_prop),
        make_iter(container, it_prop), L->relation_map, L->relation_custom, L->formula_map, L);
    auto start = it_prop;
    term_end(L, container, it_prop);
    while(it_prop != start && (*it_prop == " " || *it_prop == "(" || *it_prop == ")" || *it_prop == ",")) --it_prop;
    ++it_prop;
    string answer;
    for(auto it2=start; it2!=it_prop; ++it2) answer += *it2;
    return answer;
}
vs find_operands(const s_pl& L, vvsc_itc_it List_it, const ui& arity, const vvsc_it& List, const vs& seq){
    const vvsc_itc_it& List_end = List.end();
    vs answer;
    ASSERT(List_it == List_end, "1", arity, answer, L);
    ++List_it;// Originally it_prop was pointing to the function itself
    for(ui i=0; i<arity; ++i){
        ASSERT(List_it == List_end, "2", arity, answer, L);
        vsc_it seq_it = *List_it;
        answer.push_back(full_term(L, seq, seq_it));
        ++List_it;
    }
    return answer;
}
pcvsc_itcvsc_it term_gap(const s_pl& L, vvsc_itc_it List_it, const ui& arity, const vvsc_it& List, const vs& seq){
    const vsc_it& seq_end = seq.end();
    const vvsc_itc_it& List_end = List.end();
    vsc_it seq_s;
    vsc_it seq_e;
    ASSERT(List_it == List_end, arity, L);
    if(arity != 2) seq_s = *(List_it++);
    else seq_s = *(++List_it);
    for(ui i=0; i<arity; ++i){
        ASSERT(List_it == List_end, make_iter(seq, seq_s), arity, L);
        ++List_it;
    }
    --List_it;
    seq_e = *List_it;
    term_end(L, seq, seq_e);
    if(seq_e == seq_end) --seq_e;
    while(seq_e > seq_s && (*seq_e == " " || *seq_e == "(" || *seq_e == ")" || *seq_e == ",")) --seq_e;
    ASSERT(seq_e <= seq_s, make_iter(seq, seq_s), make_iter(seq, seq_e), make_iter(List, List_it), arity, L);
    ++seq_e;
    return {seq_s, seq_e};
}
string remove_function(const s_pl& L, const string& user_def, ui rank, const msppsspuiu_pt::iterator& itg){
    // First we search the starting iterator of the user-defined function which we want to remove in user_def
    string answer, function_name = itg->first;
    string function_user_def = itg->second.first.first;
    //* string function_save_def = itg->second.first.second;
    //* ui function_index = itg->second.second.first
    //* function_term = itg->second.second.second
    ASSERT(itg->second.second.first >= L->f_custom.size(), L->f_custom.size(), *itg, user_def, rank, L);
    ui f_arity = L->f_custom[itg->second.second.first].first;
    vs tok = raw_tokenize(user_def);
    vvsc_it List = iterator_list(L, tok);
    const vvsc_itc_it List_f_pos = find_iterator(List, function_name, rank);
    ASSERT(rank, rank, make_iter(List, List_f_pos), tok, f_arity, *itg, user_def, L);
    // Then we find all the strings of the operands of that user-defined function
    vs operands = find_operands(L, List_f_pos, f_arity, List, tok);
    ASSERT(operands.size() != f_arity, operands, f_arity, rank, make_iter(List, List_f_pos), tok, *itg, user_def);
    // Then we find the starting and ending iterator of the whole user-defined term
    auto temp1 = term_gap(L, List_f_pos, f_arity, List, tok);
    const vsc_it& tok_s = temp1.first;
    const vsc_it& tok_e = temp1.second;
    // Then we get the definition of the user-defined function and substitute all dummy variables with operands
    for(ui i=0; i<f_arity; ++i)
        function_user_def = substitute_user(function_user_def, "d" + to_string(i), "(" + operands[i] + ")");
    // Then we insert the newly formed string in place of the whole user-defined term
    for(auto it_prop=tok.begin(); it_prop!=tok_s; ++it_prop) answer += *it_prop;
    if(f_arity != 2) answer += function_user_def;
    else answer += "(" + function_user_def + ")";
    for(auto it_prop=tok_e; it_prop!=tok.end(); ++it_prop) answer += *it_prop;
    return answer;
}
string remove_relation(const s_pl& L, const string& user_def, ui rank, const msppsspuiu_pf::iterator& its){
    // First we search the starting iterator of the user-defined relation which we want to remove in user_def
    // cout << YELLOW << user_def << endl;
    string answer, relation_name = its->first;
    string relation_user_def = its->second.first.first;
    //* string relation_save_def = its->second.first.second;
    //* ui relation_index = its->second.second.first
    //* relation_term = its->second.second.second
    ASSERT(its->second.second.first >= L->r_custom.size(), L->r_custom.size(), *its, rank, user_def, L);
    ui r_arity = L->r_custom[its->second.second.first].first;
    vs tok = raw_tokenize(user_def);
    vvsc_it List = iterator_list(L, tok);
    const vvsc_itc_it List_r_pos = find_iterator(List, relation_name, rank);
    ASSERT(rank, rank, make_iter(List, List_r_pos), tok, r_arity, *its, user_def, L);
    // Then we find all the strings of the operands of that user-defined relation
    vs operands = find_operands(L, List_r_pos, r_arity, List, tok);
    ASSERT(operands.size() != r_arity, operands, r_arity, rank, make_iter(List, List_r_pos), tok, *its, user_def);
    // Then we find the starting and ending iterator of the whole user-defined term
    auto temp1 = term_gap(L, List_r_pos, r_arity, List, tok);
    const vsc_it& tok_s = temp1.first;
    const vsc_it& tok_e = temp1.second;
    ////cout << *tok_s << " and " << *tok_e << endl;
    ////for(auto& str:tok) cout << str << " ";
    // Then we get the definition of the user-defined relation and substitute all dummy variables with operands
    for(ui i=0; i<r_arity; ++i)
        relation_user_def = substitute_user(relation_user_def, "d" + to_string(i), "(" + operands[i] + ")");
    // Then we insert the newly formed string in place of the whole user-defined term
    //* cout << answer << endl;
    for(auto it_prop=tok.begin(); it_prop!=tok_s; ++it_prop) answer += *it_prop;
    //* cout << answer << endl;
    if(r_arity != 2) answer += relation_user_def;
    else answer += "(" + relation_user_def + ")";
    //* cout  << answer << endl;
    for(auto it_prop=tok_e; it_prop!=tok.end(); ++it_prop) answer += *it_prop;
    //* cout << answer << endl << RESET;
    return answer; 
}
string remove_iota(const s_pl& L, const string& user_def, ui& rank, const msppsspuiu_pf::iterator& iti,
    const string& u, const string& v, const ui& term_pos){// We have to convert Ψ(g(y1, y2, ... yn), z1, z2, ...zm)
// into ∃u (Φ(u, y1, y2, ... yn) ∧ ∀v (Φ(v, y1, y2, ... yn) ⇒ v=u) ∧ Ψ(u, z1, z2, ... zm))
// using ∃!x Φ(x, d0, d1, ... dn-1)

// From iti, we will get the iota function name(g) and index as well as formula defintion(∃!x Φ(x, d0, d1, ... dn-1))
    string iota_name = iti->first;
    string iota_user_def = iti->second.first.first;
    ASSERT(iti->second.second.first >= L->iota_arity.size(), L->iota_arity.size(), *iti, rank, user_def, u, v, term_pos, L);
// From iota index, we will get iota function arity (n)(excluding the scoped variable)
    ui n = L->iota_arity[iti->second.second.first].first;
// Then we will tokenize user_def and find its (List)
    vs tok = raw_tokenize(user_def);
    vvsc_it List = iterator_list(L, tok);
// Then we will find the starting iterator(List_i_pos) of the iota function g in the List
    const vvsc_itc_it List_i_pos = find_iterator(List, iota_name, rank);
    ASSERT(rank, rank, make_iter(List, List_i_pos), tok, n, *iti, user_def, u, v, term_pos, L);
// Then we will iterate backward from List_i_pos in the List till we get the starting iterator(start2) of relation Ψ
// by checking with relation_map, relation_custom, = and ∈
    vvsc_itc_it List_temp = List_i_pos;
    msuic_it itr;
    msppsspuiu_pfc_it its;
    while(List_temp != List.begin()){
        itr = L->relation_map.find(**List_temp);
        its = L->relation_custom.find(**List_temp);
        if(**List_temp == "=" || **List_temp == "∈" || itr != L->relation_map.end() || its != L->relation_custom.end())
            break;
        else --List_temp;
    }
    ASSERT(**List_temp != "=" && **List_temp != "∈" && itr == L->relation_map.end() && its == L->relation_custom.end(),
        make_iter(List, List_temp), make_iter(List, List_i_pos), rank, tok, n, *iti, user_def, u, v, term_pos, L);
    const vvsc_itc_it List_Ψ_pos = List_temp;
// We will find arity of Ψ(m+1) by checking from relation_map and relation_custom
    ui m = 1;
    if(itr != L->relation_map.end()){
        ui Ψ_index = itr->second;
        ASSERT(Ψ_index >= L->r_arity.size(), make_iter(L->relation_map, itr), "Ψ_index = itr->second",
            L->r_arity.size(), make_iter(List, List_temp), make_iter(L->relation_custom, its),
            make_iter(List, List_i_pos), rank, tok, n, *iti, user_def, u, v, term_pos, L);
        ASSERT(!L->r_arity[Ψ_index].first, L->r_arity[Ψ_index], make_iter(L->relation_map, itr),
            "Ψ_index = itr->second", make_iter(List, List_temp), make_iter(L->relation_custom, its),
            make_iter(List, List_i_pos), rank, tok, n, *iti, user_def, u, v, term_pos, L);
        m = L->r_arity[Ψ_index].first - 1;
    }
    if(its != L->relation_custom.end()){
        ui Ψ_index = its->second.second.first;
        ASSERT(Ψ_index >= L->r_custom.size(), make_iter(L->relation_custom, its), "Ψ_index = its->second.second.first",
        L->r_custom.size(), make_iter(List, List_temp), make_iter(L->relation_map, itr), make_iter(List, List_i_pos),
        rank, tok, n, *iti, user_def, u, v, term_pos, L);
        ASSERT(!L->r_custom[Ψ_index].first, L->r_custom[Ψ_index], make_iter(L->relation_custom, its),
            "Ψ_index = its->second.second.first", make_iter(List, List_temp), make_iter(L->relation_map, itr),
            make_iter(List, List_i_pos), rank, tok, n, *iti, user_def, u, v, term_pos, L);
        m = L->r_custom[Ψ_index].first - 1;
    }
// Now we find the strings of all (operands) of g
    vs operands = find_operands(L, List_i_pos, n, List, tok);
    ASSERT(operands.size() != n, n, operands, make_iter(List, List_i_pos), tok,
        make_iter(L->relation_map, itr), make_iter(L->relation_custom, its), m, make_iter(List, List_temp),
        rank, *iti, user_def, u, v, term_pos, L);
// Now we find the starting iterator(tok_s1) and ending iterator(tok_e1) of the whole iota term
    auto temp1 = term_gap(L, List_i_pos, n, List, tok);
    const vsc_it& tok_s1 = temp1.first;
    const vsc_it& tok_e1 = temp1.second;
// Now we use formula_gap to get starting(tok_s2) and ending(tok_e2) tok iterators of the whole Ψ formula
    auto temp3 = term_gap(L, List_Ψ_pos, m+1, List, tok);
    const vsc_it& tok_s2 = temp3.first;
    const vsc_it& tok_e2 = temp3.second;
// Now we find the strings of all (operands2) of Ψ and except the one at position (term_pos) because it_prop is iota term
    vs operands2 = find_operands(L, List_Ψ_pos, m+1, List, tok);
    ASSERT(operands2.size() != m+1, m+1, operands2, make_iter(tok, tok_s1), make_iter(tok, tok_e1), make_iter(tok, tok_s2),
        make_iter(tok, tok_e2), n, operands, make_iter(List, List_i_pos), make_iter(L->relation_map, itr),
        make_iter(L->relation_custom, its), make_iter(List, List_temp), rank, *iti, user_def, u, v, term_pos, L);
    ASSERT(term_pos >= m+1, m+1, term_pos, make_iter(tok, tok_s1), make_iter(tok, tok_e1), make_iter(tok, tok_s2),
        make_iter(tok, tok_e2), n, operands, make_iter(List, List_i_pos), operands2, make_iter(L->relation_map, itr),
        make_iter(L->relation_custom, its), make_iter(List, List_temp), rank, *iti, user_def, u, v, L);
    operands2.erase(operands2.begin() + term_pos);
// Then remove "∃!x " from iota formula definition and substitute x with u
    vs tok2 = raw_tokenize(iota_user_def);
    auto tok2_s = tok2.begin();
    while(tok2_s != tok2.end() && !find_arity(L, tok2, tok2_s).first) ++tok2_s;
    ASSERT(tok2_s == tok2.end(), tok2, operands2, make_iter(tok, tok_s1), make_iter(tok, tok_e1), make_iter(tok, tok_s2),
        make_iter(tok, tok_e2), operands, m, make_iter(L->relation_map, itr), make_iter(L->relation_custom, its),
        make_iter(List, List_temp));
    const string x = *tok2_s;
    ++tok2_s;
    while(tok2_s != tok2.end() && *tok2_s == " ") ++tok2_s;
    string Φ_u;
    while(tok2_s != tok2.end()){
        Φ_u += *tok2_s;
        ++tok2_s;
    }
    tok2.clear();
    Φ_u = substitute_user(Φ_u, x, u);
// Then we replace d_i-1 with y_i(operands) for i=1 to n in iota formula definition to get Φ(u, y1, y2, ... yn)
    for(ui i=0; i<n; ++i) Φ_u = substitute_user(Φ_u, "d" + to_string(i), "(" + operands[i] + ")");
// Then create a copy of above formed definition and substitute u with v Φ(v, y1, y2, ... yn)
    string Φ_v = substitute_user(Φ_u, u, v);//CHECK FOR ERROR
// Then we get the string from tok_s2 to tok_e2 and substitute the portion of tok_s1 to end with u to get Ψ(u, z1, z2, ... zm)
    string Ψ;
    ASSERT(tok_s1 <= tok_s2, make_iter(tok, tok_s1), make_iter(tok, tok_s2), make_iter(tok, tok_e1),
        make_iter(tok, tok_e2), Φ_v, Φ_u, make_iter(tok2, tok2_s), x, operands2, operands, m,
        make_iter(L->relation_map, itr), make_iter(L->relation_custom, its), make_iter(List, List_temp), 
        make_iter(List, List_i_pos), n, *iti, u, v, user_def, term_pos, rank, L);
    for(auto it_prop=tok_s2; it_prop!=tok_s1; ++it_prop) Ψ += *it_prop;
    Ψ += u;
    ASSERT(tok_e2 <= tok_e1, make_iter(tok, tok_e1), make_iter(tok, tok_e2), make_iter(tok, tok_s1),
        make_iter(tok, tok_s2), Ψ, Φ_v, Φ_u, make_iter(tok2, tok2_s), x, operands2, operands, m,
        make_iter(L->relation_map, itr), make_iter(L->relation_custom, its), make_iter(List, List_temp), 
        make_iter(List, List_i_pos), n, *iti, u, v, user_def, term_pos, rank, L);
    for(auto it_prop=tok_e1; it_prop!=tok_e2; ++it_prop) Ψ += *it_prop;
// Finally we join to form the whole string.
    return "∃" + u + " (" + Φ_u + " ∧ ∀" + v + " (" + Φ_v + " ⇒ " + v + "=" + u + ") ∧ " + Ψ + ")";
}
string remove_brackets(string input){
    vs tok = raw_tokenize(input);
    if(tok.size() < 2) return input;
    string answer;
    for(auto it_prop=tok.begin(); it_prop!=tok.end() - 2; ++it_prop){
        if(*it_prop == "("){
            auto it2 = it_prop + 2;
            if(*it2 == ")"){
                ++it_prop;
                answer += *it_prop;
                ++it_prop;
            }else answer += *it_prop;
        }else answer += *it_prop;
    }
    answer += *(tok.end() - 2);
    answer += *(tok.end() - 1);

    input = answer;
    answer.clear();
    tok = raw_tokenize(input);
    ui last, progress = 0;
    vui to_remove;
    for(ui i=0; i<tok.size(); ++i){
        if(tok[i] == "("){
            last = i;
            if(!i || tok[i-1] != "(") progress = 1;
            else progress = 2;
        }
        if(tok[i] == ")"){
            if(progress == 2) ++progress;
            else if(progress == 3){
                if(!i){
                    exit(1);
                }
                if(tok[i-1] == ")"){
                    to_remove.push_back(last);
                    to_remove.push_back(i);
                }
                progress = 0;
            }else progress = 0;
        }
    }
    if(to_remove.empty()) return input;
    input.clear();
    for(ui i=0; i<to_remove[0]; ++i) answer += tok[i];
    for(ui j=1; j<to_remove.size(); ++j) for(ui i=to_remove[j-1]+1; i<to_remove[j]; ++i) answer += tok[i];
    for(ui i=to_remove.back()+1; i<tok.size(); ++i) answer += tok[i];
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
            ASSERT(curr == end, curr, make_iter(L->function_map, itf), make_iter(L->function_custom, itg),
                make_iter(L->iota_map, iti), start, size, seq, L);
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){// binary function(predefined, user-defined and iota)
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            ASSERT(!count, count, curr, end, start, size, seq, L);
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
            ASSERT(curr >= end, curr, end, curr1, seq[curr1], make_iter(L->function_map, itf),
                make_iter(L->function_custom, itg), make_iter(L->iota_map, iti), count, start, size, seq, L);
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
            ASSERT(curr == end, curr, size, start, seq, L);
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){// binary connectives
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            ASSERT(!count, count, curr, end, size, start, seq, L);
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        if(seq[curr].first == "\u2228" || seq[curr].first == "\u2227"
        || seq[curr].first == "\u21D2" || seq[curr].first == "\u21D4"){
            ui curr1 = curr - 1;
            ASSERT(curr >= end, curr, end, curr1, count, size, start, seq, L);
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
            ASSERT(curr + 1 >= end, end, curr, start, size, seq, L);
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
            ASSERT(curr == end, curr, make_iter(L->function_map, itf), make_iter(L->function_custom, itg),
                make_iter(L->iota_map, iti), size, start, seq, L);
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    ui count = 0;
    while(curr < end){// binary functions
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            ASSERT(!count, count, end, curr, size, start, seq, L);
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
            ASSERT(curr >= end, end, curr1, make_iter(L->function_map, itf), make_iter(L->function_custom, itg),
                make_iter(L->iota_map, iti), count, curr, size, start, seq, L);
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
            ASSERT(curr == end, make_iter(L->relation_map, itr), make_iter(L->relation_custom, its),
                count, curr, size, start, seq, L);
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){// binary relations(separately treating = and ∈)
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            ASSERT(!count, count, curr, size, start, seq, L);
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
            ASSERT(curr >= end, make_iter(L->relation_map, itr), make_iter(L->relation_custom, its),
                count, end, curr, size, start, seq, L);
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
            ASSERT(curr == end, count, curr, size, start, seq, L);
            seq[curr].second = true;
        }else ++curr;
    }

    curr = start;
    count = 0;
    while(curr < end){// binary connectives(∨, ∧, ⇒, ⇔)
        if(seq[curr].first == "(") ++count;
        if(seq[curr].first == ")"){
            ASSERT(!count, count, curr, size, start, seq, L);
            --count;
        }
        if(count){
            ++curr;
            continue;
        }
        if(seq[curr].first == "\u2228" || seq[curr].first == "\u2227"
        || seq[curr].first == "\u21D2" || seq[curr].first == "\u21D4"){
            ui curr1 = curr - 1;
            ASSERT(curr >= end, count, end, curr, size, start, seq, L);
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
    ASSERT(curr >= size, size, curr, seq, L);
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
        default: ASSERT(true, "unknown symbol in term", seq[curr], size, curr, seq, L);
    }
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    if(type == v || type == c || type == d) return new term(L, type, index);
    // cout << YELLOW << seq[curr] << " " << index << " " << L->f_arity.size() << endl << RESET;
    ASSERT(type == f && index >= L->f_arity.size(), index, L->f_arity.size(), size, curr, seq, L);
    ASSERT(type == g && index >= L->f_custom.size(), index, L->f_custom.size(), size, curr, seq, L);
    ASSERT(type == i && index >= L->iota_arity.size(), index, L->iota_arity.size(), size, curr, seq, L);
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
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl << RESET;
    return {seq1, answer};
}
prop* parse_p(const s_pl& L, const vs& seq, ui& curr, const ui& size){// may contain prop names
    ASSERT(curr >= size, size, curr, seq, L);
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
    ASSERT(seq[curr][0] != 'p', "unknown symbol in prop", seq[curr], size, curr, seq, L);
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
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl << RESET;
    return {seq1, answer};
}
formula* parse_f(const s_pl& L, const vs& seq, ui& curr, const ui& size){// may contain quantifier, connectives, formula and term names
    ASSERT(curr >= size, size, curr, seq, L);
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
        ASSERT(curr >= seq.size(), seq.size(), curr, curr1, quantifier, size, seq, L);
        auto it_prop = L->term_map.find(seq[curr]);
        if(it_prop != L->term_map.end()){
            ASSERT(!it_prop->second.second, make_iter(L->term_map, it_prop), curr1, quantifier, size, curr, seq, L);
            ASSERT(it_prop->second.second->type != v, make_iter(L->term_map, it_prop), curr1, quantifier, size, curr, seq);
            index = it_prop->second.second->index;
        }else{
            ASSERT(seq[curr][0] != 'v', "unknown symbol in formula", seq[curr], index,
                make_iter(L->term_map, it_prop), curr1, quantifier, size, curr, seq, L);
            index = to_num(seq[curr].substr(1));
        }
        ++curr;
        formula* next = parse_f(L, seq, curr, size);
        if(seq[curr1] != "\u2203!") return new formula(L, u_pf(next), index, nullptr, quantifier);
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
    ASSERT(seq[curr][0] != 'R' && seq[curr][0] != 'S', "unknown symbol in formula", seq[curr], size, curr, seq, L);
    bool quantifier = (seq[curr][0] == 'S');
    ui index = to_num(seq[curr].substr(1));
    ++curr;
    ASSERT(!quantifier && index >= L->r_arity.size(), quantifier, index, L->r_arity.size(), size, curr, seq, L);
    ASSERT(quantifier && index >= L->r_custom.size(), quantifier, index, L->r_custom.size(), size, curr, seq, L);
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
    formula* result = new formula(L, std::move(op), index, true);// S(user-defined relation)
    assert(result != nullptr);
    return result;
}
pvsf_ parse_f2(const s_pl& L, const string& str){// may contain brackets, quantifiers, 
    // connectives, function names, term names, relation names, formula names
    vs seq = tokenize(str);
    remove_polish_formula(L, seq);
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
    formula* answer = parse_f(L, seq1, curr, seq1.size());
    ASSERT(!answer, "parse_f(L, seq1, curr, seq1.size()) returned nullptr", curr, seq1, seq, str, L);
    if(curr != seq1.size()) cerr << RED << "Warning! unnecessarily long string" << endl << RESET;
    return {seq1, answer};
}
void expand_prop_def(const s_pl& L, const vs& seq, vs& answer){// may contain brackets, connectives and prop names
    for(auto& word:seq){
        auto it_prop = L->prop_map.find(word);
        if(it_prop == L->prop_map.end()){
            answer.emplace_back(it_prop->second.first.second);
            continue;
        }
        expand_prop_def(L, tokenize(it_prop->second.first.second), answer);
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
    ASSERT(L->term_map.find(name) == L->term_map.end(), name, L->term_map, L);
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
    ASSERT(L->prop_map.find(name) == L->prop_map.end(), name, L->prop_map, L);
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
    ASSERT(L->formula_map.find(name) == L->formula_map.end(), name, L->formula_map, L);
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
    ASSERT(L->proven_map.find(name) == L->proven_map.end(), name, L->proven_map, L);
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
    ASSERT(New.empty(), New, old, L);
    ASSERT(New[0] == ' ', New, old, L);
    ASSERT(!L->valid_name(New), New, L->term_map, old, L);
    ASSERT(L->term_map.find(old) == L->term_map.end(), old, L->term_map, New, L);
    ASSERT(L->term_map.count(New), New, L->term_map, old, L);
    L->term_map.emplace(New, std::move(L->term_map.at(old)));
    L->term_map.erase(old);
    // auto it_prop = L->term_map.find(old);
    // L->term_map.insert({New, std::move(it_prop->second)});
    // L->term_map.erase(it_prop);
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
    ASSERT(New.empty(), New, old, L);
    ASSERT(New[0] == ' ', New, old, L);
    ASSERT(!L->valid_name(New), New, L->prop_map, old, L);
    ASSERT(L->prop_map.find(old) == L->prop_map.end(), old, L->prop_map, New, L);
    ASSERT(L->prop_map.count(New), New, L->prop_map, old, L);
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
    ASSERT(New.empty(), New, old, L);
    ASSERT(New[0] == ' ', New, old, L);
    ASSERT(!L->valid_name(New), New, L->formula_map, old, L);
    ASSERT(L->formula_map.find(old) == L->formula_map.end(), old, L->formula_map, New, L);
    ASSERT(L->formula_map.count(New), New, L->formula_map, old, L);
    L->formula_map.emplace(New, std::move(L->formula_map.at(old)));
    L->formula_map.erase(old);
    // auto it_prop = L->formula_map.find(old);
    // L->formula_map.insert({New, std::move(it_prop->second)});
    // L->formula_map.erase(it_prop);
    coutf.close();
    coutf.open("formulae.txt");
    show_formula(L, &coutf, nullptr);
    coutH << "rf " << old << " " << New << endl;
}
void new_var(s_pl L, ofstream& coutt, ofstream& coutH){// new
    string new_name;
    if(guide) cout << "Enter the new variable's name ";
    cin >> new_name;
    ASSERT(new_name.empty(), new_name, L);
    ASSERT(new_name[0] == ' ', new_name, L);
    ASSERT(!L->valid_name(new_name), new_name, L->term_map, L);
    ASSERT(L->term_map.count(new_name), new_name, L->term_map, L);
    if(guide) cout << "assigned index: " << L->var_count << endl;
    term* T = new term(L, v, L->var_count);
    L->term_map.emplace(new_name, make_pair(make_pair(new_name, "v" + to_string(L->var_count)), u_pt(T)));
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
    ASSERT(new_name.empty(), new_name, L);
    ASSERT(new_name[0] == ' ', new_name, L);
    ASSERT(!L->valid_name(new_name), new_name, L->term_map, L);
    ASSERT(L->term_map.count(new_name), new_name, L->term_map, L);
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
    L->term_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pt(T)));
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void create_prop(s_pl L, ofstream& coutp, ofstream& coutH){
    string new_name, user_def;
    if(guide) cout << "Enter new prop's name ";
    cin >> new_name;
    ASSERT(new_name.empty(), new_name, L);
    ASSERT(new_name[0] == ' ', new_name, L);
    ASSERT(!L->valid_name(new_name), new_name, L->prop_map, L);
    ASSERT(L->prop_map.count(new_name), new_name, L->prop_map, L);
    if(guide) cout << "Enter new prop's definition ";
    getline(cin, user_def);// useless
    getline(cin, user_def);
    coutH << "cp " << new_name << " " << user_def << endl;
    auto Pair = parse_p2(L, user_def);
    prop* P = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->prop_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pp(P)));
    coutp << new_name << ": " << user_def << " : " << *P << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void create_formula(s_pl L, ofstream& coutf, ofstream& coutH){
    string new_name, user_def;
    if(guide) cout << "Enter new formula's name ";
    cin >> new_name;
    ASSERT(new_name.empty(), new_name, L);
    ASSERT(new_name[0] == ' ', new_name, L);
    ASSERT(!L->valid_name(new_name), new_name, L->formula_map, L);
    ASSERT(L->formula_map.count(new_name), new_name, L->formula_map, L);
    if(guide) cout << "Enter new formula's definition ";
    getline(cin, user_def);// useless
    getline(cin, user_def);
    coutH << "cf " << new_name << " " << user_def << endl;
    auto Pair = parse_f2(L, user_def);
    formula* F = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->formula_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pf(F)));
    coutf << new_name << ": " << user_def << " : " << *F << endl;
    coutf.close();
    coutf.open("formulae.txt", ios::app);
}
void create_term_full(s_pl L, ofstream& coutt, ofstream& coutH){// ctf
    string new_name, user_def_old, user_def_new;
    if(guide) cout << "Enter new term's name ";
    cin >> new_name;
    ASSERT(new_name.empty(), new_name, L);
    ASSERT(new_name[0] == ' ', new_name, L);
    ASSERT(!L->valid_name(new_name), new_name, L->term_map, L);
    ASSERT(L->term_map.count(new_name), new_name, L->term_map, L);
    if(guide) cout << "Enter new term's defintion ";
    getline(cin, user_def_old);// useless
    getline(cin, user_def_old);
    coutH << "ct " << new_name << " " << user_def_old << endl;
    for(auto& str:raw_tokenize(user_def_old)){
        auto it_prop = L->term_map.find(str);
        if(it_prop == L->term_map.end()) user_def_new += str;
        else user_def_new += it_prop->second.first.first;
    }

    auto Pair = parse_t2(L, user_def_new);
    term* T = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    coutt << new_name << ": " << user_def_new << " : " << *T << endl;
    L->term_map.emplace(new_name, make_pair(make_pair(user_def_new, save_def), u_pt(T)));
    coutt.close();
    coutt.open("terms.txt", ios::app);
}
void create_prop_full(s_pl L, ofstream& coutp, ofstream& coutH){
    string new_name, user_def_old, user_def_new;
    if(guide) cout << "Enter new prop's name ";
    cin >> new_name;
    ASSERT(new_name.empty(), new_name, L);
    ASSERT(new_name[0] == ' ', new_name, L);
    ASSERT(!L->valid_name(new_name), new_name, L->prop_map, L);
    ASSERT(L->prop_map.count(new_name), new_name, L->prop_map, L);
    if(guide) cout << "Enter new prop's definition ";
    getline(cin, user_def_old);// useless
    getline(cin, user_def_old);
    coutH << "cp " << new_name << " " << user_def_old << endl;
    for(auto& str:raw_tokenize(user_def_old)){
        auto it_prop = L->prop_map.find(str);
        if(it_prop == L->prop_map.end()) user_def_new += str;
        else user_def_new += it_prop->second.first.first;
    }

    auto Pair = parse_p2(L, user_def_new);
    prop* P = Pair.second;
    vs& seq1 = Pair.first;
    string save_def = join(seq1);
    L->prop_map.emplace(new_name, make_pair(make_pair(user_def_new, save_def), u_pp(P)));
    coutp << new_name << ": " << user_def_new << " : " << *P << endl;
    coutp.close();
    coutp.open("props.txt", ios::app);
}
void create_formula_full(s_pl L, ofstream& coutf, ofstream& coutH){
    string new_name, user_def_old, user_def_new;
    if(guide) cout << "Enter new formula's name ";
    cin >> new_name;
    ASSERT(new_name.empty(), new_name, L);
    ASSERT(new_name[0] == ' ', new_name, L);
    ASSERT(!L->valid_name(new_name), new_name, L->formula_map, L);
    ASSERT(L->formula_map.count(new_name), new_name, L->formula_map, L);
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
    L->formula_map.emplace(new_name, make_pair(make_pair(user_def_new, save_def), u_pf(F)));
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
    ASSERT(new_name.empty(), new_name, new_term, original_term, var, L);
    ASSERT(new_name[0] == ' ', new_name, new_term, original_term, var, L);
    ASSERT(!L->valid_name(new_name), new_name, new_term, original_term, var, L);
    auto it1 = L->term_map.find(var);
    ASSERT(it1 == L->term_map.end(), make_iter(L->term_map, it1), new_name, new_term, original_term, var, L);
    ASSERT(!it1->second.second, make_iter(L->term_map, it1), new_name, new_term, original_term, var, L);
    ASSERT(it1->second.second->type != v, make_iter(L->term_map, it1), new_name, new_term, original_term, var, L);
    ui index = it1->second.second->index;
    it1 = L->term_map.find(original_term);
    ASSERT(it1 == L->term_map.end(), index, make_iter(L->term_map, it1), new_name, new_term, original_term, var, L);
    ASSERT(!it1->second.second, index, make_iter(L->term_map, it1), new_name, new_term, original_term, var, L);
    auto it2 = L->term_map.find(new_term);
    ASSERT(it2 == L->term_map.end(), make_iter(L->term_map, it2), index,
        make_iter(L->term_map, it1), new_name, new_term, original_term, var, L);
    ASSERT(!it2->second.second, make_iter(L->term_map, it2), index,
        make_iter(L->term_map, it1), new_name, new_term, original_term, var, L);

    for(auto& str:raw_tokenize(it1->second.first.first)){
        if(str == var) user_def += new_term;
        else user_def += str;
    }
    term* answer = it1->second.second->substitute(index, *it2->second.second);
    // string user_def = "substitute v" + sub(index) + " in " + original_term + " by " + new_term;
    string save_def = substitute_save(it1->second.first.second, var, new_term);
    L->term_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pt(answer)));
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
    ASSERT(new_name.empty(), new_name, new_prop, original_prop, var, L);
    ASSERT(new_name[0] == ' ', new_name, new_prop, original_prop, var, L);
    ASSERT(!L->valid_name(new_name), new_name, new_prop, original_prop, var, L);
    auto it1 = L->prop_map.find(var);
    ASSERT(it1 == L->prop_map.end(), make_iter(L->prop_map, it1), new_name, new_prop, original_prop, var, L);
    ASSERT(!it1->second.second, make_iter(L->prop_map, it1), new_name, new_prop, original_prop, var, L);
    ASSERT(it1->second.second->left || it1->second.second->right,
        make_iter(L->prop_map, it1), new_name, new_prop, original_prop, var, L);
    ui index = it1->second.second->index;
    it1 = L->prop_map.find(original_prop);
    ASSERT(it1 == L->prop_map.end(), index, make_iter(L->prop_map, it1), new_name, new_prop, original_prop, var, L);
    ASSERT(!it1->second.second, index, make_iter(L->prop_map, it1), new_name, new_prop, original_prop, var, L);
    auto it2 = L->prop_map.find(new_prop);
    ASSERT(it2 == L->prop_map.end(), make_iter(L->prop_map, it2), index,
        make_iter(L->prop_map, it1), new_name, new_prop, original_prop, var, L);
    ASSERT(!it2->second.second, make_iter(L->prop_map, it2), index,
        make_iter(L->prop_map, it1), new_name, new_prop, original_prop, var, L);
    
    for(auto& str:raw_tokenize(it1->second.first.first)){
        if(str == var) user_def += new_prop;
        else user_def += str;
    }
    prop* answer = it1->second.second->substitute(index, *it2->second.second);
    // user_def = "substitute p" + sub(index) + " in " + original_prop + " by " + new_prop;
    string save_def = substitute_save(it1->second.first.second, var, new_prop);
    L->prop_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pp(answer)));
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
    ASSERT(new_name.empty(), new_name, new_term, original_formula, var, L);
    ASSERT(new_name[0] == ' ', new_name, new_term, original_formula, var, L);
    ASSERT(!L->valid_name(new_name), new_name, new_term, original_formula, var, L);
    auto it0 = L->term_map.find(var);
    ASSERT(it0 == L->term_map.end(), make_iter(L->term_map, it0), new_name, new_term, original_formula, var, L);
    ASSERT(!it0->second.second, make_iter(L->term_map, it0), new_name, new_term, original_formula, var, L);
    ASSERT(it0->second.second->type != v, make_iter(L->term_map, it0), new_name, new_term, original_formula, var, L);
    ui index = it0->second.second->index;
    auto it1 = L->formula_map.find(var);
    ASSERT(it1 == L->formula_map.end(), make_iter(L->formula_map, it1), new_name, new_term, original_formula, var, L);
    ASSERT(!it1->second.second, make_iter(L->formula_map, it1), new_name, new_term, original_formula, var, L);
    auto it2 = L->term_map.find(new_term);
    ASSERT(it2 == L->term_map.end(), make_iter(L->term_map, it2), index,
        make_iter(L->formula_map, it1), new_name, new_term, original_formula, var, L);
    ASSERT(!it2->second.second, make_iter(L->term_map, it2), index,
        make_iter(L->formula_map, it1), new_name, new_term, original_formula, var, L);
    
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
    L->formula_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pf(answer)));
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
    ASSERT(new_name.empty(), new_name, prop_name, L);
    ASSERT(new_name[0] == ' ', new_name, prop_name, L);
    ASSERT(!L->valid_name(new_name), new_name, prop_name, L);
    auto it_prop = L->prop_map.find(prop_name);
    ASSERT(it_prop == L->prop_map.end(), L->prop_map, new_name, prop_name, L);
    vs prop_save, save_def_join;
    expand_prop_def(L, tokenize(it_prop->second.first.second), prop_save);
    sui indices = it_prop->second.second->free();
    // cout << YELLOW;
    // for(auto& word:prop_save) cout << word << " ";
    // cout << endl << RESET;
    muis p_to_f_save;
    muis p_to_f_user;
    for(auto& i:indices){
        cout << "P" << sub(i) << ": ";// will be printed even if guide == false
        // if(guide) cout << "Enter the formula's name which is to be substituted for propositional  variable " << i << " ";
        cin >> formula_name;
        coutH << formula_name << " ";
        auto itf = L->formula_map.find(formula_name);
        ASSERT(itf == L->formula_map.end(), formula_name, L->formula_map, i, indices, p_to_f_save,
            p_to_f_user, prop_save, make_iter(L->prop_map, it_prop), prop_name, new_name, L);
        p_to_f_save[i] = itf->second.first.second;
        p_to_f_user[i] = itf->second.first.first;
    }
    
    // prop_save.clear();
    // function_name = "";
    for(auto& word:prop_save){
        if(word[0] == 'p'){
            ui index = to_num(word.substr(1));
            ASSERT(!belongs_to(index, indices), formula_name, L->formula_map, index, indices, p_to_f_save,
                p_to_f_user, prop_save, make_iter(L->prop_map, it_prop), save_def_join, prop_name, new_name, L);
            // function_name += p_to_f_save[index];
            save_def_join.push_back(p_to_f_save[index]);
        }else save_def_join.push_back(word); //function_name += word;
        // function_name += " ";
    }

    for(auto& str:raw_tokenize(it_prop->second.first.first)){
        if(str[0] == 'p'){
            ui index = to_num(str.substr(1));
            ASSERT(!belongs_to(index, indices), formula_name, L->formula_map, index, indices, p_to_f_save, user_def,
                p_to_f_user, prop_save, make_iter(L->prop_map, it_prop), save_def_join, prop_name, new_name, L);
            user_def += "(" + p_to_f_user[index] + ")";
        }else user_def += str;
    }
    
    coutH << endl;
    ui curr = 0;
    formula* F = parse_f(L, save_def_join, curr, save_def_join.size());
    // string user_def = "created from " + prop_name;
    L->formula_map.emplace(new_name, make_pair(make_pair(user_def, join(save_def_join)), u_pf(F)));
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
    ASSERT(itf == L->formula_map.end(), axiom_name, formula_name, L->formula_map, L);
    auto ita = L->axioms.find(axiom_name);
    ASSERT(ita == L->axioms.end(), axiom_name, L->axioms, make_iter(L->formula_map, itf), formula_name, L);
    
    auto temp = new formula(*itf->second.second);
    pbui answer = ita->second(*temp);
    ASSERT(!answer.first, answer, temp, axiom_name, make_iter(L->axioms, ita),
        make_iter(L->formula_map, itf), formula_name, L);
    L->proven_map.emplace(formula_name, make_pair(itf->second.first, u_pf(temp)));
    coutP << formula_name << ":" << itf->second.first.first << " : " << *temp << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void inference_rule(s_pl L, ofstream& coutP, ofstream& coutH){// ir
    string rule_name, str, conc;
    if(guide) cout << "Enter the name of inference rule ";
    cin >> rule_name;
    auto itf = L->inference_rules.find(rule_name);
    ASSERT(itf == L->inference_rules.end(), rule_name, L->inference_rules, L);
    if(guide) cout << "Enter the name of all the premises separated by space; and then the formula's name to be proven ";
    getline(cin, str);// name of all premises, name of conclusion
    coutH << "ir " << rule_name << " " << str << endl;
    vs seq = split_string_by_space(str);
    ASSERT(seq.empty(), str, rule_name, make_iter(L->inference_rules, itf));
    conc = seq.back();
    seq.pop_back();
    for(auto& word:seq) ASSERT(!L->proven_map.count(word), word,
        L->proven_map, seq, conc, str, rule_name, make_iter(L->inference_rules, itf));
    ASSERT(L->proven_map.count(conc), L->proven_map, conc, seq, str, rule_name, make_iter(L->inference_rules, itf));
    auto itc = L->formula_map.find(conc);
    ASSERT(itc == L->formula_map.end(), conc, L->formula_map, seq, str, rule_name, make_iter(L->inference_rules, itf));
    u_sf_ prem;
    for(auto& word:seq) prem.insert(L->proven_map.at(word).second.get());
    pbui answer = itf->second(prem, *itc->second.second);
    ASSERT(!answer.first, answer, prem, conc, make_iter(L->formula_map, itc),
        seq, str, rule_name, make_iter(L->inference_rules, itf));
    u_pf temp = m_uf(*itc->second.second);
    L->proven_map.emplace(conc, make_pair(itc->second.first, std::move(temp)));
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
    ASSERT(!temp.size(), temp, function_def, dummy_term_name, L);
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
    ASSERT(itt == L->term_map.end(), dummy_term_name, L->term_map, new_name, mappings, function_def, temp);
    ASSERT(!L->valid_name(new_name), new_name, dummy_term_name, make_iter(L->term_map, itt), mappings, function_def, temp);
    for(auto itm=mappings.begin(); itm!=mappings.end(); ++itm){
        auto it1 = L->term_map.find(itm->first);
        ASSERT(it1 == L->term_map.end(), new_name, dummy_term_name,
            make_iter(L->term_map, itt), make_iter(mappings, itm), function_def, temp);
        ASSERT(!it1->second.second, make_iter(L->term_map, it1), new_name, dummy_term_name,
            make_iter(L->term_map, itt), make_iter(mappings, itm), function_def, temp);
        ASSERT(it1->second.second->type != v, make_iter(L->term_map, it1), new_name, dummy_term_name,
            make_iter(L->term_map, itt), make_iter(mappings, itm), function_def, temp);
    }
    ASSERT(!itt->second.second, new_name, dummy_term_name, make_iter(L->term_map, itt), mappings, function_def, temp);
    for(auto& i:itt->second.second->free()){
        ASSERT(!mappings.count(to_string(i)), new_name, dummy_term_name, make_iter(L->term_map, itt),
            itt->second.second->free(), i, mappings, function_def, temp);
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
    L->function_custom.emplace(new_name, make_pair(make_pair(
        user_def, join(save_def_join)), make_pair(L->f_custom.size(), u_pt(T))));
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
    ASSERT(!temp.size(), temp, relation_def, dummy_formula_name, L);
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
    ASSERT(itf == L->formula_map.end(), dummy_formula_name, L->formula_map, new_name, mappings, relation_def, temp);
    ASSERT(!L->valid_name(new_name), new_name, dummy_formula_name,
        make_iter(L->formula_map, itf), mappings, relation_def, temp);
    sui free_indices, bounded_indices = itf->second.second->bounded();
    for(auto itm=mappings.begin(); itm!=mappings.end(); ++itm){
        auto itt = L->term_map.find(itm->first);
        ASSERT(itt == L->term_map.end(), new_name, dummy_formula_name, bounded_indices, free_indices,
            make_iter(L->formula_map, itf), make_iter(mappings, itm), L->term_map, relation_def, temp);
        ASSERT(!itt->second.second, make_iter(L->term_map, itt), new_name, dummy_formula_name,
            bounded_indices, free_indices, make_iter(L->formula_map, itf), make_iter(mappings, itm), relation_def, temp);
        ASSERT(itt->second.second->type != v, make_iter(L->term_map, itt), new_name, dummy_formula_name,
            bounded_indices, free_indices, make_iter(L->formula_map, itf), make_iter(mappings, itm), relation_def, temp);
        ASSERT(belongs_to(itt->second.second->index, bounded_indices), make_iter(L->term_map, itt),
            bounded_indices, free_indices, new_name, dummy_formula_name,
            make_iter(L->formula_map, itf), make_iter(mappings, itm), relation_def);
        free_indices.insert(itt->second.second->index);
    }

    for(auto& i:itf->second.second->free()){
        ASSERT(!belongs_to(i, free_indices), i, free_indices, itf->second.second->free(),
            make_iter(L->formula_map, itf), bounded_indices, mappings, new_name, dummy_formula_name, relation_def);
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
    L->relation_custom.emplace(new_name, make_pair(make_pair(
        user_def, join(save_def_join)), make_pair(L->r_custom.size(), u_pf(F))));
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
    ASSERT(!temp.size(), temp, function_def, dummy_formula_name, L);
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
    ASSERT(itf == L->formula_map.end(), dummy_formula_name, L->formula_map, new_name, mappings, function_def, temp);
    ASSERT(!L->valid_name(new_name), new_name, dummy_formula_name,
        make_iter(L->formula_map, itf), mappings, function_def, temp);
    
    sui bounded_indices = itf->second.second->bounded();
    for(auto itm=mappings.begin(); itm!=mappings.end(); ++itm){
        auto itt = L->term_map.find(itm->first);
        ASSERT(itt == L->term_map.end(), new_name, dummy_formula_name, bounded_indices,
            make_iter(L->formula_map, itf), make_iter(mappings, itm), L->term_map, function_def, temp);
        ASSERT(!itt->second.second, make_iter(L->term_map, itt), new_name, dummy_formula_name,
            bounded_indices, make_iter(L->formula_map, itf), make_iter(mappings, itm), function_def, temp);
        ASSERT(itt->second.second->type != v, make_iter(L->term_map, itt), new_name, dummy_formula_name,
            bounded_indices, make_iter(L->formula_map, itf), make_iter(mappings, itm), function_def, temp);
        ASSERT(belongs_to(itt->second.second->index, bounded_indices), make_iter(L->term_map, itt), bounded_indices,
            new_name, dummy_formula_name, make_iter(L->formula_map, itf), make_iter(mappings, itm), function_def);
    }
    ASSERT(!itf->second.second->is_unique(), make_iter(L->formula_map, itf),
        bounded_indices, new_name, dummy_formula_name, function_def);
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
    L->iota_map.emplace(new_name, make_pair(make_pair(
        user_def, join(save_def_join)), make_pair(L->iota_arity.size(), u_pf(F))));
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
    ASSERT(itf == L->formula_map.end(), formula_name, old_var, new_var, new_name, rank, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(ito == L->term_map.end(), formula_name, old_var, new_var, new_name, rank, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(itn == L->term_map.end(), formula_name, old_var, new_var, new_name, rank, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(!itf->second.second, formula_name, old_var, new_var, new_name, rank, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(!ito->second.second, formula_name, old_var, new_var, new_name, rank, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(!itn->second.second, formula_name, old_var, new_var, new_name, rank, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    formula* F1 = new formula(*itf->second.second);
    formula* F2 = new formula(*F1);
    const term& T1 = *ito->second.second;
    const term& T2 = *itn->second.second;

    ASSERT(T1.type != v || T2.type != v, T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    string user_def = change_bounded(L, itf->second.first.first, ito->second.first.first, itn->second.first.first, rank);
    F2->change_bounded(T1.index, T2.index, rank);
    ASSERT(rank, T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn), user_def);
    ASSERT(new_name.empty(), T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn), user_def);
    ASSERT(new_name[0] == ' ', T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn), user_def);
    ASSERT(belongs_to(T2.index, F1->bounded()), T1, T2, F1, F1->bounded(), F2, formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn), user_def);
    // below part avoid nested scoping
    ASSERT(belongs_to(T2.index, F1->free()), T1, T2, F1, F1->free(), F2, formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn), user_def);
    ASSERT(!L->valid_name(new_name), T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn), user_def);

    F1 = new formula(L, u_pf(F2), 3, u_pf(F1));
    ASSERT(belongs_to(T1.index, F2->free()), T1, T2, F1, F2, F2->free(), formula_name, old_var, new_var, new_name,
        rank, make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn), user_def);
    // string user_def = "changed bounded " + old_var + " in " + formula_name + " to " + new_var;
    string save_def = join(F1->save_def());
    L->proven_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pf(F1)));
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
    ASSERT(itf == L->formula_map.end(), formula_name, old_var, new_var, new_name, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(ito == L->term_map.end(), formula_name, old_var, new_var, new_name, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(itn == L->term_map.end(), formula_name, old_var, new_var, new_name, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(!itf->second.second, formula_name, old_var, new_var, new_name, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(!ito->second.second, formula_name, old_var, new_var, new_name, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(!itn->second.second, formula_name, old_var, new_var, new_name, make_iter(L->formula_map, itf),
        make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    formula* F1 = new formula(*itf->second.second);
    formula* F2 = new formula(*F1);
    const term& T1 = *ito->second.second;
    const term& T2 = *itn->second.second;
    ASSERT(T1.type != v || T2.type != v, T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(new_name.empty(), T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(new_name[0] == ' ', T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(belongs_to(T2.index, F1->bounded()), T1, T2, F1, F1->bounded(), F2, formula_name, old_var, new_var, new_name,
        make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    // below part avoid nested scoping
    ASSERT(belongs_to(T2.index, F1->free()), T1, T2, F1, F1->free(), F2, formula_name, old_var, new_var, new_name,
        make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    ASSERT(!L->valid_name(new_name), T1, T2, F1, F2, formula_name, old_var, new_var, new_name,
        make_iter(L->formula_map, itf), make_iter(L->term_map, ito), make_iter(L->term_map, itn));
    
    F1 = new formula(L, u_pf(F2), 3, u_pf(F1));
    string user_def = substitute_user(itf->second.first.first, ito->second.first.first, itn->second.first.first);
    string save_def = join(F1->save_def());
    // if(belongs_to(T2.index, F2->bounded())) user_def = F1->fancy();
    L->proven_map.emplace(new_name, make_pair(make_pair(user_def, save_def), u_pf(F1)));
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
    ASSERT(new_name.empty(), new_name, symbol_name, formula_name, ranks, rank_seq);
    ASSERT(new_name[0] == ' ', new_name, symbol_name, formula_name, ranks, rank_seq);
    ASSERT(!L->valid_name(new_name), new_name, symbol_name, formula_name, ranks, rank_seq);
    auto it1 = L->formula_map.find(formula_name);
    ASSERT(it1 == L->formula_map.end(), new_name, L->formula_map, symbol_name, formula_name, ranks, rank_seq);
    auto it2 = L->function_custom.find(symbol_name);
    auto it3 = L->relation_custom.find(symbol_name);
    auto it4 = L->iota_map.find(symbol_name);
    string user_def = it1->second.first.first;
    const formula& F = *it1->second.second;
    formula* F2 = new formula(F);
    formula* F3 = new formula(F);
    if(symbol_name == "∃") for(auto& rank:rank_seq){
        user_def = remove_exist(L, user_def, rank);
        F3->remove_exist(rank);
    }
    else if(symbol_name == "∃!") for(auto& rank:rank_seq){
        string new_var;
        if(guide) cout << "Enter the new variable name which will be formed on unfolding ∃! ";
        cin >> new_var;
        coutH << new_var << " ";
        auto itt = L->term_map.find(new_var);
        ASSERT(itt == L->term_map.end(), symbol_name, formula_name, new_name, ranks, rank_seq, rank,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var, L->term_map);
        ASSERT(!itt->second.second, symbol_name, formula_name, new_name, ranks, rank_seq, rank,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var, make_iter(L->term_map, itt));
        ASSERT(itt->second.second->type != v, symbol_name, formula_name, new_name, ranks, rank_seq, rank,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var, make_iter(L->term_map, itt));
        ui new_index = itt->second.second->index;
        ASSERT(belongs_to(new_index, F3->free()) || belongs_to(new_index, F3->bounded()), symbol_name, formula_name,
            new_name, ranks, rank_seq, make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), rank,
            make_iter(L->relation_custom, it3), make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var,
            make_iter(L->term_map, itt), new_index, F3->free(), F3->bounded());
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
        ASSERT(it5 == L->term_map.end(), symbol_name, formula_name, new_name, ranks, rank_seq, rank,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var1, new_var2, L->term_map);
        ASSERT(!it5->second.second, symbol_name, formula_name, new_name, ranks, rank_seq, rank,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var1, new_var2, make_iter(L->term_map, it5));
        ASSERT(it5->second.second->type != v, symbol_name, formula_name, new_name, ranks, rank_seq, rank,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var1, new_var2, make_iter(L->term_map, it5));
        ui u = it5->second.second->index;
        auto it6 = L->term_map.find(new_var2);
        ASSERT(it6 == L->term_map.end(), symbol_name, formula_name, new_name, ranks, rank_seq, rank,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var1, new_var2, make_iter(L->term_map, it5), u);
        ASSERT(!it6->second.second, symbol_name, formula_name, new_name, ranks, rank_seq, make_iter(L->term_map, it6),
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var1, new_var2, make_iter(L->term_map, it5), rank, u);
        ASSERT(it6->second.second->type != v, symbol_name, formula_name, new_name, rank_seq, make_iter(L->term_map, it6),
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3), ranks,
            make_iter(L->iota_map, it4), user_def, F, F2, F3, new_var1, new_var2, make_iter(L->term_map, it5), rank, u);
        ui v = it6->second.second->index;
        sui F3_var = F3->free();
        ASSERT(belongs_to(u, F3_var) || belongs_to(v, F3_var), symbol_name, formula_name, new_name, rank_seq,
            make_iter(L->term_map, it6), make_iter(L->formula_map, it1), make_iter(L->function_custom, it2),
            make_iter(L->relation_custom, it3), ranks, make_iter(L->iota_map, it4), user_def, F, F2, F3,
            new_var1, new_var2, make_iter(L->term_map, it5), rank, u, v, F3_var);
        F3_var = F3->bounded();
        ASSERT(belongs_to(v, F3_var) || belongs_to(v, F3_var), symbol_name, formula_name, new_name, rank_seq,
            make_iter(L->term_map, it6), make_iter(L->formula_map, it1), make_iter(L->function_custom, it2),
            make_iter(L->relation_custom, it3), ranks, make_iter(L->iota_map, it4), user_def, F, F2, F3,
            new_var1, new_var2, make_iter(L->term_map, it5), rank, u, v, F3_var);
        ui term_pos = F3->remove_iota(rank, it4->second.second.first, u, v);
        user_def = remove_iota(L, user_def, rank, it4, new_var1, new_var2, term_pos);
    }
    // else if(symbol_name == "all") for(auto& rank:rank_seq) F3->remove_all_quantifiers();
    // above was removed because its user_def will be very complicated
    else{
        ASSERT(true, "unknown symbol to unfold", symbol_name, formula_name, new_name, ranks, rank_seq,
            make_iter(L->formula_map, it1), make_iter(L->function_custom, it2), make_iter(L->relation_custom, it3),
            make_iter(L->iota_map, it4), user_def, F, F2, F3);
    }
    if((symbol_name == "∃!" || it4 != L->iota_map.end()) && !rank_seq.empty()) coutH << endl;

    F2 = new formula(L, u_pf(F3), 3, u_pf(F2));// folded ⇔ unfolded
    // cout << YELLOW << it1->second.first.first << endl;
    // cout << user_def << endl << RESET;
    user_def = "(" + it1->second.first.first + ") ⇔ (" + user_def + ")";
    user_def = remove_brackets(user_def);
    // string user_def = ranks + " unfold " + symbol_name + " " + it1->second.first.first;
    L->proven_map.emplace(new_name, make_pair(make_pair(user_def, join(F2->save_def())), u_pf(F2)));
    coutP << new_name << ": " << L->proven_map.at(new_name).first.first << " : " << *F2 << endl;
    coutP.close();
    coutP.open("proven.txt", ios::app);
}
void save(s_pl L, ofstream& couts, ofstream& coutH){// save
    coutH << "save" << endl;
    couts << L->var_count << endl;
    ss_ keys;
    if(L->function_custom.size() != L->f_custom.size()) cerr << RED << "save 1" << RESET << endl;
    for(auto it_prop=L->f_custom.begin(); it_prop!=L->f_custom.end(); ++it_prop) keys.insert(it_prop->second);
    for(auto it_prop=L->function_custom.begin(); it_prop!=L->function_custom.end(); ++it_prop){
        auto it2 = keys.find(it_prop->first);
        if(it2 == keys.end()) cerr << RED << "save 2" << RESET << endl;
        else keys.erase(it2);
    }
    if(!keys.empty()) cerr << RED << "save 3" << RESET << endl;
    keys.clear();

    if(L->relation_custom.size() != L->r_custom.size()) cerr << RED << "save 4" << RESET << endl;
    for(auto it_prop=L->r_custom.begin(); it_prop!=L->r_custom.end(); ++it_prop) keys.insert(it_prop->second);
    for(auto it_prop=L->relation_custom.begin(); it_prop!=L->relation_custom.end(); ++it_prop){
        auto it2 = keys.find(it_prop->first);
        if(it2 == keys.end()) cerr << RED << "save 5" << RESET << endl;
        else keys.erase(it2);
    }
    if(!keys.empty()) cerr << RED << "save 6" << RESET << endl;
    keys.clear();

    if(L->iota_map.size() != L->iota_arity.size()) cerr << RED << "save 7" << RESET << endl;
    for(auto it_prop=L->iota_arity.begin(); it_prop!=L->iota_arity.end(); ++it_prop) keys.insert(it_prop->second);
    for(auto it_prop=L->iota_map.begin(); it_prop!=L->iota_map.end(); ++it_prop){
        auto it2 = keys.find(it_prop->first);
        if(it2 == keys.end()) cerr << RED << "save 8" << RESET << endl;
        else keys.erase(it2);
    }
    if(!keys.empty()) cerr << RED << "save 9" << RESET << endl;
    keys.clear();
    
    couts << L->f_custom.size() << endl;
    for(auto it_prop=L->f_custom.begin(); it_prop!=L->f_custom.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second << endl;
    }
    couts << L->r_custom.size() << endl;
    for(auto it_prop=L->r_custom.begin(); it_prop!=L->r_custom.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second << endl;
    }   
    couts << L->iota_arity.size() << endl;
    for(auto it_prop=L->iota_arity.begin(); it_prop!=L->iota_arity.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second << endl;
    }
    
    couts << L->term_map.size() << endl;
    for(auto it_prop=L->term_map.begin(); it_prop!=L->term_map.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second.first.first << endl;
        couts << it_prop->second.first.second << endl;
    }
    couts << L->prop_map.size() << endl;
    for(auto it_prop=L->prop_map.begin(); it_prop!=L->prop_map.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second.first.first << endl;
        couts << it_prop->second.first.second << endl;
    }   
    couts << L->formula_map.size() << endl;
    for(auto it_prop=L->formula_map.begin(); it_prop!=L->formula_map.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second.first.first << endl;
        couts << it_prop->second.first.second << endl;
    }
    couts << L->proven_map.size() << endl;
    for(auto it_prop=L->proven_map.begin(); it_prop!=L->proven_map.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second.first.first << endl;
        couts << it_prop->second.first.second << endl;
    }
    
    couts << L->function_custom.size() << endl;
    for(auto it_prop=L->function_custom.begin(); it_prop!=L->function_custom.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second.first.first << endl;
        couts << it_prop->second.first.second << endl;
        couts << it_prop->second.second.first << endl;
    }
    couts << L->relation_custom.size() << endl;
    for(auto it_prop=L->relation_custom.begin(); it_prop!=L->relation_custom.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second.first.first << endl;
        couts << it_prop->second.first.second << endl;
        couts << it_prop->second.second.first << endl;
    }
    couts << L->iota_map.size() << endl;
    for(auto it_prop=L->iota_map.begin(); it_prop!=L->iota_map.end(); ++it_prop){
        couts << it_prop->first << endl;
        couts << it_prop->second.first.first << endl;
        couts << it_prop->second.first.second << endl;
        couts << it_prop->second.second.first << endl;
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
        L->term_map.emplace(First, make_pair(make_pair(Second, Third), u_pt(T))); 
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
        L->prop_map.emplace(First, make_pair(make_pair(Second, Third), u_pp(P)));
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
        L->formula_map.emplace(First, make_pair(make_pair(Second, Third), u_pf(F)));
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
        L->proven_map.emplace(First, make_pair(make_pair(Second, Third), u_pf(F))); 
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
        L->function_custom.emplace(First, make_pair(make_pair(Second, Third), make_pair(arity, u_pt(T)))); 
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
        L->relation_custom.emplace(First, make_pair(make_pair(Second, Third), make_pair(arity, u_pf(F))));  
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
        L->relation_custom.emplace(First, make_pair(make_pair(Second, Third), make_pair(arity, u_pf(F))));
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
            // file contains only newlines → clear it_prop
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
        ASSERT(seq.empty(), seq, c, last_line, new_size, last_line, pos, size, actions);
        if(belongs_to(seq[0], actions)){
            ss_ forbidden = {"rt", "rf", "rp", "dt", "df", "dp", "dP", "save", 
                "load", "save2", "load2", "saveH", "loadH", "undo", "exit"};
            ss_ remove_first = {"ct", "cp", "cf", "ctf", "cpf", "cff"};
            ASSERT(belongs_to(seq[0], forbidden), seq, c, last_line, new_size,
                last_line, pos, size, actions, forbidden, remove_first);
            // above can't be undone
            if(seq[0] == "fold"){
                ASSERT(seq.size() < 4, seq.size(), seq, c, last_line, new_size,
                last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->proven_map.find(seq[3]);
                ASSERT(it_prop == L->proven_map.end(), L->proven_map, seq[3], seq, c, last_line, new_size,
                last_line, pos, size, actions, forbidden, remove_first);
                L->proven_map.erase(it_prop);
            }else if(belongs_to(seq[0], remove_first)){
                ASSERT(seq.size() != 3, seq.size(), seq, c, last_line, new_size,
                last_line, pos, size, actions, forbidden, remove_first);
                if(seq[0] == "ct" || seq[0] == "ctf"){
                    auto it_prop = L->term_map.find(seq[1]);
                    ASSERT(it_prop == L->term_map.end(), L->term_map, seq[1], seq, c, last_line, new_size,
                        last_line, pos, size, actions, forbidden, remove_first);
                    L->term_map.erase(it_prop);
                }
                if(seq[0] == "cp" || seq[0] == "cpf"){
                    auto it_prop = L->prop_map.find(seq[1]);
                    ASSERT(it_prop == L->prop_map.end(), L->prop_map, seq[1], seq, c, last_line, new_size,
                        last_line, pos, size, actions, forbidden, remove_first);
                    L->prop_map.erase(it_prop);
                }
                if(seq[0] == "cf" || seq[0] == "cff"){
                    auto it_prop = L->formula_map.find(seq[1]);
                    ASSERT(it_prop == L->formula_map.end(), L->formula_map, seq[1], seq, c, last_line, new_size,
                        last_line, pos, size, actions, forbidden, remove_first);
                    L->formula_map.erase(it_prop);
                }
            }else if(seq[0] == "st"){
                ASSERT(seq.size() != 5, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->term_map.find(seq[1]);
                ASSERT(it_prop == L->term_map.end(), L->term_map, seq[1], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->term_map.erase(it_prop);
            }else if(seq[0] == "sp"){
                ASSERT(seq.size() != 5, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->prop_map.find(seq[1]);
                ASSERT(it_prop == L->prop_map.end(), L->prop_map, seq[1], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->prop_map.erase(it_prop);
            }else if(seq[0] == "sf"){
                ASSERT(seq.size() != 5, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->formula_map.find(seq[1]);
                ASSERT(it_prop == L->formula_map.end(), L->formula_map, seq[1], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->formula_map.erase(it_prop);
            }else if(seq[0] == "spf"){
                ASSERT(seq.size() != 3, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->formula_map.find(seq[1]);
                ASSERT(it_prop == L->formula_map.end(), L->formula_map, seq[1], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->formula_map.erase(it_prop);
            }else if(seq[0] == "ua"){
                ASSERT(seq.size() != 3, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->proven_map.find(seq[1]);
                ASSERT(it_prop == L->proven_map.end(), L->proven_map, seq[1], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->proven_map.erase(it_prop);
            }else if(seq[0] == "ir"){
                ASSERT(seq.size() < 3, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->proven_map.find(seq.back());
                ASSERT(it_prop == L->proven_map.end(), L->proven_map, seq.back(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->proven_map.erase(it_prop);
            }else if(seq[0] == "def_f"){
                ASSERT(L->f_custom.empty(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->function_custom.find(L->f_custom.back().second);
                ASSERT(it_prop == L->function_custom.end(), L->function_custom, seq, c, last_line, new_size,
                    L->f_custom.back().second, last_line, pos, size, actions, forbidden, remove_first);
                L->function_custom.erase(it_prop);
                L->f_custom.pop_back();
            }else if(seq[0] == "def_r"){
                ASSERT(L->r_custom.empty(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->relation_custom.find(L->r_custom.back().second);
                ASSERT(it_prop == L->relation_custom.end(), L->relation_custom, seq, c, last_line, new_size,
                    L->r_custom.back().second, last_line, pos, size, actions, forbidden, remove_first);
                L->relation_custom.erase(it_prop);
                L->r_custom.pop_back();
            }else if(seq[0] == "iota"){
                ASSERT(L->iota_arity.empty(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->iota_map.find(L->iota_arity.back().second);
                ASSERT(it_prop == L->iota_map.end(), L->iota_map, seq, c, last_line, new_size,
                    L->iota_arity.back().second, last_line, pos, size, actions, forbidden, remove_first);
                L->iota_map.erase(it_prop);
                L->iota_arity.pop_back();
            }else if(seq[0] == "Cb"){
                ASSERT(seq.size() != 6, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->proven_map.find(seq[4]);
                ASSERT(it_prop == L->proven_map.end(), L->proven_map, seq[4], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->proven_map.erase(it_prop);
            }else if(seq[0] == "Cf"){
                ASSERT(seq.size() != 5, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->proven_map.find(seq[4]);
                ASSERT(it_prop == L->proven_map.end(), L->proven_map, seq[4], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->proven_map.erase(it_prop);
            }else if(seq[0] == "guide") guide = !guide;
            else if(seq[0] == "new"){
                ASSERT(seq.size() != 2, seq.size(), seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                auto it_prop = L->term_map.find(seq[1]);
                ASSERT(it_prop == L->term_map.end(), L->term_map, seq[1], seq, c, last_line, new_size,
                    last_line, pos, size, actions, forbidden, remove_first);
                L->term_map.erase(it_prop);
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
    ASSERT(!F.op[0] || !F.op[1], F, error_index);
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
                ASSERT(F1->index || F1->op.size()!=2 || !F1->op[0] || !F1->op[1],
                    F1, next, prev, ass, R, L, F, error_index);
                if(F1->op[0]->type != v || F1->op[1]->type != v) return {false, error_index}; else ++error_index;
                ass.insert({F1->op[0]->index, F1->op[1]->index});
                ass.insert({F1->op[1]->index, F1->op[0]->index});
            }else return {false, error_index};
            ++error_index;
        }
    }

    if(R->index || R->op.size() != 2) return {false, error_index}; else ++error_index;
    ASSERT(!R->op[0] || !R->op[1], R, L, F, error_index, prev, next, ass);
    term* f1 = R->op[0].get();
    term* f2 = R->op[1].get();

    if(f1->type != f || f2->type != f) return {false, error_index}; else ++error_index;
    if(f1->index != f2->index) return {false, error_index}; else ++error_index;
    ui n = f1->op.size();
    if(f2->op.size() != n) return {false, error_index}; else ++error_index;
    for(ui i=0; i<n; ++i){
        ASSERT(!f1->op[i] || !f2->op[i], f1, f2, n, i, L, R, F, error_index);
        if(f1->op[i]->type != v || f2->op[i]->type != v) return {false, error_index}; else ++error_index;
        auto it_prop = ass.find({f1->op[i]->index, f2->op[i]->index});
        if(it_prop == ass.end()) return {false, error_index}; else ++error_index;
        ass.erase(it_prop);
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
                ASSERT(F1->index || F1->op.size()!=2 || !F1->op[0] || !F1->op[1],
                    F1, next, prev, ass, R, L, F, error_index);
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
        ASSERT(!L->op[i] || !R->op[i], i, L, R, n, F, error_index, prev, next, ass);
        if(L->op[i]->type != v || R->op[i]->type != v) return {false, error_index}; else ++error_index;
        auto it_prop = ass.find({L->op[i]->index, R->op[i]->index});
        if(it_prop == ass.end()) return {false, error_index}; else ++error_index;
        ass.erase(it_prop);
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
    ASSERT(F.op.size() != 2 || !F.op[0] || !F.op[1], F, first, second);
    return *F.op[0] == first && *F.op[1] == second;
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
    ASSERT(H->op.size() != 2 || !H->op[0] || !H->op[1], H, G, y, x, F, error_index);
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
    ASSERT(H->op.size()!=2 || !H->op[0] || !H->op[1], H, G, a, y, x, n, J, o, I, F, error_index);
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
    ASSERT(J->op.size()!=2 || !J->op[0] || !J->op[1], J, I, b, H, a, e, c, G, F, error_index, x);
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
    ASSERT(I->op.size()!=2 || !I->op[0] || !I->op[1], I, J, b, H, a, e, c, G, F, error_index, x);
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