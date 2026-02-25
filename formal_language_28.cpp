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

inline int& get_depth(){
    static thread_local int depth = 0;
    return depth;
}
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

struct row;
struct trow;
struct prow;
struct frow;
struct itrow;
struct ifrow;
class language;
class term;
class prop;
class formula;
struct term_hash{ size_t operator()(const term& t) const;};
struct prop_hash{ size_t operator()(const prop& p) const;};
struct formula_hash{ size_t operator()(const formula& f) const;};
struct formula_ptr_eq{ bool operator()(const formula* a, const formula* b) const;};
struct formula_ptr_hash{ size_t operator()(const formula* f) const;};
struct prop_ptr_eq{ bool operator()(const prop* a, const prop* b) const;};
struct prop_ptr_hash{ size_t operator()(const prop* p) const;};

#pragma region definition
using ui = unsigned int;
using u_pt = unique_ptr<term>;
using u_pp = unique_ptr<prop>;
using u_pf = unique_ptr<formula>;
using vr = vector<row>;
using msp_r = map<string, prow>;
using mst_r = map<string, trow>;
using msf_r = map<string, frow>;
using msi_t_r = map<string, itrow>;
using msi_f_r = map<string, ifrow>;
using msui = map<string, ui>;
using Fbf = function<bool(const formula&)>;
using msFbf = map<string, Fbf>;
using u_sf_ = unordered_set<const formula*, formula_ptr_hash, formula_ptr_eq>;
using Fbu_sf_f = function<bool(const u_sf_&, const formula&)>;
using msFbu_sf_f = map<string, Fbu_sf_f>;
using lli = long long int;
using ulli = unsigned long long;
using s_pl = shared_ptr<language>;
using vu_pt = vector<u_pt>;
using vu_pf = vector<u_pf>;
#define s_cu_s static_cast<const user_save&>
#define s_ct_r static_cast<const trow&>
#define s_cf_r static_cast<const frow&>
#pragma endregion

