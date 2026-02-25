#include <bits/stdc++.h>
#include "unbounded.h"
using namespace std;
#define sym enum connectives
sym {neg, imply, ato, uni, exi};
enum type{empty, specification, Pair, Union, power, infinity, choice, substitution, Var};
enum Rel{belong, Equal, subset, superset};
#define sc set<char>
#define sw set<whole>
whole var_num = 0;

class formula;
class Set;
class relation{
    public:
    const Set *const s1, *const s2;
    const Rel symbol;// 0 for belongs to, 1 for equal to, 
    friend ostream& operator<<(ostream& os, const relation& obj){
        if(!obj.s1) throw "relation has s1 = nullptr";
        if(!obj.s2) throw "relation has s2 = nullptr";
        os << *(obj.s1) << " ";
        switch(obj.symbol){
            case belong: os << "belong"; break;
            case Equal: os << "equal"; break;
            case subset: os << "subset"; break;
            case superset: os << "superset"; break;
        }
        os << " " << *(obj.s2);
    }
    ~relation(){
        if(s1) delete s1;
        if(s2) delete s2;
    }
    relation(const Rel symbol = belong, const Set* const s1 = nullptr, const Set* const s2 = nullptr):
    symbol(symbol), s1(s1), s2(s2){}
    relation* copy() const{
        Set* S1 = nullptr;
        Set* S2 = nullptr;
        if(s1) S1 = s1->copy();
        if(s2) S2 = s2->copy();
        return new relation(symbol, S1, S2);
    }
};
class Set{
    public:
    const type t;
    const Set* const s1;// for Pair
    const Set* const s2;// for specification, Pair, Union, power, choice, substitution
    const formula* const f;// for specification and substitution
    const whole var;
    Set(const type t, const Set* const s2 = nullptr, const Set* const s1 = nullptr, const 
        formula* const f = nullptr, const whole var): t(t), s2(s2), s1(s1), f(f), var(var){}
    Set(): t(Var), var(++var_num), s1(nullptr), s2(nullptr), f(nullptr){}
    Set(const Set& s3): t(s3.t), s1(s3.s1), s2(s3.s2), f(s3.f), var(s3.var){}
    Set(const Set* const s3): t(s3->t), s1(s3->s1), s2(s3->s2), f(s3->f), var(s3->var){}
    friend ostream& operator<<(ostream& os, const Set& obj){
        os << obj.t;
        os << "(";
        switch(obj.t){
            case infinity:
            case empty: break;
            case Var:
                if(!obj.var) throw "variable set has var = 0";
                os << obj.var << " ";
                break;
            case Pair:
                if(!obj.s1) throw "Pair set has s1 = nullptr";
                if(!obj.s2) throw "Pair set has s2 = nullptr";
                os << *(obj.s1) << " " << *(obj.s2);
                break;
            case substitution: if(!obj.f) throw "substitution set has f = nullptr";
            case specification:
                if(!obj.f) throw "specification set has f = nullptr";
                os << *(obj.f) << " ";
            default:
                if(!obj.s2) throw "default set has s2 = nullptr";
                os << *(obj.s2);
        }
        os << ")";
        return os;
    }
    Set* copy() const{
        Set* S1 = nullptr;
        Set* S2 = nullptr;
        formula* F = nullptr;
        if(s1) S1 = s1->copy();
        if(s2) S2 = s2->copy();
        if(f) F = f->copy();
        return new Set(t, S1, S2, F, var);
    }
    ~Set(){
        if(s1) delete s1;
        if(s2) delete s2;
        if(f) delete f;
    }
    whole complexity() const{
        switch(t){
            case empty: return 0;
            case specification: return s2->complexity() + 1;
            case Pair: return s1->complexity() + s2->complexity() + 1;
            case Union: return s2->complexity() + 1;
            case power: return s2->complexity() + 1;
            case infinity: return 1;
            case choice: return s2->complexity() + 1;
            case substitution: return s2->complexity() + 1;
        }
    }
    Set* set_union(const Set* const s3) const{
        Set* s4 = new Set(Pair, this, s3);
        return new Set(Union, s4);
    }
    bool belong(const Set* other) const{
        switch(other->t){
            case empty: return false;
            case specification: 
        }
    }
    bool subset(const Set* other) const{

    }
    bool superset(const Set* other) const{ return other->subset(this);}
    bool equal(const Set* other) const{ return other->subset(this) && subset(other);}
    sw varset() const{
        switch(t){
            case empty:
            case infinity: return {};
            case Var: return {var};
            case Union:
            case power:
            case choice: 
                if(!s2) throw "default set has s2 = nullptr";
                return s2->varset();
            case Pair:{
                if(!s1) throw "Pair set has s1 = nullptr";
                sw answer = s2->varset();
                sw temp = s1->varset();
                for(auto& w:temp) answer.insert(w);
                return answer;
            }
            default:

        }
    }

};
class formula{
    public:
    const formula* const left;
    const formula* const right;
    const sym symbol;
    const relation* const r;
    const Set* const S;
    const whole var;
    formula(sym symbol=(sym)0, const relation* r=nullptr, const formula* left=nullptr,
    const formula* right=nullptr, const Set* const S = nullptr, const whole& var = 0):
    symbol(symbol), r(r), left(left), right(right), S(S), var(var){}
    void detail(const whole& space = 0) const{
        for(whole i=0; i<space; i++) cout << " ";
        cout << symbol << " " << var << " " << endl;
        if(r) cout << "(" << *r << ")" << endl;
        if(S) cout << "{" << *S << "}" << endl;
        if(left) left->detail(space + 1);
        if(right) right->detail(space + 1);
    }
    friend ostream& operator<<(ostream& os, const formula& obj){
        switch(obj.symbol){
            case neg:
                if(!obj.right) throw "negation formula has right = nullptr";
                os << "-(" << *(obj.right) << ")";
                return os;
            case imply:
                if(!obj.right) throw "imply formula has right = nullptr";
                if(!obj.left) throw "imply formula has left = nullptr";
                os << "(" << *(obj.left) << ")>(" << *(obj.right) << ")"; 
                return os;
            case ato:
                if(!obj.r) throw "atomic formula has r = nullptr";
                os << "(" << *(obj.r) << ")";
                return os;
            default:
                if(!obj.right) throw "default formula has right = nullptr";
                if(!obj.S) throw "default formula has S = nullptr";
                if(!obj.var) throw "default formula has var = 0";
                if(obj.symbol == uni) os << "for all ";
                else os << "there exists ";
                os << obj.var << " belongs to " << *(obj.S) << " such that " << *(obj.right);
                return os;
        }
    }
    whole complexity() const{
        if(symbol == ato) return 0;
        if(symbol != imply) return right->complexity() + 1;
        return left->complexity() + right->complexity();
    }
    formula* copy() const{
        formula* Left = nullptr;
        formula* Right = nullptr;
        Set* S1 = nullptr;
        relation* r1 = nullptr;
        if(left) Left = left->copy();
        if(right) Right = right->copy();
        if(S) S1 = S->copy();
        if(r) r1 = r->copy();
        return new formula(symbol, r1, Left, Right, S1);
    }
    ~formula(){
        if(left) delete left;
        if(right) delete right;
        if(S) delete S;
        if(r) delete r;
    }
    sc charset() const{
        if(symbol == var) return {V};
        sc answer = right->charset();
        if(symbol == neg) return answer;
        if(symbol == imply){
            sc temp = left->charset();
            for(auto& ch:temp) answer.insert(ch);
            return answer;
        }
        if(answer.find(V) == answer.end()) throw "variable not present in right of default formula";
        answer.erase(V);
        return answer;
    }
};

int main(){
    
    return 0;
}