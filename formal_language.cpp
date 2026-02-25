#include <bits/stdc++.h>
#include <concepts>
using namespace std;
#define sc set<char>
#define ss set<string>
#define ui unsigned int
#define psui pair<string, ui>
#define spsui set<psui>
#define vs vector<string>
#define vpsui vector<psui>
#define vt vector<term*>
#define sui set<ui>
#define vf vector<formula*>
#define vvf vector<vf>
#define vLL vector<LL*>
#define vui vector<ui>
#define mfui map<formula, ui>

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
// Concept to check if a type T can be streamed using ostream <<
template<typename T>
concept Streamable = requires(ostream& os, const T& t){
    { os << t } -> same_as<ostream&>;
};
// Overload for pairs
template<typename T>
requires requires { typename T::first_type; typename T::second_type; }
void print(const T& obj) {
    print(obj.first);
    cout << " ";
    print(obj.second);
}
// Generic print function
template<typename T>
void print(const T& obj) {
    if constexpr (Streamable<T>) {
        cout << obj;
    } else if constexpr (is_class<T>::value) {
        try {
            for (const auto& item : obj) {
                print(item);
                cout << " ";
            }
        } catch (...) {
            cerr << "\nERROR: Attempted to iterate over non-iterable class: "
                 << typeid(T).name() << endl;
            exit(1);  // terminate immediately
        }
    } else {
        cerr << "\nERROR: Cannot print object of type: " << typeid(T).name() << endl;
        exit(1);
    }
}

enum t {var, cons, func};
enum f {Equal, neq, rel, neg, And, Or, imply, iff, universal, existential, T, F};

