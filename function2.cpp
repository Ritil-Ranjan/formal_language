// LIST OF ERRORS AND WARNINGS:-
// A1. (LL) initialising from empty string
// A2. (formula <<) symbol is unary or binary but right = nullptr
// A3. (formula <<) symbol is binary but left = nullptr
// A4. (formula <) this->left !=nullptr but f2.left = nullptr even though both have same symbol
// A5. (formula <) same as above with right
// A6. (formula <) both symbol are same but neither var nor Num, left and right are nullptr for both

#include <bits/stdc++.h>
#include <csignal>
using namespace std;
char useless;
#define lf ListNode
#define ui unsigned int
#define si short int
#define RS useless;
#define RS1 useless;
#define RS1 useless;
#define pbT pair<bool, proof_tree*>
#define sc set<char>
#define sstr set<string>

// Simplify binary operations on number except (positive number except 1) ^ (non - integral rational)

// remove subtraction but not negation
// remove division but not reciprocal
// remove underroot
// remove log

// make ln(1) = 0
// make multiplication by 0 equal 0
// make exponent by 0 equal 1
// make exponent of 0 equal 0
// make exponent of 1 equal 1
// remove exponent by 1
// remove addition with 0
// remove mutiplication by 1

// unary will store unary and binary
// binary will store binary
// Sum will store vector<product>
// Product will store vector<Exponent>
// Exponent.first and Exponent.second both will be Sum

// make exponent unary
// club Sum
// club Product
// 


// raise(SIGTRAP);
enum sym {ln, sin, cos, tan, asin, acos, atan, sinh, cosh, tanh, GIF, SIF,
    frac, none, plus, minus, multiply, divide, exp, root, log, var, Num};
// enum unary {ln, sin, cos, tan, asin, acos, atan, sinh, cosh, tanh, GIF, SIF, frac};
// enum binary {plus, minus, multiply, divide, exp, root, log};

string symToString(sym s){
    switch(s){
        case sym::ln: return "ln";
        case sym::sin: return "sin";
        case sym::cos: return "cos";
        case sym::tan: return "tan";
        case sym::asin: return "asin";
        case sym::acos: return "acos";
        case sym::atan: return "atan";
        case sym::sinh: return "sinh";
        case sym::cosh: return "cosh";
        case sym::tanh: return "tanh";
        case sym::GIF: return "GIF";
        case sym::SIF: return "SIF";
        case sym::frac: return "frac";
        case sym::none: return "";
        case sym::plus: return "+";
        case sym::minus: return "-";
        case sym::multiply: return "*";
        case sym::divide: return "/";
        case sym::exp: return "^";
        case sym::root: return "root";
        case sym::log: return "log";
        case sym::var: return "var";
        default: return "?";
    }
}

#pragma region set
#define sT set<T>
#define ssT set<sT>
#define lli long long int
#define ulli unsigned lli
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