//#define NDEBUG
#ifndef NDEBUG
#define D_I_I [[maybe_unused]] size_t _dbg_idx = 0;
#define D_I_N ++_dbg_idx;
#define D_I _dbg_idx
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
/*string pretty_type(string s) {
    // 1. Remove namespace prefixes
    const vector<string> remove_prefixes = {"std::", "__1::", "class ", "struct "};
    for (auto& prefix : remove_prefixes) {
        size_t pos;
        while ((pos = s.find(prefix)) != string::npos) s.erase(pos, prefix.size());
    }

    // 2. Normalize const placement: "T const" -> "const T"
    if (auto pos = s.find(" const"); pos != string::npos) {
        s.erase(pos, 6);
        s = "const " + s;
    }

    // 3. Standardize String Types (Important to do this BEFORE allocator removal)
    const vector<string> string_variants = {
        "basic_string<char, char_traits<char>, allocator<char>>",
        "basic_string<char>",
        "string" 
    };
    for (auto& variant : string_variants) {
        size_t pos = 0;
        while ((pos = s.find(variant, pos)) != string::npos) {
            s.replace(pos, variant.length(), "string");
            pos += 6; 
        }
    }

    // 4. Remove Default Allocators (The Fix for your issue)
    // Matches ", allocator<...>" and replaces it with nothing.
    // We use a regex that handles the simple case where allocator<T> has no internal commas/brackets
    // which is true after we've shortened basic_string to 'string'.
    static const regex allocator_re(R"(,\s*allocator<[^>]+>)");
    s = regex_replace(s, allocator_re, "");

    // 5. Iterator Translation (Clang/Mac & GCC)
    static const regex clang_const(R"(__wrap_iter\s*<\s*const\s+([^>]+)\s*\*\s*>)");
    s = regex_replace(s, clang_const, "vector<$1>::const_iterator");

    static const regex clang_mut(R"(__wrap_iter\s*<\s*([^>]+)\s*\*\s*>)");
    s = regex_replace(s, clang_mut, "vector<$1>::iterator");

    static const regex gcc_const(R"(__gnu_cxx::__normal_iterator\s*<\s*const\s+([^>]+)\s*\*\s*,\s*vector\s*<.*>\s*>)");
    s = regex_replace(s, gcc_const, "vector<$1>::const_iterator");

    static const regex gcc_mut(R"(__gnu_cxx::__normal_iterator\s*<\s*([^>]+)\s*\*\s*,\s*vector\s*<.*>\s*>)");
    s = regex_replace(s, gcc_mut, "vector<$1>::iterator");
    
    // Fix string iterators specifically
    static const regex str_const_it(R"(vector\s*<\s*string\s*>::const_iterator)"); // changed char to string context
    s = regex_replace(s, str_const_it, "vector<string>::const_iterator");

    static const regex str_it(R"(vector\s*<\s*string\s*>::iterator)");
    s = regex_replace(s, str_it, "vector<string>::iterator");
    
    // 6. Cleanup trailing pointer/ref markers
    if (s.find("iterator") == string::npos) {
        while (!s.empty() && (s.back() == '&' || s.back() == '*')) s.pop_back();
    }

    return s;
}*/
string pretty_type(string s) {
    // 1. Remove namespace prefixes
    const vector<string> remove_prefixes = {"std::", "__1::", "class ", "struct "};
    for (auto& prefix : remove_prefixes) {
        size_t pos;
        while ((pos = s.find(prefix)) != string::npos) s.erase(pos, prefix.size());
    }

    // 2. Normalize const placement
    if (auto pos = s.find(" const"); pos != string::npos) {
        s.erase(pos, 6); s = "const " + s;
    }

    // 3. Normalize string types (do this BEFORE bracket cleaning)
    // We cover the Mac/Clang variation specifically
    const vector<string> string_patterns = {
        "basic_string<char, char_traits<char>, allocator<char> >",
        "basic_string<char, char_traits<char>, allocator<char>>",
        "basic_string<char>"
    };
    for(const auto& pattern : string_patterns) {
        size_t pos = 0;
        while ((pos = s.find(pattern, pos)) != string::npos) {
            s.replace(pos, pattern.length(), "string");
            pos += 6; 
        }
    }

    // 4. SMART TEMPLATE CLEANER (The Fix)
    // Instead of simple regex, we iterate and count brackets to safely remove
    // "allocator<...>", "less<...>", and "default_delete<...>"
    // while keeping the structure valid.
    
    const vector<string> targets = {"allocator<", "less<", "default_delete<"};
    
    for(const string& target : targets) {
        size_t pos = 0;
        while((pos = s.find(target, pos)) != string::npos) {
            // Check if it's preceded by a comma (to avoid matching partial words if any)
            // usually it looks like ", allocator<..."
            if(pos > 0 && (s[pos-1] == ' ' || s[pos-1] == ',')) {
                size_t start_del = pos;
                // Backtrack to eat the comma and space
                while(start_del > 0 && (s[start_del-1] == ' ' || s[start_del-1] == ',')) {
                    start_del--;
                }

                // Find the end of this specific template arg by balancing brackets
                int depth = 0;
                size_t end_del = pos + target.length();
                for(; end_del < s.length(); ++end_del) {
                    if(s[end_del] == '<') depth++;
                    else if(s[end_del] == '>') {
                        if(depth == 0) {
                            end_del++; // Include the closing '>'
                            break;
                        }
                        depth--;
                    }
                }
                
                // Erase the whole chunk: ", allocator<...>"
                s.erase(start_del, end_del - start_del);
                
                // Reset search position to start_del to catch adjacent junk if any
                pos = start_del; 
            } else {
                pos += target.length();
            }
        }
    }

    // 5. Cleanup Clang/GCC Iterators (Regex is fine here)
    static const regex clang_mut(R"(__wrap_iter\s*<\s*([^>]+)\s*\*\s*>)");
    s = regex_replace(s, clang_mut, "vector<$1>::iterator");
    
    static const regex clang_const(R"(__wrap_iter\s*<\s*const\s+([^>]+)\s*\*\s*>)");
    s = regex_replace(s, clang_const, "vector<$1>::const_iterator");

    // Specific fix for string iterators
    static const regex str_it(R"(vector\s*<\s*string\s*>::iterator)");
    s = regex_replace(s, str_it, "string::iterator");
    static const regex str_cit(R"(vector\s*<\s*string\s*>::const_iterator)");
    s = regex_replace(s, str_cit, "string::const_iterator");

    // 6. Final cleanup of potential spaces inside brackets
    // e.g. "vector<int >" -> "vector<int>"
    static const regex space_bracket(R"(\s+>)");
    s = regex_replace(s, space_bracket, ">");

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
struct row;
struct user_save;
struct trow;
struct prow;
struct frow;
struct itrow;
struct ifrow;
string safe_dump(const term& t);
string safe_dump(const prop& p);
string safe_dump(const formula& f);
string safe_dump(const language& L);
string safe_dump(const row&);
string safe_dump(const trow&);
string safe_dump(const prow&);
string safe_dump(const frow&);
string safe_dump(const user_save&);
string safe_dump(const itrow&);
string safe_dump(const ifrow&);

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

// template<class R, class... Args>
// string safe_dump(const function<R(Args...)>& f){
//     if(!f) return "<function: empty>";
//     string out = "<function ";
//     out += demangle(typeid(R).name());
//     out += "(";
//     bool first=true;
//     ((out += (first?"":", ") + demangle(typeid(Args).name()), first=false), ...);
//     out += ")";
//     // Try function pointer
//     if(auto p = f.template target<R(*)(Args...)>()) {
//         Dl_info info;
//         if(dladdr((void*)*p, &info) && info.dli_sname) {
//             out += " = ";
//             out += demangle(info.dli_sname);
//         }
//     } else {
//         // lambda / functor
//         out += " ";
//         out += demangle(f.target_type().name());
//     }
//     out += ">";
//     return out;
// }
template<class R, class... Args>
string safe_dump(const function<R(Args...)>& f){
    if(!f) return "<empty>";

    // Try to get the function pointer name
    if(auto p = f.template target<R(*)(Args...)>()) {
        Dl_info info;
        if(dladdr((void*)*p, &info) && info.dli_sname) {
            return demangle(info.dli_sname);
        }
    }
    // Fallback for lambdas/functors
    return demangle(f.target_type().name());
}
inline string safe_dump(bool b){ return b? "true": "false";}
template<class T>
requires is_arithmetic_v<T> && (!is_same_v<T, bool>)
string safe_dump(T v){ return to_string(v);}// for arithmetic types except bool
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
// Helper for recursion depth
inline int& dump_depth() {
    static thread_local int d = 0;
    return d;
}
// Update the Iterable dump to use this limit
template<Iterable C>
requires (!is_same_v<C,string>)
string safe_dump(const C& c){
    if (dump_depth() > 200) return "..."; // Limit check
    dump_depth()++;
    
    string out = "[";
    bool first = true;
    for(auto&& x: c){
        if(!first) out += ", ";
        first = false;
        out += safe_dump(x);
    }
    out += "]";
    
    dump_depth()--;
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
string iterator_type_name(){ return pretty_type(demangle(typeid(It).name()));}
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
void print_colored_type(const string& type_str) {
    // A palette of cool colors: Cyan -> Blue -> Purple -> Green -> Cyan
    // Using standard ANSI high-intensity codes for best compatibility
    static const vector<string> colors = {
        "\033[0;36m", // Cyan (Depth 0)
        "\033[0;34m", // Blue
        "\033[0;35m", // Magenta (subtle shift)
        "\033[0;32m", // Green
        "\033[0;33m"  // Yellow (for very deep nesting)
    };

    cerr << GRAY << "["; // Outer bracket in Gray
    
    int depth = 0;
    for (char c : type_str) {
        // Change color based on current depth
        // We use modulo (%) so it cycles if depth > 5
        cerr << colors[depth % colors.size()];
        
        cerr << c;

        // Adjust depth for the NEXT character
        if (c == '<') {
            depth++;
        } else if (c == '>') {
            if (depth > 0) depth--;
        }
    }
    
    cerr << GRAY << "] " << RESET;
}
template<class T>
void print_one(const string& name, const T& v) {
    try {
        string type = pretty_type(demangle(typeid(T).name()));
        print_colored_type(type); // <--- USED HERE
        cerr << name << " = " << safe_dump(v) << "\n";
    } catch(...) {
        cerr << name << " = <unprintable>\n";
    }
}
template<typename T>
void safe_print(const char* name, const T& value) {
    try{
        string type = pretty_type(demangle(typeid(T).name()));
        print_colored_type(type); // <--- USED HERE
        cerr << name << " = " << safe_dump(value) << "\n";
    }catch(...){
        cerr << name << " = <unprintable>\n";
    }
}
template<typename T>
void safe_print(const char* /*name*/, T&& value) {
    try{
        string type = pretty_type(demangle(typeid(T).name()));
        print_colored_type(type); // <--- USED HERE
        cerr << safe_dump(value) << "\n";
    }catch(...){
        cerr << "<unprintable>\n";
    }
}
template<class C, class It>
void safe_print(const char* name, const iter_wrap<C,It>& w) {
    try{
        string type = iterator_type_name<It>();
        print_colored_type(type); // <--- USED HERE
        cerr << name << " = " << safe_dump(w) << "\n";
    }catch(...){
        cerr << "<unprintable>\n";
    }
}
template<class C, class It>
void safe_print(const char*, iter_wrap<C,It>&& w) {
    try{
        string type = iterator_type_name<It>();
        print_colored_type(type); // <--- USED HERE
        cerr << safe_dump(w) << "\n";
    }catch(...){
        cerr << "<unprintable>\n";
    }
}
template<class... Ts>
void print_named_locals(const char* names_cstr, Ts&&... xs)
{
    auto names = split_names(names_cstr);
    size_t i = 0;

    (print_one(names[i++], xs), ...);
}
// template<typename... Ts>
// void print_locals(const char* names, Ts&&... args) {
//     // names is a comma-separated string of variable names
//     stringstream ss(names);
//     string name;
//     // size_t idx = 0;
//     ((getline(ss, name, ','), safe_print(name.c_str(), args)), ...);
// }
#define crash_if(cond, ...)                                                   \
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
#define crash_if(cond, ...) ((void)0)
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

struct row{
    const ui arity;
    const string name;
    row(const ui& arity, const string& name): arity(arity), name(name){};
    bool operator==(const row&) const = default;
};
string safe_dump(const row& r){ return "arity " + safe_dump(r.arity) + ", name " + safe_dump(r.name) + ", ";}
struct user_save{// ABSTRACT
    const string user_def;
    const string save_def;
    user_save(const string& user_def, const string& save_def): user_def(user_def), save_def(save_def){};
    virtual ~user_save() = 0;
};
string safe_dump(const user_save& us){
    return "user_def " + safe_dump(us.user_def) + ", save_def" + safe_dump(us.save_def) + ", ";}
inline user_save::~user_save(){}
struct prow: public user_save{
    u_pp p;
    prow(const string& user_def, const string& save_def, u_pp& p);
};
string safe_dump(const prow& pr){ return safe_dump(s_cu_s(pr)) + "p " + safe_dump(pr.p) + ", ";}
struct trow: public user_save{
    u_pt t;
    trow(const string& user_def, const string& save_def, u_pt& t);
};
string safe_dump(const trow& tr){ return safe_dump(s_cu_s(tr)) + "t " + safe_dump(tr.t) + ", ";}
struct frow: public user_save{
    u_pf f;
    frow(const string& user_def, const string& save_def, u_pf& f);
};
string safe_dump(const frow& fr){ return safe_dump(s_cu_s(fr)) + "f " + safe_dump(fr.f) + ", ";}
struct itrow: public trow{ 
    const ui index;
    itrow(const string& user_def, const string& save_def, u_pt& t, const ui& index);
};
string safe_dump(const itrow& itr){ return safe_dump(s_ct_r(itr)) + "index " + safe_dump(itr.index) + ", ";}
struct ifrow: public frow{
    const ui index;
    ifrow(const string& user_def, const string& save_def, u_pf& f, const ui& index);
};
string safe_dump(const ifrow& ifr){ return safe_dump(s_cf_r(ifr)) + "index " + safe_dump(ifr.index) + ", ";}

class language{
  public:
    ui var_count;
    const vr pre_f, pre_r;// arity, name
    const msui pre_f_map, pre_r_map;// name -> index
    vr custom_f, custom_r, custom_i;// arity(excluding scoped variable), name
    msi_t_r custom_f_map;// name -> user_def, save_def, term, index
    msi_f_r custom_r_map, custom_i_map;// name -> user_def, save_def, formula, index
    mst_r term_map;// name -> user_def, save_def, term
    msp_r prop_map;// name -> user_der, save_def, prop
    msf_r formula_map, proven_map;// name -> user_def, save_def, formula
    msFbf axioms;// name -> condition when a given formula is an axiom
    msFbu_sf_f inference_rules;// name -> {set of premises, conclusion}

    static msui compute(const vr& input){
        msui answer;
        for(auto& r:input) answer[r.name] = r.arity;
        return answer;
    }
    language(const vr& pre_f,  const vr& pre_r): pre_f(pre_f), pre_r(pre_r),
        pre_f_map(compute(pre_f)), pre_r_map(compute(pre_r)){}
    bool valid_name(const string& str){
        if(term_map.count(str)) return false;
        if(formula_map.count(str)) return false;
        if(pre_f_map.count(str)) return false;
        if(custom_f_map.count(str)) return false;
        if(pre_r_map.count(str)) return false;
        if(custom_r_map.count(str)) return false;
        if(custom_i_map.count(str)) return false;
        return true;
    }
};
string safe_dump(const language& L){
    string answer;
    answer = "var_count " + safe_dump(L.var_count) + "\n";
    answer += "pre_f " + safe_dump(L.pre_f) + "\n";
    answer += "pre_r " + safe_dump(L.pre_r) + "\n";
    answer += "pre_f_map " + safe_dump(L.pre_f_map) + "\n";
    answer += "pre_r_map " + safe_dump(L.pre_r_map) + "\n";
    answer += "custom_f " + safe_dump(L.custom_f) + "\n";
    answer += "custom_r " + safe_dump(L.custom_r) + "\n";
    answer += "custom_i " + safe_dump(L.custom_i) + "\n";
    answer += "custom_f_map " + safe_dump(L.custom_f_map) + "\n";
    answer += "custom_r_map " + safe_dump(L.custom_r_map) + "\n";
    answer += "custom_i_map " + safe_dump(L.custom_i_map) + "\n";
    answer += "term_map " + safe_dump(L.term_map) + "\n";
    answer += "prop_map " + safe_dump(L.prop_map) + "\n";
    answer += "formula_map " + safe_dump(L.formula_map) + "\n";
    answer += "proven_map " + safe_dump(L.proven_map) + "\n";
    answer += "axioms " + safe_dump(L.axioms) + "\n";
    answer += "inference_rules " + safe_dump(L.inference_rules) + "\n";
    return answer;
}

class term{
  public:
    ui index;
    virtual ui memory() const = 0;
};
class constant: public term{
  public:
    ui memory() const{ return sizeof(ui);}
};
class variable: public term{
  public:
    ui memory() const{ return sizeof(ui);}
};
class dummy: public term{
  public:
    ui memory() const{ return sizeof(ui);}
};
class pre_f: public term{
  public:
    vu_pt op;
    ui memory() const{
        ui answer = sizeof(ui);
        D_I_I
        for(auto& Term:op){
            if(!Term) crash_if(true, "nullptr operand", D_I, *this, answer);
            answer += Term->memory();
            D_I_N;
        }
        return answer;
    }
};
class custom_f: public term{
  public:
    vu_pt op;
    ui memory() const{
        ui answer = sizeof(ui);
        D_I_I
        for(auto& Term:op){
            if(!Term) crash_if(true, "nullptr operand", D_I, *this, answer);
            answer += Term->memory();
            D_I_N;
        }
        return answer;
    }
};
class iota: public term{
  public:
    vu_pt op;
    ui memory() const{
        ui answer = sizeof(ui);
        D_I_I
        for(auto& Term:op){
            if(!Term) crash_if(true, "nullptr operand", D_I, *this, answer);
            answer += Term->memory();
            D_I_N;
        }
        return answer;
    }
};

class prop{

};

class formula{

};

prow::prow(const string& user_def, const string& save_def, u_pp& p): user_save(user_def, save_def), p(std::move(p)){};
trow::trow(const string& user_def, const string& save_def, u_pt& t): user_save(user_def, save_def), t(std::move(t)){};
frow::frow(const string& user_def, const string& save_def, u_pf& f): user_save(user_def, save_def), f(std::move(f)){};
itrow::itrow(const string& user_def, const string& save_def, u_pt& t, const ui& index):
    trow(user_def, save_def, t), index(index){};
ifrow::ifrow(const string& user_def, const string& save_def, u_pf& f, const ui& index):
    frow(user_def, save_def, f), index(index){};
// bool prop_ptr_eq::operator()(const prop* a, const prop* b) const{
//     return *a == *b;
// }
// size_t prop_ptr_hash::operator()(const prop* p) const{
//     return prop_hash{}(*p);   // dereference
// }
// bool formula_ptr_eq::operator()(const formula* a, const formula* b) const{
//     return *a == *b;
// }
// size_t formula_ptr_hash::operator()(const formula* f) const{
//     return formula_hash{}(*f);   // dereference
// }
// size_t term_hash::operator()(const term& t) const{
//     size_t h = 0;
//     hash_combine(h, std::hash<int>()(t.type));
//     hash_combine(h, std::hash<unsigned>()(t.index));
//     for(const auto& sub: t.op) hash_combine(h, operator()(*sub));
//     return h;
// }
// size_t prop_hash::operator()(const prop& p) const{
//     size_t h = 0;
//     hash_combine(h, std::hash<unsigned>()(p.index));
//     if(p.left) hash_combine(h, operator()(*p.left));
//     if(p.right) hash_combine(h, operator()(*p.right));
//     return h;
// }
// size_t formula_hash::operator()(const formula& f) const{
//     size_t h = 0;
//     hash_combine(h, std::hash<bool>()(f.quantifier));
//     hash_combine(h, std::hash<unsigned>()(f.index));
//     if(f.left) hash_combine(h, operator()(*f.left));
//     if(f.right) hash_combine(h, operator()(*f.right));
//     for(const auto& sub: f.op) hash_combine(h, term_hash{}(*sub));
//     return h;
// }

int main(){
    ofstream coutt("terms.txt");
    ofstream coutf("formulae.txt");
    ofstream coutP("proven.txt");
    ofstream coutp("props.txt"); 
    ofstream coutF("functions.txt");// user-defined
    ofstream coutR("relations.txt");// user-defined
    ofstream coutI("iota.txt");
    ofstream coutH("history.txt");
    vr f_arity = {};
    vr r_arity = {{2, "="}, {2, "∈"}};// equality, belongs_to
    // s_pl L = make_shared<language>(f_arity, r_arity);
    // //cout << YELLOW << *L << endl;

    // L->axioms["E1"] = E1;
    // L->axioms["E2"] = E2;
    // L->axioms["E3"] = E3;
    // L->axioms["Q1"] = Q1;
    // L->axioms["Q2"] = Q2;
    // L->inference_rules["PC"] = PC;
    // L->inference_rules["QR1"] = QR1;
    // L->inference_rules["QR2"] = QR2;

    // L->axioms["extension"] = extension;
    // L->axioms["regularity"] = regularity;
    // L->axioms["specification"] = specification;
    // L->axioms["pairing"] = pairing;
    // L->axioms["Union"] = Union;
    // L->axioms["replacement"] = replacement;
    // L->axioms["infinity"] = infinity;
    // L->axioms["power"] = power;
    // L->axioms["choice"] = choice;
    
    // string input = "Hello";
    // while(1){
    //     cout << MAGENTA << ">> " << RESET;
    //     cin >> input;
    //     if(input == "show_t") show_term(L, nullptr, &coutH);
    //     if(input == "show_f") show_formula(L, nullptr, &coutH);
    //     if(input == "show_p") show_prop(L, nullptr, &coutH);
    //     if(input == "show_P") show_proven(L, nullptr, &coutH);
    //     if(input == "show_F") show_function(L, nullptr, &coutH);
    //     if(input == "show_R") show_relation(L, nullptr, &coutH);
    //     if(input == "show_I") show_iota(L, nullptr, &coutH);
    //     // if(input == "dt") delete_term(L, coutt, coutH);
    //     // if(input == "df") delete_formula(L, coutf, coutH);
    //     // if(input == "dp") delete_prop(L, coutp, coutH);
    //     // if(input == "dP") delete_proven(L, coutP, coutH);
    //     // if(input == "rt") rename_term(L, coutt, coutH);
    //     // if(input == "rf") rename_formula(L, coutf, coutH);
    //     // if(input == "rp") rename_prop(L, coutp, coutH);
    //     if(input == "new") new_var(L, coutt, coutH);
    //     if(input == "ct") create_term(L, coutt, coutH);
    //     if(input == "cf") create_formula(L, coutf, coutH);
    //     if(input == "cp") create_prop(L, coutp, coutH);
    //     if(input == "ctf") create_term_full(L, coutt, coutH);
    //     if(input == "cff") create_formula_full(L, coutf, coutH);
    //     if(input == "cpf") create_prop_full(L, coutp, coutH);
    //     if(input == "st") substitute_term(L, coutt, coutH);
    //     if(input == "sf") substitute_formula(L, coutf, coutH);
    //     if(input == "sp") substitute_prop(L, coutp, coutH);
    //     if(input == "spf") substitute_prop_formula(L, coutf, coutH);
    //     if(input == "ua") use_axiom(L, coutP, coutH);
    //     if(input == "ir") inference_rule(L, coutP, coutH);
    //     if(input == "def_f") define_function(L, coutF, coutH);
    //     if(input == "def_r") define_relation(L, coutR, coutH);
    //     if(input == "iota") define_iota(L, coutI, coutH);
    //     if(input == "Cb") change_bounded(L, coutP, coutH);
    //     if(input == "Cf") change_all(L, coutP, coutH);
    //     if(input == "fold") fold(L, coutP, coutH);
    //     if(input == "guide") guide = !guide;
    //     if(input == "exit") break;
    //     if(input == "undo") undo(L, coutH, coutt, coutp, coutf, coutP, coutF, coutR, coutI);
    //     if(input == "save"){
    //         ofstream couts("save.txt");
    //         save(L, couts, coutH);
    //     }
    //     if(input == "load"){
    //         ifstream cins("save.txt");
    //         load(L, cins, coutt, coutp, coutf, coutP, coutF, coutR, coutI, coutH);
    //     }
    //     if(input == "save2"){
    //         coutH << "save2" << endl;
    //         ifstream cins("save.txt");
    //         ofstream couts2("save2.txt");
    //         couts2 << cins.rdbuf();
    //         couts2.close();
    //         couts2.open("save2.txt", ios::app);
    //     }
    //     if(input == "load2"){
    //         coutH << "load2" << endl;
    //         ifstream cins2("save2.txt");
    //         ofstream couts("save.txt");
    //         couts << cins2.rdbuf();
    //         couts.close();
    //         couts.open("save.txt", ios::app);
    //     }
    //     if(input == "saveH"){
    //         coutH << "saveH" << endl;
    //         ifstream cinH("history.txt");
    //         ofstream coutH2("saveH.txt");
    //         coutH2 << cinH.rdbuf();
    //         coutH2.close();
    //         coutH2.open("saveH.txt", ios::app);
    //     }
    //     if(input == "loadH"){
    //         coutH << "loadH" << endl;
    //         ifstream cinH2("saveH.txt");
    //         ofstream coutH("history.txt");
    //         coutH << cinH2.rdbuf();
    //         coutH.close();
    //         coutH.open("history.txt", ios::app);
    //     }
    // }
    return 0;
}