class LL{
    public:
    LL* next;
    LL* prev;
    char c;
    LL(char C = 'a', LL* p = nullptr, LL* n = nullptr): c(C), prev(p), next(n){
        if(n) n->prev = this;
        if(p) p->next = this;
    }
    LL* begin() const{
        const LL* answer = this;
        while(answer->prev) answer = answer->prev;
        return const_cast<LL*>(answer);
    }
    LL* end() const{
        const LL* answer = this;
        while(answer->next) answer = answer->next;
        return const_cast<LL*>(answer);
    }
    LL* insert(char c='a') { return new LL(c, this, next);}
    LL* insert_prev(char c='a'){ return new LL(c, prev, this);}
    LL(const string& str) try: c(str.back()){
        auto it = str.begin();
        auto it2 = str.end() - 1;
        while(it != it2) insert_prev(*it);
    }
    catch(const exception& e){
        cerr << "LL empty string " << e.what();
        exit(1);
    }
    void Delete_right(){
        if(prev) prev->next = nullptr;
        LL* curr = next;
        while(curr->next){
            delete curr->prev;
            curr = curr->next;
        }
        delete curr->prev;
        delete curr;
    }
    friend ostream& operator<<(ostream& os, const LL& obj){
        os << obj.c;
        LL* n = obj.next;
        while(n){
            os << n->c;
            n = n->next;
        }
        return os;
    }
    size_t size() const{// MAY GIVE ERROR
        const LL* curr = this;
        size_t answer = 0;
        while(curr = curr->next) ++answer;
        return answer;
    }
    LL* Next(size_t value = 1) const{
        if(value < 0) return Prev(-value);
        LL* curr = const_cast<LL*>(this);
        while(value && (curr = curr->next)) --value;
        return curr;
    }
    LL* Prev(size_t value = 1) const{
        if(value < 0) return Next(-value);
        LL* curr = const_cast<LL*>(this);
        while(value && (curr = curr->prev)) --value;
        return curr;
    }
    LL* remove(){
        LL* answer = next;
        if(prev) prev->next = next;
        if(next) next->prev = prev;
        delete this;
        return answer;
    }
    // LL* Delete(){
    //     LL* answer = remove();
    //     delete this;
    //     return answer;
    // }
    LL* search_char(const sc& sc1) const{
        LL* curr = const_cast<LL*>(this);
        while(curr && !belongs_to(curr->c, sc1)) curr = curr->next;
        return curr;
    }
    LL* find_string(const string& str) const{// Recheck once
        for(LL* curr=const_cast<LL*>(this); curr!=nullptr; curr=curr->next){
            bool counter = 1;
            LL* New = curr;
            for(auto& ch:str){
                if(!New) return nullptr;
                if(New->c != ch){
                    counter = 0;
                    break;
                }
                New = New->next;
            }
            if(counter) return curr;
        }
        return nullptr;
    }
    void remove_blanks(){
        LL* curr = this;
        while(curr){
            if(curr->c == ' ') curr = curr->remove();
            else curr = curr->next; 
        }
    }
    LL* bracket() const{
        size_t count = 1;
        const LL* curr = this;
        while(curr = curr->next){
            if(curr->c == '(') ++count;
            if(curr->c == ')') --count;
            if(!count) return const_cast<LL*>(curr);
        }
        return nullptr;
    }
    LL* left() const{
        LL* curr = begin();
        do if(curr->c == '(') return curr;
        while(curr = curr->next);
        return curr;
    }
    LL* right() const{
        LL* curr = end();
        do if(curr->c == ')') return curr;
        while(curr = curr->prev);
        return curr;
    }
    ui num() const{
        try{
            const LL* curr = this;
            ui answer = (curr->c) - 48;
            if(answer < 0 || answer > 9){
                cerr << "LL::num curr->c " << curr->c;
                exit(1);
            }
            while(curr = curr->next){
                if(curr->c < 48 || curr->c > 57){
                    cerr << "LL::num curr->c " << curr->c;
                    exit(1);
                }
                answer = answer * 10 + (curr->c) - 48;
            }
            return answer;
        }catch(const exception& e){
            cerr << "LL::num " << e.what() << " *this " << *this;
            exit(1);
        }
    }
    string print() const{
        const LL* curr = this;
        string answer;
        while(curr){
            answer.push_back(curr->c);
            curr = curr->next;
        }
        return answer;
    }
    LL* copy(const LL* last = nullptr) const{
        LL* answer = new LL(*this);
        const LL* curr1 = next;
        LL* curr2 = answer;
        while(curr1 && curr1 != last){
            curr2->next = new LL(*curr1);
            curr1 = curr1->next;
            curr2 = curr2->next;
        }
        return answer;
    }
};
class language{
    public:
    const vs constants;// vector of constants
    const vpsui functions;// vector of functions
    const vpsui relations;// vector of relations
    vf logical_axioms;
    vvf inference_rules;
    language(const vs& constants = {}, const vpsui& functions = {}, const vpsui& relations = {},
    const vf& logical_axioms = {}, const vvf& inference_rules = {}): constants(constants),
    functions(functions), relations(relations), logical_axioms(logical_axioms),
    inference_rules(inference_rules){
        for(auto& Formula:logical_axioms){
            if(Formula->L != this){
                cerr << "language: incorrect logical axioms" << endl << *this;
                exit(1);
            }
        }
        for(auto& vF:inference_rules) for(auto& Formula:vF){
            if(Formula->L != this){
                cerr << "language: incorrect inference rules" << endl << *this;
                exit(1);
            }
        }
    }
    friend ostream& operator<<(ostream& os, const language& obj){
        os << "constants: ";
        print(obj.constants);
        os << endl << "functions: ";
        print(obj.functions);
        os << endl << "relations: ";
        print(obj.relations);
        os << endl << "logical_axioms: ";
        print(obj.logical_axioms);
        os << endl << "inference_rules: ";
        print(obj.inference_rules);
        os << endl;
        return os;
    }
};
class term{
    public:
    const language* L;
    t type;
    ui index;// index of variable or function of L
    vt op;
    term(const language* L, const t& type = var, const ui& index = 0):
    L(L), type(type), index(index), op({}){
        if(!L){
            cerr << "term: type " << type << " L = nullptr";
            exit(1);
        }
        switch(type){
            case cons:{
                if(index >= L->constants.size()){
                    cerr << "term: type " << type << " index " << index
                    << " L->constants.size() " << L->constants.size() << endl;
                    exit(1);
                }
            }
            case var: break;
            case func:{
                cerr << "term: type " << type << " index " << index
                << " L->functions.size() " << L->functions.size() << endl;
                exit(1);
            }
        }
    }
    term(const ui& index, const vt& op) try: L(op[0]->L), type(func), index(index), op(op){
        if(!L){
            cerr << "term: type " << type << " L = nullptr";
            exit(1);
        }
        for(auto& Term:op){
            if(!Term){
                cerr << "term: type " << type << " op has nullptr element";
                exit(1);
            }
            if(Term->L != L){
                cerr << "term: index " << index << endl;
                for(auto& Term1:op) cerr << *Term1 << endl;
                exit(1);
            }
        }
        if(index >= L->functions.size()){
            cerr << "term: type " << type << " index " << index <<
            " L->functions.size() " << L->functions.size() << endl;
            // for(auto& Term1:op) cout << *Term1 << endl;
            exit(1);
        }
        if(L->functions[index].second != op.size()){
            cerr << "term: index " << index << " L->functions[index] ";
            ::print(L->functions[index]);
            cerr << endl << "op.size() " << op.size();
            // for(auto& Term1:op) cout << *Term1 << endl;
            exit(1);
        }
    }catch(const exception& e){
        cerr << "term: index = " << index << " op = {} " << e.what();
        exit(1);
    }
    