class LL{
    public:
    LL* next;
    LL* prev;
    char c;
    LL(char C = 'a', LL* p = nullptr, LL* n = nullptr){
        next = n;
        if(n) next->prev = this;
        prev = p;
        if(p) prev->next = this;
        c = C;
    }
    LL* start(){
        LL* answer = this;
        while(answer->prev) answer = answer->prev;
        return answer;
    }
    LL* end(){
        LL* answer = this;
        while(answer->next) answer = answer->next;
        return answer;
    }
    LL* insert(char c='a'){ return new LL(c, this, next);}
    LL* insert_prev(char c='a'){ return new LL(c, prev, this);}
    LL(const string& str){
        if(str.empty()){
            cout << " errorA1 "; RS
            c = '~';
            return;
        }
        c = str[0];
        LL* curr = this;
        for(int i=1; i<str.size(); i++){
            curr = curr->insert(str[i]);
        }
    }
    friend ostream& operator<<(ostream& os, const LL& obj){
        os << obj.c;
        if(obj.next) os << *(obj.next);
        return os;
    }
    ui size() const{
        if(!next) return 1;
        return 1 + next->size();
    }
    LL* Next(const ui& value = 4){
        if(!value) return this;
        if(next) return next->Next(value - 1);
        return nullptr;
    }
    LL* Prev(const ui& value = 4){
        if(!value) return this;
        if(prev) return prev->Prev(value - 1);
        return nullptr;
    }
    void Delete_all(){
        if(next) next->Delete_all();
        if(prev) prev->next = nullptr;
        delete this;
    }
    LL* remove(){ // returns next node just like erase() in STL
        LL* answer = next;
        if(prev) prev->next = next;
        if(next) next->prev = prev;
        next = nullptr;
        prev = nullptr;
        return answer;
    }
    LL* Delete(const ui& n = 1){
        if(!n) return this;
        LL* answer = remove();
        delete this;
        if(n == 1) return answer;
        if(answer) return answer->Delete(n-1);
        else return nullptr;
    }
    LL* search_char(const sc& sc1){// find first node whose char belongs to this set
        if(belongs_to(c, sc1)) return this;
        if(!next) return nullptr;
        return next->search_char(sc1);
    }
    LL* find_string(const string& str){// find first sequence of nodes whose string is this
        for(LL* curr=this; curr!=nullptr; curr=curr->next){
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
    bool string_present(const string& str){// check if given string starts here
        LL* temp = this;
        for(auto &ch:str){
            if(temp && temp->c == ch) temp = temp->next;
            else return 0;
        }
        return 1;
    }
    bool str_set_p(const sstr& sstr1){// check previous func for any string of set
        for(auto& str1:sstr1) if(string_present(str1)) return 1;
        return 0;
    }
};
class sequent;
class ListNode;
class proof_tree;
class formula{
    public:
    formula* left;
    formula* right;
    sym symbol;
    double num;
    char V;
    formula(sym symbol=(sym)0, char V='a', formula* left=nullptr, formula* right=nullptr, double num=0){
        this->symbol = symbol;
        this->V = V;
        this->left = left;
        this->right = right;
        this->num = num;
    }
    void detail(const ui& space = 0){
        for(ui i=0; i<space; i++) cout << " ";
        cout << V << " " << symbol << endl;
        if(left) left->detail(space + 1);
        if(right) right->detail(space + 1);
    }
    friend ostream& operator<<(ostream& os, const formula& obj){
        if(obj.symbol == var){
            os << obj.V;
            return os;
        }
        if(obj.symbol == none){
            os << "(" << *obj.right << ")";
            return os;
        }
        if(!obj.right){
            os << " errorA2 ";
            RS
        }
        if(obj.symbol < 14){
            if(obj.symbol == frac) os << "{" << (*obj.right) << "}";
            else os << symToString(obj.symbol) << "(" << *(obj.right) << ")";
            return os;
        }
        if(!obj.left){
            os << " errorA3 ";
            RS
        }
        os << "(" << *(obj.left);
        switch (obj.symbol){
            case sym::plus: os << "+"; break;
            case sym::minus: os << "-"; break;
            case multiply: os << "*"; break;
            case divide: os << "/"; break;
            case sym::exp: os << "^"; break;
            case root: os << " root "; break;
            case sym::log: os << " log to base "; break;
        }
        os << *(obj.right) << ")"; 
        return os;
    }
    ui complexity() const{
        if(symbol == var) return 0;
        if(symbol < 14) return 1 + right->complexity();
        return left->complexity() + right->complexity();
    }
    formula* copy() const{
        formula* L = nullptr;
        formula* R = nullptr;
        if(left) L = left->copy();
        if(right) R = right->copy();
        return new formula(symbol, V, L, R);
    }
    bool LCP();
    pbT Proof();
    void Delete(){
        if(left) left->Delete();
        if(right) right->Delete();
        delete this;
    }
    bool remove_none(){
        if(symbol != none) return 0;
        if(!left){
            cout << " errorN1 ";
            RS
        }
        right = left->right;
        symbol = left->symbol;
        V = left->V;
        formula* temp = left;
        left = temp->left;
        delete temp;
        return 1;
    }
    bool remove_all(){
        bool counter = 0;
        if(left) counter = counter || left->remove_all();
        if(right) counter = counter || right->remove_all();
        counter = counter || remove_none();
        return counter;
    }
    bool operator<(const formula& f2) const{
        if(symbol < f2.symbol) return 1;
        if(symbol > f2.symbol) return 0;
        if(right){
            if(!f2.right){
                cout << " errorA5 ";
                RS
                return 1;
            }
            if(*right < *(f2.left)) return 1;
            if(*(f2,left) < *right) return 0;
        }
        if(left){
            if(!f2.left){
                cout << " errorA4 ";
                RS
                return 0;
            }
            if(*left < *(f2.left)) return 1;
            return 0;
        }
        if(symbol == var) return V < f2.V;
        if(symbol != Num){
            cout << " errorA6 ";
            RS
            return 0;
        }
        return num < f2.num;
    }
    bool operator>=(const formula& f2) const{ return !(*this < f2);}
    bool operator>(const formula& f2) const{ return f2 < *this;}
    bool operator<=(const formula& f2) const{ return !(f2 > *this);}
    bool operator!=(const formula& f2) const{ return (f2 < *this) && (*this < f2);}
    bool operator==(const formula& f2) const{ return !(f2 != *this);}
};
class proof_tree{
    public:
    ui space;
    sequent* sq;
    proof_tree* left;
    proof_tree* right;
    string optional;
    proof_tree(const string& op = "", sequent* sq1 = nullptr, ui s1 = 0, 
        proof_tree* L = nullptr, proof_tree* R = nullptr){
        sq = sq1;
        space = s1;
        left = L;
        right = R;
        optional = op;
    }
    friend ostream& operator<<(ostream& os, const proof_tree& obj);
    void increase_space(ui s1){
        space += s1;
        if(left) left->increase_space(s1);
        if(right) right->increase_space(s1);
    }
    void Delete();
};

// ostream& operator<<(ostream& os, const proof_tree& obj){
//     if(!obj.sq){
//         os << " error20 ";
//         RS
//         return os;
//     }
//     if(obj.left) os << *(obj.left);
//     if(obj.right) os << *(obj.right);
//     for(ui i=0; i<obj.space; i++) os << "    ";
//     os << "Using " << obj.optional << ", " << *(obj.sq) << endl;
//     return os;
// }
// pbT formula::Proof(){
//     ListNode* New = new ListNode(this);
//     sequent* New2 = new sequent(New);
//     pbT result = New2->Proof();
//     proof_tree* start = new proof_tree("Initial Proposition: ", nullptr, 0, result.second);
//     return make_pair(result.first, start);
// }
// void proof_tree::Delete(){
//     if(sq) sq->Delete();
//     if(left) left->Delete();
//     if(right) right->Delete();
//     delete this;
// }
LL* input(){
    char b;
    b = getchar();
    if(b == '\n') return nullptr;
    LL* answer = new LL(b);
    LL* curr = answer;
    b = getchar();
    while(b != '\n'){
        curr = curr->insert(b);
        b = getchar();
    }
    return answer;
}
void rainbowPrint(const string& text){
    int colors[] = {31, 33, 32, 36, 34, 35, 30, 37};  // red, yellow, green, cyan, blue, magenta
    for (size_t i = 0; i < text.size(); ++i) {
        int color = colors[i % 8];
        cout << "\033[1;" << color << "m" << text[i];
    }
    cout << "\033[0m" << endl;
}
formula* parse(LL* str);
formula* parse2(LL* str){
    if(!str) return nullptr; // str should not be empty
    // cout << "String = " << *str << endl;
    sc binary = {'>', '&', '|'};
    // if(str->size() < 2) return nullptr;
    // LL* curr = str->end();
    if(str->c == '-'){
        str = str->Delete();
        return new formula(neg, 'N', nullptr, parse2(str));
    }
    if(str->c != '('){
        if(str->next){
            cout << " errorN2 ";
            RS
        }
        auto temp = str->c;
        str = str->Delete();
        return new formula(var, temp);
    }
    stack<LL*> brackets;
    brackets.push(str);
    LL* curr = str->next;
    if(!curr){
        cout << " errorN3 ";
        RS
        return nullptr;
    }
    while(!brackets.empty()){
        if(!curr){
            cout << " errorN4 ";
            RS
            return nullptr;
        }
        if(curr->c == '(') brackets.push(curr);
        if(curr->c == ')') brackets.pop();
        curr = curr->next;
    }
    if(!curr){
        str = str->Delete();
        str->end()->Delete();
        return parse2(str);
    }
    if(!belongs_to(curr->c, binary)){
        cout << " errorN5 ";
        RS
        return parse(str);
    }
    if(!curr->next){
        cout << " errorN6 ";
        RS
        return parse(str);
    }
    if(curr->next->c != '('){
        cout << " errorN7 ";
        RS
        return parse(str);
    }
    curr->prev->next = nullptr;
    curr->next->prev = nullptr;
    sym sym1;
    switch (curr->c){
        case '&': sym1 = And; break;
        case '|': sym1 = Or; break;
        case '>': sym1 = imply; break;
    }
    formula* f1 = parse2(str);
    formula* f2 = parse2(curr->next);
    delete curr;
    return new formula(sym1, 'j', f1, f2);

    // while(str->c == '(' && str->next->c == '('){
    //     while(curr->c == ')' && curr->prev->c == ')'){
    //         str = str->Delete();
    //         curr->prev->Delete();
    //     }
    // }
}
formula* parse(LL* str){
    if(!str) return nullptr; // str should not be empty
    // cout << "str = " << *str << endl;
    sstr binary = {"+", "-", "*", "/", "^", "root", "log"};
    sstr Sym = {"ln", "sin", "cos", "tan", "asin", "acos", "atan", "sinh", "cosh", "tanh",
        "GIF", "SIF", "frac", "none", "+", "-", "*", "/", "^", "root", "log"};
    sstr except_bracket = {"ln", "sin", "cos", "tan", "asin", "acos", "atan", "sinh", "cosh", "tanh",
        "GIF", "SIF", "frac", "none", "+", "-", "*", "/", "^", "root", "log", "(", ")"};
    sstr brackets_ = {"(", ")"};
    sstr brackets_unary = {"(", ")", "ln", "sin", "cos", "tan", "asin", "acos", "atan", "sinh", "cosh",
        "tanh", "GIF", "SIF", "frac"};
    sstr unary = {"ln", "sin", "cos", "tan", "asin", "acos", "atan", "sinh", "cosh", "tanh",
        "GIF", "SIF", "frac"};
    bool state = 1; // 0 denotes current should be binary while 1 denotes unary or var
    LL* curr = str;
    while(str->c == ' ') str = str->Delete();
    while(curr){// remove whitespaces
        if(curr->c == ' ') curr = curr->Delete();
        else curr = curr->next;
    }
    curr = str;
    if(!str) return nullptr; // str should not be empty
    // cout << "str1 = " << *str << endl; RS
    while(str->str_set_p(binary)){
        if(str->string_present("root")) str = str->Delete(4);
        else if(str->string_present("log")) str = str->Delete(3);
        else str = str->Delete();
    } 
    while(curr){// binary and var should alternate, '-' should come just before var
        // cout << "str1.1 = " << *str << endl; RS
        if(curr->str_set_p(brackets_)){
            curr = curr->next;
            continue;
        }
        if(state){
            if(curr->str_set_p(binary)) curr = curr->Delete();
            else{
                if(curr->c != '-') state = 0;
                curr = curr->next;
            }
            continue;
        }
        if(!belongs_to(curr->c, binary)) curr = curr->Delete();
        else{
            curr = curr->next;
            state = 1;
        }
        // continue;
    }
    // cout << "str2 = " << *str << endl; RS
    if(state){// binary should not come at start or end
        curr = str->end();
        while(belongs_to(curr->c, brackets_unary)) curr = curr->prev;
        curr = curr->Delete();
        while(curr != nullptr){
            if(curr->c == '-') curr = curr->Delete();
            else curr = curr->next;
        }
    }
    // cout << "str3 = " << *str << endl; RS
    if(!str) return nullptr; // str should not be empty
    curr = str->next;
    while(curr){// removing "()" and ")(" substrs
        if(curr->c == '(' && curr->next && curr->next->c == ')'){
            curr = curr->Delete();
            curr = curr->Delete();
            if(!curr) break;
        }
        if(curr->c == ')' && curr->next && curr->next->c == '('){
            curr = curr->Delete();
            curr = curr->Delete();
        } else curr = curr->next;
    }
    if(str->c == '(' && str->next && str->next->c == ')'){
        str = str->Delete();
        str = str->Delete();
    }
    if(str->c == ')' && str->next && str->next->c == '('){
        str = str->Delete();
        str = str->Delete();
    }
    // cout << "str4 = " << *str << endl; RS
    while(str && str->c == ')') str = str->Delete();
    if(!belongs_to(str->c, except_bracket)){
        str->insert_prev('(');
        str->insert(')');
        str = str->prev;
    }
    for(LL* curr=str; curr; curr=curr->next){// enclose variables in brackets
        if(!belongs_to(curr->c, except_bracket)){
            while(curr->next && curr->next->c == '(') curr->next->Delete();
            if(!curr->next || curr->next->c != ')') curr->insert(')');
            while(curr->prev && curr->prev->c == ')') curr->prev->Delete();
            if(!curr->prev || curr->prev->c != '(') curr->insert_prev('(');
            curr = curr->next;
        }
    }
    if(str->prev) str = str->prev;
    // cout << "str5 = " << *str << endl; RS
    for(LL* curr=str; curr; curr=curr->next){// '-' should come just after '(' except start
        if(curr->c == '-'){
            while(curr->prev && curr->prev->c == ')') curr->prev->Delete();
            if(curr->prev && curr->prev->c != '(') curr->insert_prev('(');
        }
    }
    // cout << "str6 = " << *str << endl; RS    
    stack<LL*> brackets;
    for(LL* curr=str; curr; curr=curr->next){// bracket stack should never be face empty pop
        if(curr->c == '(') brackets.push(curr);
        if(curr->c == ')'){
            if(brackets.empty()){
                str->insert_prev('(');
                str = str->prev;
                brackets.push(str->prev);
            }
            brackets.pop();
        }
    }
    // cout << "str7 = " << *str << endl; RS
    curr = str->end();
    while(!brackets.empty()){
        curr->insert(')');
        brackets.pop();
    }
    return parse2(str);
}

int main(){
    
}

// SIMPLIFICATION RULES:-
// assume a,b,c ... are numbers
// assume var1, var2, var3 ... are functions involving variables
// assume A, B, C ... can be both of the above


// a+b, a-b, a*b, a/b, a^b, a root b, a log b should be simplified wherever possible
// // if symbol is unary then left should be nullptr
// A log B should become (ln A) / (ln B)
// 0 * var1 should become 0
// 0 + var1 or 1 * var1 should become var1

// (a * A) / B should become a * (A / B)
// A / (b * B) should become (1/b) * (A / B)
// 
// a * var1 + b * var1 should become (a+b) * var1
// var1 ^ a * var1 ^ b should become var1 ^ (a+b)
// (var2 + var3) * var1 should become var2 * var1 + var3 * var1
// var1 * (var2 + var3) should become var1 * var2 + var1 * var3
// var1 ^ (var2 + var3) should become var1 ^ var2 * var1 ^ var3
// 
// 
// left should be greater than or equal to right if both exist
// ln(var1 ^ var2) should become var2 * ln(var1)

// class ListNode{ // Singly Linked
//     public:
//     formula* a;
//     ListNode* next;
//     ui size() const{
//         if(next) return 1 + next->size();
//         return 1;
//     } 
//     ListNode(formula* a = nullptr, ListNode* next = nullptr){
//         this->a = a;
//         this->next = next;
//     }
//     ui complexity() const{
//         ui answer = a->complexity();
//         if(next) answer += next->a->complexity();
//         return answer;
//     }
//     ListNode* copy() const{
//         formula* a1 = nullptr;
//         if(a) a1 = a->copy();
//         ListNode* n1 = nullptr;
//         if(next) n1 = next->copy();
//         return new ListNode(a1, n1);
//     }
//     friend ostream& operator<<(ostream& os, ListNode& obj){
//         for(lf* l1=&obj; l1!=nullptr; l1=l1->next){
//             if(!l1->a){
//                 os << " error19 ";
//                 RS
//                 return os;
//             }
//             os << *(l1->a) << ",";
//         }
//         return os;
//     }
//     void Delete(){
//         if(next) next->Delete();
//         if(a) a->Delete();
//     }
//     bool remove_all(){
//         bool answer = a->remove_all();
//         if(next) answer = answer || next->remove_all();
//         return answer;
//     }
// };

// class sequent{
//     public:
//     lf* LHS;
//     lf* RHS;
//     sequent(lf* LHS = nullptr, lf* RHS = nullptr){
//         this->LHS = LHS;
//         this->RHS = RHS;
//     }
//     ui complexity() const{ return LHS->complexity() + RHS->complexity();}
//     bool empty() const{ return !(LHS || RHS);}
//     bool valid() const{
//         lf* l1 = LHS;
//         lf* l2 = RHS;
//         while(l1 != nullptr){
//             while(l2 != nullptr){
//                 if(l1->a->symbol == 2 && l1->a->symbol == 2 && l1->a->V == l2->a->V) return 1;
//                 l2 = l2->next;
//             }
//             l2 = RHS;
//             l1 = l1->next;
//         }
//         return 0;
//     }
//     void Delete(){
//         LHS->Delete();
//         RHS->Delete();
//     }
//     friend ostream& operator<<(ostream& os, const sequent& obj){
//         if(obj.LHS) os << *obj.LHS;
//         os << " deduce ";
//         if(obj.RHS) os << *obj.RHS;
//         return os;
//     }
//     bool remove_all(){ return LHS->remove_all() || RHS->remove_all();}
//     void NegR(ListNode* prev){ // prev will be nullptr if 1st node(leftmost) is to be modified
//         lf* curr = RHS;
//         if(prev) curr = prev->next;
//         if(!curr){
//             cout << " error4 ";
//             RS
//             return;
//         }
//         lf* temp = LHS;
//         LHS = curr;
//         if(prev) prev->next = curr->next;
//         else RHS = curr->next;
//         curr->next = temp;
//         if(!LHS->a){
//             cout << " error11 ";
//             RS            
//             return;
//         }
//         if(LHS->a->symbol){
//             cout << " error5 ";
//             RS            
//             return;
//         }
//         formula* temp2 = LHS->a;
//         LHS->a = LHS->a->right;
//         delete temp2; // This step is a proof of the fact that complexity reduces by 1
//     }
//     void NegL(ListNode* prev){ // prev will be nullptr if 1st node(leftmost) is to be modified
//         lf* curr = LHS;
//         if(prev) curr = prev->next;
//         if(!curr){
//             cout << " error6 ";
//             RS            
//             return;
//         }
//         lf* temp = RHS;
//         RHS = curr;
//         if(prev) prev->next = curr->next;
//         else LHS = curr->next;
//         curr->next = temp;
//         if(!RHS->a){
//             cout << " error11 ";
//             RS           
//             return;
//         }
//         if(RHS->a->symbol){
//             cout << " error7 ";
//             RS            
//             return;
//         }
//         formula* temp2 = RHS->a;
//         RHS->a = RHS->a->right;
//         delete temp2; // This step is a proof of the fact that complexity reduces by 1
//     }
//     void ImpR(ListNode* prev){
//         RS
//         lf* curr = RHS;
//         if(prev) curr = prev->next;
//         if(!curr){
//             cout << " error7 "; 
//             RS           
//             return;
//         }
//         lf* temp = LHS;
//         LHS = curr;
//         if(prev) prev->next = curr->next;
//         else RHS = curr->next;
//         curr->next = temp;
//         if(!LHS->a){
//             cout << " error12 ";      
//             RS      
//             return;
//         }
//         if(LHS->a->symbol != 1){
//             cout << " error8 ";            
//             RS
//             return;
//         }
//         formula* temp2 = LHS->a;
//         LHS->a = LHS->a->left;
//         // if(!LHS->a){
//         //     cout << " error13 ";            
//         //     return;
//         // }
//         ListNode* New = new ListNode(temp2->right, RHS);
//         RHS = New;
//         delete temp2;
//     } 
//     sequent* copy() const{
//         lf* L = nullptr;
//         lf* R = nullptr;
//         if(LHS) L = LHS->copy();
//         if(RHS) R = RHS->copy();
//         return new sequent(L, R);
//     }
//     sequent* ImpL(ListNode* prev){
//         lf* curr = LHS;
//         if(prev) curr = prev->next;
//         if(!curr){
//             cout << " error9 ";            
//             RS
//             return nullptr;
//         }
//         if(prev) prev->next = curr->next;
//         else LHS = curr->next;
//         lf* temp = curr;
//         if(!curr->a){
//             cout << " error14 ";            
//             RS
//             return nullptr;
//         }
//         if(curr->a->symbol != 1){
//             cout << " error10 ";            
//             RS
//             return nullptr;
//         }
//         sequent* New = this->copy();
//         formula* temp2 = curr->a;
//         curr->a = temp2->right;
//         curr->next = LHS;
//         LHS = curr;
//         ListNode* New2 = new ListNode(temp2->left, New->RHS);
//         New->RHS = New2;
//         delete temp2;
//         return New;
//     }
//     bool LCP(si color = 30, const ui & space = 0, const string& optional = "Given"){
//         remove_all();
//         if(color == 38) color = 30;
//         cout << "\033[0;" << color << "m";
//         for(ui i=0; i<space; i++) cout << "    ";
//         if(optional != "Given") cout << "Using " << optional << ", ";
//         else cout << "Given, ";
//         cout << "sequent =" << "\033[0m \033[0;" << color+1 << "m" << *this << "\033[0m" << endl;        
//         if(!LHS) return 1;
//         if(!RHS) return 0;
//         if(!RHS->next){
//             if(!RHS->a){
//                 cout << " error15 ";                
//                 RS
//                 return 0;
//             }
//             if(RHS->a->symbol == 0){
//                 NegR(nullptr);
//                 return LCP(color + 2, space + 1, "NegR");
//             }
//             if(RHS->a->symbol == 1){
//                 ImpR(nullptr);
//                 RS
//                 return LCP(color + 2, space + 1, "ImpR");
//             }
//         }
//         ListNode* p = RHS;
//         while(p->next){
//             if(!p->next->a){
//                 cout << " error16 ";                
//                 RS
//                 cout << endl << "sequent = " << *this;
//                 return 0;
//             }
//             if(p->next->a->symbol == 0){
//                 NegR(p);
//                 return LCP(color + 2, space + 1, "NegR");
//             }
//             if(p->next->a->symbol == 1){
//                 ImpR(p);
//                 return LCP(color + 2, space + 1, "ImpR");
//             }
//             p = p->next;
//         }
//         if(!LHS->next){
//             if(!LHS->a){
//                 cout << " error17 ";                
//                 RS
//                 return 0;
//             }
//             if(LHS->a->symbol == 0){
//                 NegL(nullptr);
//                 return LCP(color + 2, space + 1, "NegL");
//             }
//             if(LHS->a->symbol == 1){
//                 sequent* New = ImpL(nullptr);
//                 return LCP(color+2, space+1, "ImpL") && New->LCP(color+2, space+1, "ImpL");
//             }
//         }
//         p = LHS;
//         while(p->next){
//             if(!p->next->a){
//                 cout << " error18 ";                
//                 RS
//                 return 0;
//             }
//             if(p->next->a->symbol == 0){
//                 NegL(p);
//                 return LCP(color + 2, space + 1, "NegL");
//             }
//             if(p->next->a->symbol == 1){
//                 sequent* New = ImpL(p);
//                 return LCP(color+2, space+1, "ImpL") && New->LCP(color+2, space+1, "ImpL");
//             }
//             p = p->next;
//         }
//         return valid();
//     }
//     pbT Proof(si color = 30, const ui & space = 0, const string& optional = "Given"){
//         remove_all();
//         if(color == 38) color = 30;
//         cout << "\033[0;" << color << "m";
//         for(ui i=0; i<space; i++) cout << "    ";
//         if(optional != "Given") cout << "Using " << optional << ", ";
//         else cout << "Given, ";
//         cout << "sequent =" << "\033[0m \033[0;" << color+1 << "m" << *this << "\033[0m" << endl;        
//         if(!LHS) return make_pair(true, nullptr);
//         if(!RHS) return make_pair(false, nullptr);
//         if(!RHS->next){
//             if(!RHS->a){
//                 cout << " error15 ";                
//                 RS
//                 return make_pair(false, nullptr);
//             }
//             if(RHS->a->symbol == 0){
//                 proof_tree* New = new proof_tree("NegR", this->copy());
//                 NegR(nullptr);
//                 pbT result = Proof(color + 2, space + 1, "NegR");
//                 New->space = result.second->space + 1;
//                 New->left = result.second;
//                 return make_pair(result.first, New);
//             }
//             if(RHS->a->symbol == 1){
//                 proof_tree* New = new proof_tree("ImpR", this->copy());
//                 ImpR(nullptr);
//                 RS
//                 pbT result = Proof(color + 2, space + 1, "ImpR");
//                 New->space = result.second->space + 1;
//                 New->left = result.second;
//                 return make_pair(result.first, New);
//             }
//         }
//         ListNode* prev = RHS;
//         while(prev->next){
//             if(!prev->next->a){
//                 cout << " error16 ";                
//                 RS
//                 cout << endl << "sequent = " << *this;
//                 return make_pair(false, nullptr);
//             }
//             if(prev->next->a->symbol == 0){
//                 proof_tree* New = new proof_tree("NegR", this->copy());
//                 NegR(prev);
//                 pbT result = Proof(color + 2, space + 1, "NegR");
//                 New->space = result.second->space + 1;
//                 New->left = result.second;
//                 return make_pair(result.first, New);
//             }
//             if(prev->next->a->symbol == 1){
//                 proof_tree* New = new proof_tree("ImpR", copy());
//                 ImpR(prev);
//                 pbT result = Proof(color + 2, space + 1, "ImpR");
//                 New->space = result.second->space + 1;
//                 New->left = result.second;
//                 return make_pair(result.first, New);
//             }
//             prev = prev->next;
//         }
//         if(!LHS->next){
//             if(!LHS->a){
//                 cout << " error17 ";                
//                 RS
//                 return make_pair(false, nullptr);
//             }
//             if(LHS->a->symbol == 0){
//                 proof_tree* New = new proof_tree("NegL", copy());
//                 NegL(nullptr);
//                 pbT result = Proof(color + 2, space + 1, "NegL");
//                 New->space = result.second->space + 1;
//                 New->left = result.second;
//                 return make_pair(result.first, New);
//             }
//             if(LHS->a->symbol == 1){
//                 proof_tree* New1 = new proof_tree("ImpL", copy());
//                 sequent* New = ImpL(nullptr);
//                 pbT result1 = Proof(color+2, space+1, "ImpL");
//                 pbT result2 = New->Proof(color+2, space+1, "ImpL");
//                 int diff = result1.second->space - result2.second->space;
//                 if(diff > 0) result2.second->increase_space(diff);
//                 else result1.second->increase_space(-diff);
//                 New1->space = result1.second->space + 1;
//                 New1->left = result1.second;
//                 New1->right = result2.second;
//                 return make_pair(result1.first && result2.first, New1);
//             }
//         }
//         prev = LHS;
//         while(prev->next){
//             if(!prev->next->a){
//                 cout << " error18 ";                
//                 RS
//                 return make_pair(false, nullptr);
//             }
//             if(prev->next->a->symbol == 0){
//                 proof_tree* New = new proof_tree("NegL", copy());
//                 NegL(prev);
//                 pbT result = Proof(color + 2, space + 1, "NegL");
//                 New->space = result.second->space + 1;
//                 New->left = result.second;
//                 return make_pair(result.first, New);
//             }
//             if(prev->next->a->symbol == 1){
//                 proof_tree* New1 = new proof_tree("ImpL", copy());
//                 sequent* New = ImpL(prev);
//                 pbT result1 = Proof(color+2, space+1, "ImpL");
//                 pbT result2 = New->Proof(color+2, space+1, "ImpL");
//                 int diff = result1.second->space - result2.second->space;
//                 if(diff > 0) result2.second->increase_space(diff);
//                 else result1.second->increase_space(-diff);
//                 New1->space = result1.second->space + 1;
//                 New1->left = result1.second;
//                 New1->right = result2.second;
//                 return make_pair(result1.first && result2.first, New1);
//             }
//             prev = prev->next;
//         }
//         proof_tree* New = new proof_tree("Axiom", this);
//         return make_pair(valid(), New);
//     }
// };

// bool formula::LCP(){
//     ListNode* New = new ListNode(this);
//     sequent* New2 = new sequent(New);
//     return New2->LCP();
// }

// sequent* parser(LL* string){
//     LL* string2 = string->find_string("deduce");
//     if(!string2){
//         cout << " warningN8 ";
//         // return new sequent(nullptr, new ListNode(parse(string)));
//         string2 = string;
//         string = nullptr;
//     }
//     else for(int i=0; i<6; i++) string2 = string2->Delete();
//     if(string2 && string2->prev) string2->prev->next = nullptr;
//     else string = nullptr;
//     if(string2) string2->prev = nullptr;
//     ListNode *L1=nullptr, *L2=nullptr, *c1=nullptr, *c2 = nullptr;
//     // cout << "string = " << *string << endl;
//     // cout << "string2 = " << *string2 << endl;
//     RS
//     for(LL* curr=string; curr!=nullptr; curr=curr->next){
//         if(curr->c != ',') continue;
//         // cout << "string = " << *string << endl;
//         RS
//         curr = curr->Delete();
//         if(!curr){
//             string = nullptr;
//             break;
//         }
//         curr->prev->next = nullptr;
//         curr->prev = nullptr;
//         if(!L1) L1 = c1 = new ListNode(parse(string));
//         else{
//             c1->next = new ListNode(parse(string));
//             c1 = c1->next;
//         }
//         string = curr;
//     }
//     if(string){
//         if(!L1) L1 = new ListNode(parse(string));
//         else c1->next = new ListNode(parse(string)); 
//     }
//     // cout << "string2 = " << *string2 << endl;
//     for(LL* curr=string2; curr!=nullptr; curr=curr->next){
//         if(curr->c != ',') continue;
//         curr = curr->Delete();
//         if(!curr){
//             string2 = nullptr;
//             break;
//         }
//         curr->prev->next = nullptr;
//         curr->prev = nullptr;
//         if(!L2) L2 = c2 = new ListNode(parse(string2));
//         else{
//             c2->next = new ListNode(parse(string2));
//             c2 = c2->next;
//         }
//         string2 = curr;
//     }
//     if(string2){
//         if(!L2) L2 = new ListNode(parse(string2));
//         else c2->next = new ListNode(parse(string2)); 
//     }
//     // cout << "L1 = " << *L1 << endl;
//     // cout << "L2 = " << *L2 << endl;
//     return new sequent(L1, L2);
// }