// LIST OF ERRORS:-
// 21. (formula <<) obj.symbol = none but obj.left = nullptr
// 1. (formula <<) obj.symbol = neg but obj.right = nullptr
// 2. (formula <<) obj.symbol! = (neg or var) but obj.left = nullptr
// 3. (formula <<) obj.symbol! = (neg or var) but obj.right = nullptr
// N1. (formula reomve_none) symbol = none but left = nullptr
// 19. (ListNode <<) l1->a = nullptr
// 4. (sequent NegR) (prev is last node) or (RHS = nullptr)
// 11. (sequent NegR) new LHS->a = nullptr
// 5. (sequent NegR) new LHS->a->symbol! = neg
// 6. (sequent NegL) (prev is last node) or (LHS = nullptr)
// 11. (sequent NegL) new RHS->a = nullptr
// 7. (sequent NegL) new RHS->a->symbol! = neg
// 7. (sequent ImpR) (prev is last node) or (RHS = nullptr)
// 12. (sequent ImpR) new LHS->a = nullptr
// 8. (sequent ImpR) new LHS->a->symbol! = imply
// 9. (sequent ImpL) (prev is last node) or (LHS = nullptr)
// 14. (sequent ImpL) curr->a = nullptr
// 10. (sequent ImpL) curr->a->symbol! = imply
// 15. (sequent LCP and Proof) RHS->a = nullptr
// 16. (sequent LCP and Proof) p->next->a = nullptr where p is RHS or its descendants
// 17. (sequent LCP and Proof) LHS->a = nullptr
// 18. (sequent LCP and Proof) p->next->a = nullptr where p is LHS or its descendants
// 20. (proof_tree <<) obj.sq = nullptr
// N2. (parse) string starts with connective
// N3. (parse) string ends with connective
// N5. (parse) 2 variables come consecutively
// N15. (parse) string starts with '('
// N13. (parse) a connective or '(' comes just before ')'
// N12. (parse) '(' comes just after ')'
// N14. (parse) '&' or '|' or '>' comes just after '('
// N5. (parse) 2 connectives come consecutively
// N4. (parse) more right brackets than left one
// N6. (parse) starting with (var var) or (var bracket)
// N7. (parse) starting with (var '-')
// N8. (parse) not starting with '('
// N8. (parse) bracket stack never gets empty
// N9. (parse) right string does not start with connective
// N10. (parse) right string starts with '-'
// N11. (parse) right string size is 1