    void print() const{
        cout << "type " << type << " index " << index << "op" << endl;
        ::print(op);
        cout << endl;
    }
    friend ostream& operator<<(ostream& os, const term& obj){
        switch(obj.type){
            case var:{
                os << "v" << obj.index;
                return os;
            }
            case cons:{
                if(obj.index >= obj.L->constants.size()){
                    cerr << "term::<< type " << obj.type << " index " << obj.index;
                    cerr << " L->constants.size() " << obj.L->constants.size();
                    exit(1);
                }
                os << obj.L->constants[obj.index];
                return os;
            }
            case func:{
                if(obj.index >= obj.L->functions.size()){
                    cerr << "term::<< type " << obj.type << " index " << obj.index;
                    cerr << " L->functions.size() " << obj.L->functions.size();
                    exit(1);
                }
                if(obj.index != obj.op.size()){
                    cerr << "term::<< type " << obj.type << " index " << obj.index;
                    cerr << " op.size() " << obj.op.size();
                    exit(1);
                }
                os << obj.L->functions[obj.index].first << "(";
                if(obj.L->functions[obj.index].second) os << *(obj.op[0]);
                for(ui i=1; i<obj.index; ++i) os << "," << *(obj.op[i]);
                os << ")";
            }
        }
        return os;
    }
    sui free() const{
        sui answer;
        switch(type){
            case var: answer.insert(index);
            case cons: break;
            case func: for(auto& Term:op){
                if(!Term){
                    cerr << "term::free type " << type << " op contains nullptr element";
                    exit(1);
                }
                for(auto& i:Term->free()) answer.insert(i);
            }
        }
        return answer;
    }
    void valid() const{
        if(!L){
            cerr << "term::valid type " << type << " L = nullptr";
            exit(1);
        }
        switch(type){
            case var:{
                if(!op.empty()){
                    cerr << "term::valid type " << type << " op is not empty";
                    exit(1);
                }
                return;
            }
            case cons:{
                if(!op.empty()){
                    cerr << "term::valid type " << type << " op is not empty";
                    exit(1);
                }
                if(index >= L->constants.size()){
                    cerr << "term::valid type " << type << " index " << index;
                    cerr << " L->constants.size() " << L->constants.size();
                    exit(1);
                }
                return;
            }
            default:{
                if(index >= L->functions.size()){
                    cerr << "term::valid type " << type << " index " << index;
                    cerr << " L->functions.size() " << L->functions.size();
                    exit(1);
                }
                if(op.size() != L->functions[index].second){
                    cerr << "term::valid type " << type << " op.size() " << op.size();
                    cerr << " L->functions[index].second " << L->functions[index].second;
                    exit(1);
                }
                for(auto& Term:op){
                    if(!Term){
                        cerr << "term::valid type " << type << " op contains nullptr";
                        exit(1);
                    }
                    if(Term->L != L){
                        cerr << "term::valid type " << type << " op element has different language";
                        exit(1);
                    }
                    Term->valid();
                }
                return;
            }
        }
    }
    bool operator==(const term& other) const{
        valid();
        other.valid();
        if(op.size() != other.op.size()) return false;
        for(ui i=0; i<op.size(); ++i) if(*op[i] != *other.op[i]) return false;
        return (L == other.L) && (type == other.type) && (index == other.index);
    }
    bool operator!=(const term& other) const{ return !(*this == other);}
    term* substitute(const ui& var_index, const term* const t) const{
        valid();
        t->valid();
        if(L != t->L){
            cerr << "term::substitute L != t->L";
            exit(1);
        }
        switch(type){
            case var:{
                if(var_index != index) return new term(*this);
                else return new term(*t);
            }
            case func:{
                vt new_op;
                for(auto& Term:op) new_op.push_back(Term->substitute(var_index, t));
                return new term(index, new_op);
            }
        }
        return new term(*this);
    }
    void in_place(const ui& old, const ui& New){
        valid();
        if(type == var && index == old) index = New;
        if(type == func) for(auto& Term:op) Term->in_place(old, New);
        return;
    }
    ui unused() const{
        valid();
        if(type == cons) return 0;
        if(type == var) return 1 + index;
        ui answer = 0;
        for(auto& Term:op) answer = max(answer, Term->unused());
        return answer;
    }
    term* copy() const{
        valid();
        if(type == cons || type == var) return new term(*this);
        vt new_op;
        for(auto& Term:op) new_op.push_back(Term->copy());
        return new term(index, new_op);
    }
};
term* parse_t(LL* x, const language* L){
    if(!x){
        cerr << "parse_t x = nullptr";
        exit(1);
    }
    if(!L){
        cerr << "parse_t L = nullptr";
        exit(1);
    }
    x->remove_blanks();
    string str = x->print();
    LL* Left = x->left();
    LL* last = x->end();
    if(!Left){
        if(x->c == 'v'){
            x = x->remove();
            if(!x){
                cerr << "parse_t no index of variable";
                cerr << str;
                exit(1);
            }
            ui index = x->num();
            x->Delete_right();
            return new term(L, var, index);
        }
        for(ui i=0; i<L->constants.size(); ++i){
            if(L->constants[i] == str){
                x->Delete_right();
                return new term(L, cons, i);
            }
        }
        cerr << "parse_t unknown constant str " << str;
        exit(1);
    }
    if(last->c != ')'){
        cerr << "parse_t str " << str;
        exit(1);
    }
    if(Left == x){
        cerr << "parse_t unnamed function str " << str;
        exit(1);
    }

    last->remove();
    Left = Left->remove();
    Left->prev->next = nullptr;
    Left->prev = nullptr;
    last = Left;
    vLL comma;
    int count = 0;
    while(last){
        if(last->c == '(') ++count;
        if(last->c == ')') --count;
        if(!count && last->c == ',') comma.push_back(last);
        last = last->next;
    }
    if(count){
        cerr << "parse_t bracket unbalanced str " << str;
        exit(1);
    }
    for(ui i=1; i<comma.size(); ++i){
        if(comma[i-1]->next == comma[i]){
            cerr << "parse_t function has empty parameter str " << str;
            exit(1);
        }
    }
    if(Left == comma[0]){
        cerr << "parse_t function has empty parameter str " << str;
        exit(1);
    }
    for(auto& node:comma){
        node = node->remove();
        node->prev->next = nullptr;
        node->prev = nullptr;
    }

    vt op;
    op.push_back(parse_t(Left, L));
    for(ui i=0; i<comma.size(); ++i) op.push_back(parse_t(comma[i], L));
    string name = x->print();
    for(ui i=0; i<L->functions.size(); ++i){
        if(L->functions[i] == make_pair(name, op.size())){
            x->Delete_right();
            return new term(i, op);
        }
    }
    cerr << "parse_t unknown function str " << str;
    exit(1);
    return nullptr;
}
class formula{
    public:
    const language* L;
    f type;
    vt op;
    ui index;
    formula* left;
    formula* right;

