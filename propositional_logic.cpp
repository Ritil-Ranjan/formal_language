#include <bits/stdc++.h>
#include <csignal>
using namespace std;
char useless;
#define sym enum connectives
#define lf ListNode
#define ui unsigned int
#define si short int
#define RS useless;
#define pbT pair<bool, proof_tree*>
// raise(SIGTRAP);
sym {neg, imply, var, none, And, Or};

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
    friend ostream& operator<<(ostream& os, const formula& obj){
        RS
        if(obj.symbol == 2){
            os << obj.V;
            return os;
        }
        if(!obj.symbol){
            if(!obj.right){
                os << " error1 " << endl;                
            }
            else{
                os << "-(" << *(obj.right) << ")";
            }
            return os;
        }
        if(!obj.left){
            os << " error2 " << endl;            
        }
        else if(!obj.right){
            os << " error3 " << endl;            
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
};

class ListNode{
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
        for(lf* l1=obj.LHS; l1!=nullptr; l1=l1->next){
            if(!l1->a){
                os << " error19 ";
                RS
                return os;
            }
            os << *(l1->a) << ",";
            RS;
        }
        os << " deduce ";
        for(lf* l2=obj.RHS; l2!=nullptr; l2=l2->next){
            if(!l2->a){
                os << " error20 ";
                RS
                return os;
            }
            os << *(l2->a) << ",";
            RS;
        }
        return os;
    }
    void NegR(ListNode* prev){ // prev will be nullptr if 1st node(leftmost) is to be modified
        lf* curr = RHS;
        if(prev) curr = prev->next;
        if(!curr){
            cout << " error4 ";            
            return;
        }

        lf* temp = LHS;
        LHS = curr;
        if(prev) prev->next = curr->next;
        else RHS = curr->next;
        curr->next = temp;
        if(!LHS->a){
            cout << " error11 ";            
            return;
        }
        if(LHS->a->symbol){
            cout << " error5 ";            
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
            return;
        }
        lf* temp = RHS;
        RHS = curr;
        if(prev) prev->next = curr->next;
        else LHS = curr->next;
        curr->next = temp;
        if(!RHS->a){
            cout << " error11 ";            
            return;
        }
        if(RHS->a->symbol){
            cout << " error7 ";            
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
            return;
        }
        lf* temp = LHS;
        LHS = curr;
        if(prev) prev->next = curr->next;
        else RHS = curr->next;
        curr->next = temp;
        if(!LHS->a){
            cout << " error12 ";            
            return;
        }
        if(LHS->a->symbol != 1){
            cout << " error8 ";            
            return;
        }

        formula* temp2 = LHS->a;
        LHS->a = LHS->a->left;
        if(!LHS->a){
            cout << " error13 ";            
            return;
        }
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
            return nullptr;
        }
        if(prev) prev->next = curr->next;
        else LHS = curr->next;
        lf* temp = curr;
        if(!curr->a){
            cout << " error14 ";            
            return nullptr;
        }
        if(curr->a->symbol != 1){
            cout << " error10 ";            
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
        ListNode* prev = RHS;
        while(prev->next){
            if(!prev->next->a){
                cout << " error16 ";                
                cout << endl << "sequent = " << *this;
                return 0;
            }
            if(prev->next->a->symbol == 0){
                NegR(prev);
                return LCP(color + 2, space + 1, "NegR");
            }
            if(prev->next->a->symbol == 1){
                ImpR(prev);
                return LCP(color + 2, space + 1, "ImpR");
            }
            prev = prev->next;
        }
        if(!LHS->next){
            if(!LHS->a){
                cout << " error17 ";                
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
        prev = LHS;
        while(prev->next){
            if(!prev->next->a){
                cout << " error18 ";                
                return 0;
            }
            if(prev->next->a->symbol == 0){
                NegL(prev);
                return LCP(color + 2, space + 1, "NegL");
            }
            if(prev->next->a->symbol == 1){
                sequent* New = ImpL(prev);
                return LCP(color+2, space+1, "ImpL") && New->LCP(color+2, space+1, "ImpL");
            }
            prev = prev->next;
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

int main(){
    formula* f1 = new formula((sym)2, 'P'); RS
    formula* f2 = new formula((sym)2, 'Q'); RS
    formula* f3 = new formula((sym)2, 'R'); RS
    formula* f4 = f1->copy(); RS
    formula* f5 = f2->copy();RS
    formula* f6 = f3->copy();RS
    formula* f7 = new formula((sym)1, 'A', f1, f2);RS
    formula* f8 = new formula((sym)1, 'B', f5, f6);RS
    formula* f9 = new formula((sym)1, 'C', f4, f3);RS
    ListNode* l2 = new ListNode(f8);RS
    ListNode* l1 = new ListNode(f7, l2);RS
    ListNode* l3 = new ListNode(f9);RS
    sequent* s1 = new sequent(l1, l3);RS
    pbT result = s1->Proof();
    cout << result.first << endl << *(result.second);
    // cout << s1->LCP() << endl;
}