#include <bits/stdc++.h>
#include <csignal>
using namespace std;
char useless;
#define sym enum connectives
#define lf ListNode
#define ui unsigned int
#define si short int
#define RS useless = getchar();
#define RS1 useless;
#define RS1 useless;
#define pbT pair<bool, proof_tree*>
#define sc set<char>
// raise(SIGTRAP);
sym {neg, imply, var, none, And, Or};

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
        if(n) n->prev = this;
        prev = p;
        if(p) p->next = this;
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
        c = str[0];
        LL* curr = this;
        for(int i=1; i<str.size(); i++){
            curr = curr->insert(str[i]);
        }
    }
    LL* Delete(){
        LL* answer = next;
        if(prev) prev->next = next;
        if(next) next->prev = prev;
        delete this;
        return answer;
    }
    void Delete_all(){
        if(next) next->Delete_all();
        if(prev) prev->next = nullptr;
        delete this;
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
};
class sequent;
class ListNode;
class proof_tree;
class formula{
    public:
    formula* left;
    formula* right;
    sym symbol;
    char V;
    formula(sym symbol=(sym)0, char V='a', formula* left=nullptr, formula* right=nullptr){
        this->symbol = symbol;
        this->V = V;
        this->left = left;
        this->right = right;
    }
    void detail(const ui& space = 0){
        for(ui i=0; i<space; i++) cout << " ";
        cout << V << endl;
        if(left) left->detail(space + 1);
        if(right) right->detail(space + 1);
    }
    friend ostream& operator<<(ostream& os, const formula& obj){
        if(obj.symbol == 2){
            os << obj.V;
            return os;
        }
        if(obj.symbol == 3){
            if(!obj.left){
                os << " error21 ";
                RS
            }
            os << "(" << *(obj.left) << ")";
            return os;
        }
        if(!obj.symbol){
            if(!obj.right){
                os << " error1 " << endl;
                RS           
            }
            else{
                os << "-(" << *(obj.right) << ")";
            }
            return os;
        }
        if(!obj.left){
            os << " error2 " << endl;            
            RS
        }
        else if(!obj.right){
            os << " error3 " << endl;
            RS
        }
        else os << "(" << *(obj.left) << ")>(" << *(obj.right) << ")"; 
        return os;
    }
    ui complexity() const{
        if(symbol == 2) return 0;
        if(symbol) return 1 + right->complexity();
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
    bool remove_or(){ // (a || b) is same as ((-a) > b) 
        if(symbol != Or) return 0;
        formula* New = new formula(neg, 'N', left);
        symbol = imply;
        left = New;
        return 1;
    }
    bool remove_and(){// (a && b) is same as ( -(a > (-b))) 
        if(symbol != And) return 0;
        formula* New1 = new formula(neg, 'N', right);
        formula* New2 = new formula(imply, 'N', left, New1);
        symbol = neg;
        right = nullptr;
        left = New2;
        return 1;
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
        counter = counter || remove_and();
        counter = counter || remove_or();
        return counter;
    }

};
class ListNode{ // Singly Linked
    public:
    formula* a;
    ListNode* next;
    ui size() const{
        if(next) return 1 + next->size();
        return 1;
    } 
    ListNode(formula* a = nullptr, ListNode* next = nullptr){
        this->a = a;
        this->next = next;
    }
    ui complexity() const{
        ui answer = a->complexity();
        if(next) answer += next->a->complexity();
        return answer;
    }
    ListNode* copy() const{
        formula* a1 = nullptr;
        if(a) a1 = a->copy();
        ListNode* n1 = nullptr;
        if(next) n1 = next->copy();
        return new ListNode(a1, n1);
    }
    friend ostream& operator<<(ostream& os, ListNode& obj){
        for(lf* l1=&obj; l1!=nullptr; l1=l1->next){
            if(!l1->a){
                os << " error19 ";
                RS
                return os;
            }
            os << *(l1->a) << ",";
            RS;
        }
        return os;
    }
    void Delete(){
        if(next) next->Delete();
        if(a) a->Delete();
    }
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
class sequent{
    public:
    lf* LHS;
    lf* RHS;
    sequent(lf* LHS = nullptr, lf* RHS = nullptr){
        this->LHS = LHS;
        this->RHS = RHS;
    }
    ui complexity() const{ return LHS->complexity() + RHS->complexity();}
    bool empty() const{ return !(LHS || RHS);}
    bool valid() const{
        lf* l1 = LHS;
        lf* l2 = RHS;
        while(l1 != nullptr){
            while(l2 != nullptr){
                if(l1->a->symbol == 2 && l1->a->symbol == 2 && l1->a->V == l2->a->V) return 1;
                l2 = l2->next;
            }
            l2 = RHS;
            l1 = l1->next;
        }
        return 0;
    }
    void Delete(){
        LHS->Delete();
        RHS->Delete();
    }
    friend ostream& operator<<(ostream& os, const sequent& obj){
        // for(lf* l1=obj.LHS; l1!=nullptr; l1=l1->next){
        //     if(!l1->a){
        //         os << " error19 ";
        //         RS
        //         return os;
        //     }
        //     os << *(l1->a) << ",";
        //     RS;
        // }
        // os << " deduce ";
        // for(lf* l2=obj.RHS; l2!=nullptr; l2=l2->next){
        //     if(!l2->a){
        //         os << " error20 ";
        //         RS
        //         return os;
        //     }
        //     os << *(l2->a) << ",";
        //     RS;
        // }
        os << *obj.LHS << " deduce " << *obj.RHS;
        return os;
    }
    void NegR(ListNode* prev){ // prev will be nullptr if 1st node(leftmost) is to be modified
        lf* curr = RHS;
        if(prev) curr = prev->next;
        if(!curr){
            cout << " error4 ";
            RS
            return;
        }

        lf* temp = LHS;
        LHS = curr;
        if(prev) prev->next = curr->next;
        else RHS = curr->next;
        curr->next = temp;
        if(!LHS->a){
            cout << " error11 ";
            RS            
            return;
        }
        if(LHS->a->symbol){
            cout << " error5 ";
            RS            
            return;
        }

        formula* temp2 = LHS->a;
        LHS->a = LHS->a->right;
        delete temp2; // This step is a proof of the fact that complexity reduces by 1
    }
    void NegL(ListNode* prev){ // prev will be nullptr if 1st node(leftmost) is to be modified
        lf* curr = LHS;
        if(prev) curr = prev->next;
        if(!curr){
            cout << " error6 ";
            RS            
            return;
        }
        lf* temp = RHS;
        RHS = curr;
        if(prev) prev->next = curr->next;
        else LHS = curr->next;
        curr->next = temp;
        if(!RHS->a){
            cout << " error11 ";
            RS           
            return;
        }
        if(RHS->a->symbol){
            cout << " error7 ";
            RS            
            return;
        }

        formula* temp2 = RHS->a;
        RHS->a = RHS->a->right;
        delete temp2; // This step is a proof of the fact that complexity reduces by 1
    }
    void ImpR(ListNode* prev){
        RS
        lf* curr = RHS;
        if(prev) curr = prev->next;
        if(!curr){
            cout << " error7 "; 
            RS           
            return;
        }
        lf* temp = LHS;
        LHS = curr;
        if(prev) prev->next = curr->next;
        else RHS = curr->next;
        curr->next = temp;
        if(!LHS->a){
            cout << " error12 ";      
            RS      
            return;
        }
        if(LHS->a->symbol != 1){
            cout << " error8 ";            
            RS
            return;
        }

        formula* temp2 = LHS->a;
        LHS->a = LHS->a->left;
        // if(!LHS->a){
        //     cout << " error13 ";            
        //     return;
        // }
        ListNode* New = new ListNode(temp2->right, RHS);
        RHS = New;
        delete temp2;
    } 
    sequent* copy() const{
        lf* L = nullptr;
        lf* R = nullptr;
        if(LHS) L = LHS->copy();
        if(RHS) R = RHS->copy();
        return new sequent(L, R);
    }
    sequent* ImpL(ListNode* prev){
        lf* curr = LHS;
        if(prev) curr = prev->next;
        if(!curr){
            cout << " error9 ";            
            RS
            return nullptr;
        }
        if(prev) prev->next = curr->next;
        else LHS = curr->next;
        lf* temp = curr;
        if(!curr->a){
            cout << " error14 ";            
            RS
            return nullptr;
        }
        if(curr->a->symbol != 1){
            cout << " error10 ";            
            RS
            return nullptr;
        }
        sequent* New = this->copy();

        formula* temp2 = curr->a;
        curr->a = temp2->right;
        curr->next = LHS;
        LHS = curr;

        ListNode* New2 = new ListNode(temp2->left, New->RHS);
        New->RHS = New2;
        delete temp2;
        return New;
    }
    bool LCP(si color = 30, const ui & space = 0, const string& optional = "Given"){
        if(color == 38) color = 30;
        cout << "\033[0;" << color << "m";
        for(ui i=0; i<space; i++) cout << "    ";
        if(optional != "Given") cout << "Using " << optional << ", ";
        else cout << "Given, ";
        cout << "sequent =" << "\033[0m \033[0;" << color+1 << "m" << *this << "\033[0m" << endl;        
        if(!LHS) return 1;
        if(!RHS) return 0;
        if(!RHS->next){
            if(!RHS->a){
                cout << " error15 ";                
                RS
                return 0;
            }
            if(RHS->a->symbol == 0){
                NegR(nullptr);
                return LCP(color + 2, space + 1, "NegR");
            }
            if(RHS->a->symbol == 1){
                ImpR(nullptr);
                RS
                return LCP(color + 2, space + 1, "ImpR");
            }
        }
        ListNode* p = RHS;
        while(p->next){
            if(!p->next->a){
                cout << " error16 ";                
                RS
                cout << endl << "sequent = " << *this;
                return 0;
            }
            if(p->next->a->symbol == 0){
                NegR(p);
                return LCP(color + 2, space + 1, "NegR");
            }
            if(p->next->a->symbol == 1){
                ImpR(p);
                return LCP(color + 2, space + 1, "ImpR");
            }
            p = p->next;
        }
        if(!LHS->next){
            if(!LHS->a){
                cout << " error17 ";                
                RS
                return 0;
            }
            if(LHS->a->symbol == 0){
                NegL(nullptr);
                return LCP(color + 2, space + 1, "NegL");
            }
            if(LHS->a->symbol == 1){
                sequent* New = ImpL(nullptr);
                return LCP(color+2, space+1, "ImpL") && New->LCP(color+2, space+1, "ImpL");
            }
        }
        p = LHS;
        while(p->next){
            if(!p->next->a){
                cout << " error18 ";                
                RS
                return 0;
            }
            if(p->next->a->symbol == 0){
                NegL(p);
                return LCP(color + 2, space + 1, "NegL");
            }
            if(p->next->a->symbol == 1){
                sequent* New = ImpL(p);
                return LCP(color+2, space+1, "ImpL") && New->LCP(color+2, space+1, "ImpL");
            }
            p = p->next;
        }
        return valid();
    }
    pbT Proof(si color = 30, const ui & space = 0, const string& optional = "Given"){
        if(color == 38) color = 30;
        cout << "\033[0;" << color << "m";
        for(ui i=0; i<space; i++) cout << "    ";
        if(optional != "Given") cout << "Using " << optional << ", ";
        else cout << "Given, ";
        cout << "sequent =" << "\033[0m \033[0;" << color+1 << "m" << *this << "\033[0m" << endl;        
        if(!LHS) return make_pair(true, nullptr);
        if(!RHS) return make_pair(false, nullptr);
        if(!RHS->next){
            if(!RHS->a){
                cout << " error15 ";                
                RS
                return make_pair(false, nullptr);
            }
            if(RHS->a->symbol == 0){
                proof_tree* New = new proof_tree("NegR", this->copy());
                NegR(nullptr);
                pbT result = Proof(color + 2, space + 1, "NegR");
                New->space = result.second->space + 1;
                New->left = result.second;
                return make_pair(result.first, New);
            }
            if(RHS->a->symbol == 1){
                proof_tree* New = new proof_tree("ImpR", this->copy());
                ImpR(nullptr);
                RS
                pbT result = Proof(color + 2, space + 1, "ImpR");
                New->space = result.second->space + 1;
                New->left = result.second;
                return make_pair(result.first, New);
            }
        }
        ListNode* prev = RHS;
        while(prev->next){
            if(!prev->next->a){
                cout << " error16 ";                
                RS
                cout << endl << "sequent = " << *this;
                return make_pair(false, nullptr);
            }
            if(prev->next->a->symbol == 0){
                proof_tree* New = new proof_tree("NegR", this->copy());
                NegR(prev);
                pbT result = Proof(color + 2, space + 1, "NegR");
                New->space = result.second->space + 1;
                New->left = result.second;
                return make_pair(result.first, New);
            }
            if(prev->next->a->symbol == 1){
                proof_tree* New = new proof_tree("ImpR", copy());
                ImpR(prev);
                pbT result = Proof(color + 2, space + 1, "ImpR");
                New->space = result.second->space + 1;
                New->left = result.second;
                return make_pair(result.first, New);
            }
            prev = prev->next;
        }
        if(!LHS->next){
            if(!LHS->a){
                cout << " error17 ";                
                RS
                return make_pair(false, nullptr);
            }
            if(LHS->a->symbol == 0){
                proof_tree* New = new proof_tree("NegL", copy());
                NegL(nullptr);
                pbT result = Proof(color + 2, space + 1, "NegL");
                New->space = result.second->space + 1;
                New->left = result.second;
                return make_pair(result.first, New);
            }
            if(LHS->a->symbol == 1){
                proof_tree* New1 = new proof_tree("ImpL", copy());
                sequent* New = ImpL(nullptr);
                pbT result1 = Proof(color+2, space+1, "ImpL");
                pbT result2 = New->Proof(color+2, space+1, "ImpL");
                int diff = result1.second->space - result2.second->space;
                if(diff > 0) result2.second->increase_space(diff);
                else result1.second->increase_space(-diff);
                New1->space = result1.second->space + 1;
                New1->left = result1.second;
                New1->right = result2.second;
                return make_pair(result1.first && result2.first, New1);
            }
        }
        prev = LHS;
        while(prev->next){
            if(!prev->next->a){
                cout << " error18 ";                
                RS
                return make_pair(false, nullptr);
            }
            if(prev->next->a->symbol == 0){
                proof_tree* New = new proof_tree("NegL", copy());
                NegL(prev);
                pbT result = Proof(color + 2, space + 1, "NegL");
                New->space = result.second->space + 1;
                New->left = result.second;
                return make_pair(result.first, New);
            }
            if(prev->next->a->symbol == 1){
                proof_tree* New1 = new proof_tree("ImpL", copy());
                sequent* New = ImpL(prev);
                pbT result1 = Proof(color+2, space+1, "ImpL");
                pbT result2 = New->Proof(color+2, space+1, "ImpL");
                int diff = result1.second->space - result2.second->space;
                if(diff > 0) result2.second->increase_space(diff);
                else result1.second->increase_space(-diff);
                New1->space = result1.second->space + 1;
                New1->left = result1.second;
                New1->right = result2.second;
                return make_pair(result1.first && result2.first, New1);
            }
            prev = prev->next;
        }
        proof_tree* New = new proof_tree("Axiom", this);
        return make_pair(valid(), New);
    }
};

ostream& operator<<(ostream& os, const proof_tree& obj){
    if(!obj.sq){
        os << " error20 ";
        RS
        return os;
    }
    if(obj.left) os << *(obj.left);
    if(obj.right) os << *(obj.right);
    for(ui i=0; i<obj.space; i++) os << "    ";
    os << "Using " << obj.optional << ", " << *(obj.sq) << endl;
    return os;
}
bool formula::LCP(){
    ListNode* New = new ListNode(this);
    sequent* New2 = new sequent(New);
    return New2->LCP();
}
pbT formula::Proof(){
    ListNode* New = new ListNode(this);
    sequent* New2 = new sequent(New);
    pbT result = New2->Proof();
    proof_tree* start = new proof_tree("Initial Proposition: ", nullptr, 0, result.second);
    return make_pair(result.first, start);
}
void rainbowPrint(const string& text){
    int colors[] = {31, 33, 32, 36, 34, 35, 30, 37};  // red, yellow, green, cyan, blue, magenta
    for (size_t i = 0; i < text.size(); ++i) {
        int color = colors[i % 8];
        cout << "\033[1;" << color << "m" << text[i];
    }
    cout << "\033[0m" << endl;
}
void proof_tree::Delete(){
    if(sq) sq->Delete();
    if(left) left->Delete();
    if(right) right->Delete();
    delete this;
}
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
formula* parse(LL* string){
    if(!string) return nullptr; // string should not be empty
    cout << "string = " << *string << endl;
    sc Sym0 = {'>', '&', '|'};
    sc Sym = {'-', '>', '&', '|'};
    sc Sym2 = {'-', '>', '&', '|', '(', ')'};
    if(belongs_to(string->c, Sym) || string->c == ')'){ // string should not start with connective or ')'
        cout << " warningN2 ";
        RS
        string = string->Delete();
        if(!string) return nullptr; // string should not be empty
    }
    LL* curr = string->end();
    if(belongs_to(curr->c, Sym) || curr->c == '('){ // string should not end with connective or '('
        cout << " warningN3 ";
        RS
        curr->Delete();
        if(!string) return nullptr; // string should not be empty
    }
    curr = string;
    while(curr){ // string should not contain blank spaces
        if(curr->c == ' ') curr = curr->Delete();
        else curr = curr->next;
    }
    if(!string) return nullptr; // string should not be empty
    for(curr=string; curr->next!=nullptr; curr=curr->next){// no 2 variables should come consecutively
        if(!belongs_to(curr->c, Sym2)){
            if(!belongs_to(curr->next->c, Sym2)){
                cout << " warningN5 ";
                RS
                curr = curr->Delete();
                curr = curr->prev;
            }
        }
    }
    for(curr=string; curr!=nullptr; curr=curr->next){// negation should come just after left bracket except starting
        if(curr->c == '-') if((curr->prev) && (curr->prev->c != '(')){
            curr->insert_prev('(');
        }
    }
    for(curr=string; curr!=nullptr; curr=curr->next){// variables should be enclosed in brackets
        if(!belongs_to(curr->c, Sym2)){
            if(!curr->prev || curr->prev->c != '('){
                curr->insert(')');
                curr->insert_prev('(');
            }
            if(!curr->next || curr->next->c != ')'){
                curr->insert(')');
                curr->insert_prev('(');
            }
        }
    }
    for(curr=string; curr!=nullptr; curr=curr->next){// ')' should not come just after connective or '('
        if(curr->c == ')'){
            if(!curr->prev){
                cout << " errorN15 ";
                RS
                curr->Delete();
                return parse(string);
            }
            if(belongs_to(curr->prev->c, Sym)){
                cout << " warningN13 ";
                RS
                curr->prev->Delete();
            }
            if(curr->prev->c == '('){
                cout << "warningN13 ";
                RS
                curr->prev->Delete();
                curr = curr->Delete();
                if(!curr) return parse(string);
                else curr = curr->prev;
            }
        }
    }
    if(!string) return nullptr; // string should not be empty
    for(curr=string; curr->next!=nullptr; curr=curr->next){// there should be no ")("
        if(curr->c == ')' && curr->next->c == '('){
            cout << " warningN12 ";
            RS
            curr = curr->Delete();
            curr = curr->Delete()->prev;
        }
    }
    if(!string) return nullptr; // string should not be empty
    for(curr=string; curr->next!=nullptr; curr=curr->next){// '&' or '|' or '>' should not come just after '('
        if(curr->c == '('){
            if(belongs_to(curr->next->c, Sym)){
                if(curr->next->c != '-'){
                    cout << " warningN14 ";
                    RS
                    curr->next->Delete();
                }
            }
        }
    }
    for(curr=string; curr!=nullptr; curr=curr->next){// no 2 connectives should come alternately except x(-
        if(belongs_to(curr->c, Sym)) if(curr->next){
            if(belongs_to(curr->next->c, Sym)){
                cout << " errorN5 ";
                RS
                curr = curr->Delete();
                curr = curr->prev;
                continue;
            }
            if(curr->next->next){
                if(belongs_to(curr->next->next->c, Sym)){
                    if(curr->next->next->c != '-'){
                        if(curr->next->c != '(') continue;
                    }
                    curr = curr->insert('(');
                }
            }
        }
    }
    stack<LL*> bracket;
    for(curr = string; curr != nullptr; curr = curr->next){// building stack for brackets
        if(curr->c == '(') bracket.push(curr);
        if(curr->c == ')'){
            if(bracket.empty()){
                cout << " errorN4 ";
                RS
                string = new LL('(', nullptr, string);
                bracket.push(string);
            }
            bracket.pop();
        }
    }
    curr = string->end(); // Checking the difference in number of brackets
    while(!bracket.empty()){// Adding right brackets at end till it matches
        curr = curr->insert(')');
        bracket.pop();
    }
    if(string->c == '('){// if starting and ending with brackets then remove them
        string = string->Delete();
        curr->Delete();
        return parse(string);
    }
    if(string->c == '-'){// if starting with - then remove it
        string = string->Delete();
        formula* New = parse(string);
        return new formula(neg, 'B', New);
    }
    if(!string->next){ // string should have atleast 2 elements
        formula* answer = new formula(var, string->c);
        string->Delete();
        return answer;
    }
    if(!belongs_to(string->c, Sym2)){// if starting with variable then remove it and next connective
        if(!belongs_to(string->next->c, Sym)){
            cout << " errorN6 ";
            RS
            string = string->Delete();
            return parse(string);
        }
        if(string->next->c == '-'){
            cout << " errorN7 ";
            RS
            string = string->Delete();
            return parse(string);
        }
        sym temp2;
        if(string->next->c == '&') temp2 = And;
        if(string->next->c == '|') temp2 = Or;
        if(string->next->c == '>') temp2 = imply;
        LL* temp = string->next->next;
        temp->prev = nullptr;
        string->next->next = nullptr;
        formula* New = parse(temp);
        formula* answer = new formula(temp2, 'B', new formula(var, string->c), New);
        string->Delete_all();
        return answer;
    }
    if(string->c != '('){
        cout << " errorN8 ";
        RS
        return parse(string);
    }
    bracket.push(string);
    curr = string->next;
    if(!string->next){ // string should have atleast 2 elements
        formula* answer = new formula(var, string->c);
        string->Delete();
        return answer;
    }
    while(!bracket.empty()){// finding a place in the string where stack is empty
        if(curr->c == '(') bracket.push(curr);
        if(curr->c == ')') bracket.pop();
        curr = curr->next;
        if(!curr){
            cout << " errorN8 ";
            RS
            return parse(string);
        }
    }
    if(!belongs_to(curr->c, Sym)){
        cout << " errorN9 ";
        RS
        return parse(string);
    }
    if(curr->c == '-'){
        cout << " errorN10 ";
        RS
        return parse(string);
    }
    if(!curr->next){
        cout << " errorN11 ";
        RS
        return parse(string);
    }
    LL* New2 = curr->next;
    curr->prev->next = nullptr;
    curr->prev = nullptr;
    curr->next = nullptr;
    New2->prev = nullptr;
    formula* first = parse(string);
    formula* second = parse(New2);
    sym temp2;
    if(curr->c == '&') temp2 = And;
    if(curr->c == '|') temp2 = Or;
    if(curr->c == '>') temp2 = imply;
    formula* answer = new formula(temp2, 'B', first, second);
    delete curr;
    return answer;
}

int main(){
    // formula* f1 = new formula((sym)2, 'P'); RS
    // formula* f2 = new formula((sym)2, 'Q'); RS
    // formula* f3 = new formula((sym)2, 'R'); RS
    // formula* f4 = f1->copy(); RS
    // formula* f5 = f2->copy();RS
    // formula* f6 = f3->copy();RS
    // formula* f7 = new formula((sym)1, 'A', f1, f2);RS
    // formula* f8 = new formula((sym)1, 'B', f5, f6);RS
    // formula* f9 = new formula((sym)1, 'C', f4, f3);RS
    // ListNode* l2 = new ListNode(f8);RS
    // ListNode* l1 = new ListNode(f7, l2);RS
    // ListNode* l3 = new ListNode(f9);RS
    // sequent* s1 = new sequent(l1, l3);RS
    // pbT result = s1->Proof();
    // cout << result.first << endl << *(result.second);

    LL* str = new LL("(P)>(Q)");
    cout << "str = " << *str << " having size = " << str->size() << endl;
    formula* f10 = parse(str);
    cout << "formula = " << *f10 << endl;
    // cout << "having complexity " << f10->complexity() << endl;
    // cout << "detail = ";
    // f10->detail();
    // cout << s1->LCP() << endl;
}