    formula(const vt& op, const f& type = rel, const ui& rel_index = 0) try:
    L(op[0]->L), type(type), op(op), index(rel_index), left(nullptr), right(nullptr){
        if(!L){
            cerr << "formula: type " << type << " L = nullptr";
            exit(1);
        }
        for(auto& Term:op){
            if(!Term){
                cerr << "formula: type " << type << " op has nullptr element";
                exit(1);
            }
            if(Term->L != L){
                cerr << "formula: index " << index << endl;
                for(auto& Term1:op) cerr << *Term1 << endl;
                exit(1);
            }
        }
        switch(type){
            case neq:
            case Equal:{
                if(op.size() != 2){
                    cerr << "formula: type " << type << " op.size() " << op.size();
                    exit(1);
                }
                // index = 0;
                if(index){
                    cerr << "formula: type " << type << " index " << index;
                    exit(1);
                }
                break;
            }
            case T:
            case F:{
                if(!op.empty()){
                    cerr << "formula: type " << type << " op.size() " << op.size();
                    exit(1);
                }
                if(index){
                    cerr << "formula: type " << type << " index " << index;
                    exit(1);
                }
                break;
            }
            case rel:{
                if(index >= L->relations.size()){
                    cerr << "formula: type " << type << " index " << index;
                    cerr << " L->relations.size() " << L->relations.size();
                    exit(1);
                }
                if(L->relations[index].second != op.size()){
                    cerr << "formula: type " << type << " L->relations[index]";
                    ::print(L->relations[index]);
                    cerr << endl << "op.size() " << op.size();
                    exit(1);
                }
                break;
            }
            
            default:{
                cerr << "formula: type " << type << " op" << endl;
                for(auto& Term:op) cerr << *Term << endl;
                exit(1);
            }
        }
    }
    catch(const exception& e){
        cerr << "formula: type " << type << " op {} index " << index;
        exit(1);
    }
    formula(formula* right, formula* left = nullptr, const f& type = neg, const ui& var_index = 0) try:
    L(right->L), right(right), left(left), type(type), index(var_index), op({}){
        if(!L){
            cerr << "formula: type " << type << " L = nullptr";
            exit(1);
        }
        switch(type){
            case T:
            case F: right = nullptr;
            case neg: index = 0;
            case universal:
            case existential:{
                left = nullptr;
                break;
            }
            case And:
            case Or:
            case imply:
            case iff:{
                index = 0;
                if(!left){
                    cerr << "formula: type " << type << " left = nullptr";
                    exit(1);
                }
                break;
            }
            default:{
                cerr << "formula: type " << type << " right != nullptr";
                exit(1);
            }
        }
    }
    catch(const exception& e){
        cerr << "formula: right = nullptr";
        exit(1);
    }
    friend ostream& operator<<(ostream& os, const formula& obj){
        switch(obj.type){
            case Equal:
            case neq:{
                if(obj.op.size() != 2){
                    cerr << "formula::<< type " << obj.type << " op.size() " << obj.op.size();
                    exit(1);
                }
                os << *(obj.op[0]);
                os << (obj.type == neq) ? "!=" : "=";
                os << *(obj.op[1]);
                return os;
            }
            case rel:{
                if(obj.op.size() != obj.L->relations[obj.index].second){
                    cerr << "formula::<< type " << obj.type << " op.size() " << obj.op.size();
                    cerr << " L->relations[index] ";
                    ::print(obj.L->relations[obj.index].second);
                    exit(1);
                }
                os << obj.L->relations[obj.index].first << "(";
                if(obj.L->relations[obj.index].second) os << *(obj.op[0]);
                for(ui i=1; i<obj.op.size(); ++i) os << "," << *(obj.op[i]);
                os << ")";
                return os;
            }
            case universal:
            case existential:{
                if(!obj.right){
                    cerr << "formula::<< type " << obj.type << " right = nullptr";
                    exit(1);
                }
                os << "(";
                if(obj.type == existential) os << "\033[1;36mE\033[0m";
                else os << "\033[1;33mU\033[0m";
                os << "v" << obj.index << ")(" << *(obj.right) << ")";
                return os;
            }
            case T:{
                os << "\033[1;32mT\033[0m";
                return os;
            }
            case F:{
                os << "\033[1;31mF\033[0m";
                return os;
            }
            case And:
            case Or:
            case imply:
            case iff:{
                if(!obj.left){
                    cerr << "formula::<< type " << obj.type << " left = nullptr";
                    exit(1);
                }
                if(!obj.right){
                    cerr << "formula::<< type " << obj.type << " right = nullptr";
                    exit(1);
                }
                os << "(" << *(obj.left);
                switch(obj.type){
                    case And:{
                        os << " and ";
                        break;
                    }
                    case Or:{
                        os << " or ";
                        break;
                    }
                    case imply:{
                        os << " imply ";
                        break;
                    }
                    default:{
                        os << " iff ";
                        break;
                    }
                }
                os << *(obj.right) << ")";
                return os;
            }
            case neg:{
                if(!obj.right){
                    cerr << "formula::<< type " << obj.type << " right = nullptr";
                    exit(1);
                }
                os << "(!" << *(obj.right) << ")";
            }
        }
        return os;
    }
    void print() const{
        cout << "type " << type << " index " << index << endl;
        ::print(op);
        if(left) ::print(*left);
        cout << endl;
        if(right) ::print(*right);
        cout << endl;
    }
    sui free() const{
        sui answer;
        switch(type){
            case Equal:
            case neq:
            case rel:{
                for(auto& Term:op){
                    if(!Term){
                        cerr << "formula::free type " << type << " op contains nullptr element";
                        exit(1);
                    }
                    for(auto& i:Term->free()) answer.insert(i);
                }
                return answer;
            }
            case universal:
            case existential:{
                if(!right){
                    cerr << "formula::free type " << type << " right = nullptr";
                    exit(1);
                }
                answer = right->free();
                if(answer.find(index) != answer.end()) answer.erase(index);
                return answer;
            }
            case neg:{
                if(!right){
                    cerr << "formula::free type " << type << " right = nullptr";
                    exit(1);
                }
                return right->free();
            }
            case And:
            case Or:
            case imply:
            case iff:{
                if(!right){
                    cerr << "formula::free type " << type << " right = nullptr";
                    exit(1);
                }
                if(!left){
                    cerr << "formula::free type " << type << " left = nullptr";
                    exit(1);
                }
                answer = right->free();
                for(auto& i:left->free()) answer.insert(i);
            }
        }
        return answer;
    }
    sui non_free() const{
        valid();
        sui answer;
        switch(type){
            case T:
            case F:
            case Equal:
            case neq:
            case rel: return {};
            case neg: return right->free();
            case existential:
            case universal:{
                answer = right->non_free();
                answer.insert(index);
                return answer;
            }
        }
        answer = right->non_free();
        for(auto& i:left->non_free()) answer.insert(i);
        return answer;
    }
    void in_place(const ui& old, const ui& New){
        valid();
        switch(type){
            case T:
            case F: return;
            case Equal:
            case neq:
            case rel:{
                for(auto& Term:op) Term->in_place(old, New);
                return;
            }
            case universal:
            case existential: if(index == old) index = New;
            case neg:{
                right->in_place(old, New);
                return;
            }
        }
        left->in_place(old, New);
        right->in_place(old, New);
    }
    ui unused() const{
        valid();
        ui answer = 0;
        switch(type){
            case T:
            case F: return 0;
            case Equal:
            case neq:
            case rel:{
                for(auto& Term:op) answer = max(answer, Term->unused());
                return answer;
            }
            case neg: return right->unused();
            case universal:
            case existential: return max(index + 1, right->unused());
        }
        return max(left->unused(), right->unused());
    }
    void distinct_non_free(){
        sui Used = free();
        ui Unused = unused();
        distinct_non_free(Used, Unused);
    }
    void distinct_non_free(sui& Used, ui& Unused){// initialise as free(), unused()
        valid();
        if(type == universal || type == existential){
            if(belongs_to(index, Used)){
                in_place(index, Unused);
                Used.insert(Unused);
                ++Unused;
            }else Used.insert(index);
        }
        if(left) left->distinct_non_free(Used, Unused);
        if(right) right->distinct_non_free(Used, Unused);
        return;
    }
    void valid() const{
        if(!L){
            cerr << "formula::valid type " << type << " L = nullptr";
            exit(1);
        }
        switch(type){
            case T:
            case F:{
                if(left){
                    cerr << "formula::valid type " << type << " left != nullptr";
                    exit(1);
                }
                if(right){
                    cerr << "formula::valid type " << type << " right != nullptr";
                    exit(1);
                }
                if(index){
                    cerr << "formula::valid type " << type << " index != 0";
                    exit(1);
                }
                if(!op.empty()){
                    cerr << "formula::valid type " << type << " op.size() " << op.size();
                    exit(1);
                }
                return;
            }
            case Equal:
            case neq:{
                if(left){
                    cerr << "formula::valid type " << type << " left != nullptr";
                    exit(1);
                }
                if(right){
                    cerr << "formula::valid type " << type << " right != nullptr";
                    exit(1);
                }
                if(index){
                    cerr << "formula::valid type " << type << " index != 0";
                    exit(1);
                }
                if(op.size() != 2){
                    cerr << "formula::valid type " << type << " op.size() " << op.size();
                    exit(1);
                }
                for(auto& Term:op){
                    if(!Term){
                        cerr << "formula::valid type " << type << " op contains nullptr";
                        exit(1);
                    }
                    if(Term->L != L){
                        cerr << "formula::valid type " << type << " op element has different language";
                        exit(1);
                    }
                    Term->valid();
                }
                return;
            }
            case rel:{
                if(left){
                    cerr << "formula::valid type " << type << " left != nullptr";
                    exit(1);
                }
                if(right){
                    cerr << "formula::valid type " << type << " right != nullptr";
                    exit(1);
                }
                if(index >= L->relations.size()){
                    cerr << "formula::valid type " << type << " index " << index;
                    cerr << " L->relations.size() " << L->relations.size();
                    exit(1);
                }
                if(op.size() != L->relations[index].second){
                    cerr << "formula::valid type " << type << " op.size() " << op.size();
                    cerr << " L->relations[index].second " << L->relations[index].second;
                    exit(1);
                }
                for(auto& Term:op){
                    if(!Term){
                        cerr << "formula::valid type " << type << " op contains nullptr";
                        exit(1);
                    }
                    if(Term->L != L){
                        cerr << "formula::valid type " << type << " op element has different language";
                        exit(1);
                    }
                    Term->valid();
                }
                return;
            }
            case neg:{
                if(!op.empty()){
                    cerr << "formula::valid type " << type << " op is not empty";
                    exit(1);
                }
                if(left){
                    cerr << "formula::valid type " << type << " left != nullptr";
                    exit(1);
                }
                if(!right){
                    cerr << "formula::valid type " << type << " right = nullptr";
                    exit(1);
                }
                if(right->L != L){
                    cerr << "formula::valid type " << type << " right has different language";
                    exit(1);
                }
                right->valid();
                return;
            }
            case And:
            case Or:
            case imply:
            case iff:{
                if(!op.empty()){
                    cerr << "formula::valid type " << type << " op is not empty";
                    exit(1);
                }
                if(index){
                    cerr << "formula::valid type " << type << " index != 0";
                    exit(1);
                }
                if(!left){
                    cerr << "formula::valid type " << type << " left = nullptr";
                    exit(1);
                }
                if(!right){
                    cerr << "formula::valid type " << type << " right = nullptr";
                    exit(1);
                }
                if(left->L != L){
                    cerr << "formula::valid type " << type << " left has different language";
                    exit(1);
                }
                if(right->L != L){
                    cerr << "formula::valid type " << type << " right has different language";
                    exit(1);
                }
                left->valid();
                right->valid();
                return;
            }
            case universal:
            case existential:{
                if(!op.empty()){
                    cerr << "formula::valid type " << type << " op is not empty";
                    exit(1);
                }
                if(index){
                    cerr << "formula::valid type " << type << " index != 0";
                    exit(1);
                }
                if(left){
                    cerr << "formula::valid type " << type << " left != nullptr";
                    exit(1);
                }
                if(!right){
                    cerr << "formula::valid type " << type << " right = nullptr";
                    exit(1);
                }
                if(right->L != L){
                    cerr << "formula::valid type " << type << " right has different language";
                    exit(1);
                }
                right->valid();
                return;
            }
        }
    }
    void remove_neq(){
        valid();
        if(type == neq){
            formula* f1 = new formula(*this);
            f1->type = Equal;
            type = neg;
            op.clear();
            right = f1;
        }
        if(left) left->remove_neq();
        if(right) right->remove_neq();
    }
    void remove_And(){
        valid();
        if(type == And){
            formula* f1 = new formula(left);
            formula* f2 = new formula(right);
            formula* f3 = new formula(f2, f1, Or);
            left = nullptr;
            right = f3;
            type = neg;
        }
        if(left) left->remove_And();
        if(right) right->remove_And();
    }
    void remove_imply(){
        valid();
        if(type == imply){
            formula* f1 = new formula(left);
            left = f1;
            type = Or;
        }
        if(left) left->remove_imply();
        if(right) right->remove_imply();
    }
    void remove_iff(){// must be done before "And" and "imply"
        valid();
        if(type == iff){
            formula* f1 = new formula(*this);
            formula* f2 = new formula(*this);
            f1->type = imply;
            f2->type = imply;
            swap(f2->left, f2->right);
            left = f1;
            right = f2;
            type = And;
        }
        if(left) left->remove_iff();
        if(right) right->remove_iff();
    }
    void remove_existential(){
        valid();
        if(type == existential){
            formula* f1 = new formula(right);
            formula* f2 = new formula(*this);
            f2->right = f1;
            f2->type = universal;
            index = 0;
            type = neg;
            right = f2;
        }
        if(left) left->remove_existential();
        if(right) right->remove_existential();
    }
    void standardise(){
        remove_neq();
        remove_existential();
        remove_iff();
        remove_And();
        remove_imply();
    }
    bool operator!=(const formula& other) const{ return !(*this == other);}
    bool operator==(const formula& other) const{
        valid();
        other.valid();
        if(op.size() != other.op.size()) return false;
        if(type != other.type) return false;
        if(type == Equal || type == neq){
            if(make_pair(*op[0], *op[1]) != make_pair(*other.op[0], *other.op[1]))
                if(make_pair(*op[0], *op[1]) != make_pair(*other.op[1], *other.op[0]))
                    return false;
        }else for(ui i=0; i<op.size(); ++i) if(*op[i] != *other.op[i]) return false;

        if(type == existential || type == universal){
            formula* copy = new formula(*this);
            copy->in_place(index, other.index);
            bool answer = (copy->right == other.right);
            copy->in_place(other.index, index);
            delete copy;
            return answer;
        }

        if(type == And || type == Or || type == iff){
            if(make_pair(*left, *right) != make_pair(*other.left, *other.right))
                if(make_pair(*left, *right) != make_pair(*other.right, *other.left))
                    return false;
        }else{
            if(left){
                if(!other.left) return false;
                if(*left != *other.left) return false;
            }
            if(other.left) return false;
            if(right){
                if(!other.right) return false;
                if(*right != *other.right) return false;
            }
            if(other.right) return false;
        }
        return (L == other.L) && (index == other.index);
    }
    void simplify_neg(){
        valid();
        if(type == neg && right->type == neg){
            formula* temp = right->right;
            delete(right);
            *this = *temp;
            delete(temp);
        }
        if(left) left->simplify_neg();
        if(right) right->simplify_neg();
    }
    void simplify_And_Or(){
        valid();
        if(type == And || type == Or){
            if(*left == *right){
                delete(left);
                formula* temp = right;
                *this = *right;
                delete(temp);
            }
        }
        if(left) left->simplify_And_Or();
        if(right) right->simplify_And_Or();
    }
    void simplify_iff_imply(){
        valid();
        if(type == iff || type == imply){
            if(*left == *right){
                delete(left);
                delete(right);
                right = left = nullptr;
                type = T;
            }
        }
        if(left) left->simplify_iff_imply();
        if(right) right->simplify_iff_imply();
    }
    bool remove_T_F(){
        valid();
        if(left) left->remove_T_F();
        if(right) right->remove_T_F();
        switch(type){
            case neg:{
                if(right->type == T){
                    delete(right);
                    right = nullptr;
                    type = F;
                    return;
                }
                if(right->type == F){
                    delete(right);
                    right = nullptr;
                    type = T;
                    return;
                }
            }
            case And:{
                if(left->type == T){
                    delete(left);
                    formula* temp = right;
                    *this = *right;
                    delete(temp);
                    return;
                }
                if(right->type == T){
                    delete(right);
                    formula* temp = left;
                    *this = *left;
                    delete(temp);
                    return;
                }
                if(left->type == F){
                    delete(left);
                    delete(right);
                    type = F;
                    left = nullptr;
                    right = nullptr;
                    return;
                }
                if(right->type == F){
                    delete(left);
                    delete(right);
                    type = F;
                    left = nullptr;
                    right = nullptr;
                    return;
                }
            }
            case Or:{
                if(left->type == F){
                    delete(left);
                    formula* temp = right;
                    *this = *right;
                    delete(temp);
                    return;
                }
                if(right->type == F){
                    delete(right);
                    formula* temp = left;
                    *this = *left;
                    delete(temp);
                    return;
                }
                if(left->type == T){
                    delete(left);
                    delete(right);
                    type = T;
                    left = nullptr;
                    right = nullptr;
                    return;
                }
                if(right->type == T){
                    delete(left);
                    delete(right);
                    type = T;
                    left = nullptr;
                    right = nullptr;
                    return;
                }
            }
            case imply:{
                if(left->type == T){
                    delete(left);
                    formula* temp = right;
                    *this = *right;
                    delete(temp);
                    return;
                }
                if(left->type == F){
                    delete(left);
                    delete(right);
                    left = nullptr;
                    right = nullptr;
                    type = T;
                    return;
                }
                if(right->type == T){
                    delete(left);
                    delete(right);
                    left = nullptr;
                    right = nullptr;
                    type = T;
                    return;
                }
                if(right->type == F){
                    delete(right);
                    formula* temp = left;
                    *this = *left;
                    delete(temp);
                    return;
                }
            }
            case iff:{
                if(left->type == T){
                    delete(left);
                    formula* temp = right;
                    *this = *right;
                    delete(right);
                    return;
                }
                if(right->type == T){
                    delete(right);
                    formula* temp = left;
                    *this = *left;
                    delete(left);
                    return;
                }
                if(left->type == F){
                    delete(left);
                    left = nullptr;
                    type = neg;
                    return;
                }
                if(right->type == F){
                    delete(right);
                    right = left;
                    left = nullptr;
                    type = neg;
                    return;
                }
            }
            case existential:
            case universal:{
                if(right->type == T || right->type == F){
                    auto temp = right->type;
                    delete(right);
                    right = nullptr;
                    type = temp;
                    index = 0;
                }
            }
        }
    }
    formula* substitute(const ui& var_index, const term* const t) const{
        valid();
        t->valid();
        if(L != t->L){
            cerr << "formula::substitute L != t->L";
            exit(1);
        }
        switch(type){
            case T:
            case F: return new formula(*this);
            case Equal:
            case neq:
            case rel:{
                vt new_op;
                for(auto& Term:op) new_op.push_back(Term->substitute(var_index, t));
                return new formula(new_op, type, index);
            }
            case And:
            case Or:
            case imply:
            case iff:{
                formula* f1 = left->substitute(var_index, t);
                formula* f2 = right->substitute(var_index, t);
                return new formula(f2, f1, type);
            }
            case universal:
            case existential:{
                if(index == var_index) return new formula(*this);
                // else{
                //     formula* f1 = right->substitute(var_index, t);
                //     return new formula(f1, nullptr, type, index);
                // } // Commented out because already covered in the base case
            }
        }
        formula* f1 = right->substitute(var_index, t);
        return new formula(f1, nullptr, type, index);// for neg and 2nd case of universal and existential
    }
    bool substitutable(const ui& var_index, const term* const t) const{
        valid();
        t->valid();
        if(L != t->L){
            cerr << "formula::substitutable L != t->L";
            exit(1);
        }
        switch(type){
            case T:
            case F:
            case Equal:
            case neq:
            case rel: return true;
            case neg: return right->substitutable(var_index, t);
            case And:
            case Or:
            case imply:
            case iff: return left->substitutable(var_index, t) && right->substitutable(var_index, t);
            case universal:
            case existential:{
                bool counter = true;
                for(auto& i:free()) if(var_index == i){
                    counter = false;
                    break;
                }
                if(counter) return true;
                for(auto& i:t->free()) if(i == index) return false;
                return right->substitutable(var_index, t);
            }
        }
        return false;
    }
    formula* copy() const{
        valid();
        switch(type){
            case T:
            case F: return new formula(*this);
            case Equal:
            case neq:
            case rel:{
                vt new_op;
                for(auto& Term:op) new_op.push_back(Term->copy());
                return new formula(new_op, type, index);
            }
        }
        formula* f1 = left ? left->copy() : nullptr;
        formula* f2 = right ? right->copy() : nullptr;
        return new formula(f2, f1, type, index);
    }
    void least_index(){
        sui Used = free();
        for(auto& i:non_free()) Used.insert(i);
        auto it1 = Used.begin();
        auto it2 = it1;
        ++it2;
        if(it2 == Used.end()) return;
        ui Unused = 0;
        if(*it1 == 0){
            while(*it2 == *it1 + 1){
                ++it1;
                ++it2;
                if(it2 == Used.end()) return;
            }
            Unused = *it1 + 1;
        } 
        least_index(Used, Unused);
    }
    void least_index(sui& Used, ui& Unused){
        auto Max = max_element(Used.begin(), Used.end());
        if(Unused > *Max) return;
        in_place(*Max, Unused);
        Used.erase(Max);
        auto it1 = Used.insert(Unused).first;
        auto it2 = it1;
        ++it2;
        if(it2 == Used.end()) return;
        while(*it2 == *it1 + 1){
            ++it1;
            ++it2;
            if(it2 == Used.end()) return;
        }
        Unused = *it1 + 1;
        least_index(Used, Unused);
    }
    // formula* propositional_form(mfui& Used) const{
    //     valid();
    //     if(type == existential || type == universal){
    //         if(Used.find(*this) == Used.end()){
    //             formula* answer = new formula(L, var, Used.size());
    //             Used[*this] = Used.size();
    //             return answer;
    //         }else return new formula(L, var, Used[*this]);
    //     }
    //     formula* t1 = left ? left->propositional_form(Used) : nullptr;
    //     formula* t2 = right ? right->propositional_form(Used) : nullptr;
    // }
};
formula* parse_f(LL* x, const language* L){
    if(!x){
        cerr << "parse_f x = nullptr";
        exit(1);
    }
    if(!L){
        cerr << "parse_f L = nullptr";
        exit(1);
    }
    x->remove_blanks();
    string str = x->print();
    if(x->c == '('){
        LL* last = x->end();
        if(last->c != ')'){
            cerr << "parse_f str " << str;
            exit(1);
        }
        if(x->next->c == '-'){
            // formula type = neg
            x = x->remove();
            x = x->remove();
            last->remove();
            formula* f1 = parse_f(x, L);
            return new formula(f1);
        }

        if(x->next->c == '@'){
            // formula type = universal
            x = x->remove();
            x = x->remove();
            if(x->c != 'v'){
                cerr << "parse_f universal quantifier without variable" << endl;
                cerr << "str " << str;
                exit(1);
            }
            x = x->remove();
            LL* curr = x;
            while(curr && curr->c != ')') curr = curr->next;
            curr = curr->remove();
            if(!curr || curr->c != '('){
                cerr << "parse_f no scope of universal quantifier" << endl;
                cerr << "str " << str;
                exit(1);
            }
            curr = curr->remove();
            if(curr == x){
                cerr << "parse_f no index of variable" << endl;
                cerr << "str " << str;
                exit(1);
            }
            curr->prev->next = nullptr;
            curr->prev = nullptr;
            last->remove();
            formula* f1 = parse_f(curr, L);
            ui index = x->num();
            return new formula(f1, nullptr, universal, index);
        }

        // formula type = Or
        LL* OR = x->search_char({'+'});
        if(!OR){
            cerr << "parse_f unknown type str " << str;
            exit(1);
        }
        if(x == OR || last == OR){
            cerr << "parse_f incorrect placing of +" << endl;
            cerr << "str " << str;
            exit(1);
        }
        if(OR->prev->c != ')' || OR->next->c != '('){
            cerr << "parse_f unbalanced brackets str " << str;
            exit(1);
        }
        x = x->remove();
        OR->prev->remove();
        OR = OR->remove();
        OR = OR->remove();
        last->remove();
        OR->prev->next = nullptr;
        OR->prev = nullptr;
        formula* f1 = parse_f(x, L);
        formula* f2 = parse_f(OR, L);
        return new formula(f2, f1, Or);
    }

    LL* Left = x->left();
    if(!Left){
        // formula type = Equal
        LL* eq = x->search_char({'='});
        if(!eq){
            cerr << "parse_f unknown str " << str;
            exit(1);
        }
        eq = eq->remove();
        if(!eq || eq == x){
            cerr << "parse_f wrong placing of = str " << str;
            exit(1);
        }
        eq->prev->next = nullptr;
        eq->prev = nullptr;
        term* t1 = parse_t(x, L);
        term* t2 = parse_t(eq, L);
        return new formula({t1, t2}, Equal);
    }
    
    // formula type = rel
    LL* last = Left->end();
    if(last->c != ')'){
        cerr << "parse_f str " << str;
        exit(1);
    }
    last->remove();
    Left = Left->remove();
    Left->prev->next = nullptr;
    Left->prev = nullptr;
    last = Left;
    vLL comma;
    int count = 0;
    while(last){
        if(last->c == '(') ++count;
        if(last->c == ')') --count;
        if(!count && last->c == ',') comma.push_back(last);
        last = last->next;
    }
    if(count){
        cerr << "parse_f bracket unbalanced str " << str;
        exit(1);
    }
    for(ui i=1; i<comma.size(); ++i){
        if(comma[i-1]->next == comma[i]){
            cerr << "parse_f relation has empty parameter str " << str;
            exit(1);
        }
    }
    if(Left == comma[0]){
        cerr << "parse_f relation has empty parameter str " << str;
        exit(1);
    }
    for(auto& node:comma){
        node = node->remove();
        node->prev->next = nullptr;
        node->prev = nullptr;
    }

    vt op;
    op.push_back(parse_t(Left, L));
    for(ui i=0; i<comma.size(); ++i) op.push_back(parse_t(comma[i], L));
    string name = x->print();
    for(ui i=0; i<L->relations.size(); ++i){
        if(L->relations[i] == make_pair(name, op.size())){
            x->Delete_right();
            return new formula(op, rel, i);
        }
    }
    cerr << "parse_f unknown relation str " << str;
    exit(1);
    return nullptr;
}

int main(){
    
    return 0;
}