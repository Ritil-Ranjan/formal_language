#include <iostream>
#include <set>

using namespace std;

#define si short int
#define ll long long
#define sS_ set<Set*>

union data {
    int i;
    float f;
    double d;
    si s;
    ll l;
    bool b;
    char c;
};

class Set {
public:
    bool not_set;
    data d1;
    sS_ elements;

    Set(const data& d1 = {0}) : not_set(true), d1(d1){}
    Set(const Set& s1){ elements.insert(new Set(s1));}
    void insert(const Set& s1){ elements.insert(new Set(s1));}
    void erase(const Set& s1){ elements.erase(new Set(s1));}
    void clear(){ elements.clear();}
    void operator=(const Set& s1){ 
        elements.clear();
        not_set = 0;
        elements.insert(new Set(s1));
    }
    void operator=(const data& d1){ 
        elements.clear();
        not_set = 1;
        this->d1 = d1;
    }
    
    Set operator+(const Set& s1) const{
        Set result;
        result.elements.insert(new Set(*this));
        result.elements.insert(new Set(s1));
        return result;
    }
    Set operator-(const Set& s1) const{
        Set result;
        result.elements.insert(new Set(*this));
        result.elements.erase(new Set(s1));
        return result;
    }
    Set operator*(const Set& s1) const{
        Set result;
        for(auto i : elements){
            for(auto j : s1.elements){
                result.elements.insert(new Set(*i + *j));
            }
        }
        return result;
    }

    Set intersection(const Set& s1) const{
        Set result;
        for(auto i : elements){
            for(auto j : s1.elements){
                result.elements.insert(new Set(*i * *j));
            }
        }
        return result;
    }

    Set power_set() const{
        Set result;
        result.elements.insert(new Set());
        for(auto i : elements){
            for(auto j : result.elements){
                result.elements.insert(new Set(*i + *j));
            }
        }
        return result;
    }

    bool check_subset(const Set& s1) const{
        for(auto i : s1.elements){
            if(elements.find(new Set(*i)) == elements.end()) return 0;
        }
        return 1;
    }

    bool check_superset(const Set& s1) const{
        for(auto i : elements){
            if(s1.elements.find(new Set(*i)) == s1.elements.end()) return 0;
        }
        return 1;
    }

    bool operator==(const Set& s1) const{
        return not_set == s1.not_set && d1.i == s1.d1.i && elements == s1.elements;
    }

    bool operator!=(const Set& s1) const{
        return not_set != s1.not_set || d1.i != s1.d1.i || elements != s1.elements;
    }

    bool operator>(const Set& s1) const{
        return not_set > s1.not_set || d1.i > s1.d1.i || elements > s1.elements;
    }

    bool operator>=(const Set& s1) const{
        return not_set >= s1.not_set || d1.i >= s1.d1.i || elements >= s1.elements;
    }

    bool operator<(const Set& s1) const{
        return not_set < s1.not_set || d1.i < s1.d1.i || elements < s1.elements;
    }

    bool operator<=(const Set& s1) const{
        return not_set <= s1.not_set || d1.i <= s1.d1.i || elements <= s1.elements;
    }

    ~Set(){ clear();}

    friend ostream& operator<<(ostream& os, const Set& s1){
        if(s1.not_set) os << s1.d1.i;
        else{
            os << "{";
            for(auto i : s1.elements){
                os << *i << ", ";
            }
            os << "}";
        }
        return os;
    }

    friend istream& operator>>(istream& is, Set& s1){
        s1.clear();
        char c;
        is >> c;
        if(c == '{'){
            s1.not_set = 0;
            while(c != '}'){
                Set temp;
                is >> temp;
                s1.elements.insert(new Set(temp));
                is >> c;
            }
        }
        else{
            s1.not_set = 1;
            is.putback(c);
            is >> s1.d1.i;
        }
        return is;
    }

    void operator+=(const Set& s1){
        elements.insert(new Set(s1));
    }

    void operator-=(const Set& s1){
        elements.erase(new Set(s1));
    }

    Set maximal_proper_subsets() const{
        Set result;
        for(auto i : elements){
            Set temp;
            temp.elements.insert(new Set(*i));
            for(auto j : elements){
                if(i == j) continue;
                temp.elements.insert(new Set(*j));
            }
            result.elements.insert(new Set(temp));
        }
        return result;
    }

    Set minimal_proper_supersets() const{
        Set result;
        for(auto i : elements){
            Set temp;
            temp.elements.insert(new Set(*i));
            for(auto j : elements){
                if(i == j) continue;
                temp.elements.insert(new Set(*j));
            }
            result.elements.insert(new Set(temp));
        }
        return result;
    }

    Set complement() const{
        Set result;
        for(auto i : elements){
            result.elements.insert(new Set(*i));
        }
        return result;
    }

    Set operator~() const{
        return complement();
    }

    Set operator^(const Set& s1) const{
        return intersection(s1);
    }

    Set set_union(){
        Set result;
        for(auto i : elements){
            result.elements.insert(new Set(*i));
        }
        return result;
    }

    Set supremum(const Set& s1) const{
        Set result;
        for(auto i : elements){
            for(auto j : s1.elements){
                result.elements.insert(new Set(*i + *j));
            }
        }
        return result;
    }

    Set infimum(const Set& s1) const{
        Set result;
        for(auto i : elements){
            for(auto j : s1.elements){
                result.elements.insert(new Set(*i * *j));
            }
        }
        return result;
    }

    
};

int main() {
    set<int> temp;
    temp.clear();
    return 0;
}
