#include <iostream>
#include <set>
using namespace std;
char useless;

#define si short int
#define ll long long
#define sS_ set <Set*>
#define pS_S_ pair <Set*, Set*>

class Set{
    public:
    sS_ e;
    Set(){};
    Set(const Set& s1){ for(auto s2:s1.e) insert(*s2);}

    bool empty() const{ return e.empty();}
    decltype(e.begin()) begin() const{ return e.begin();}
    decltype(e.end()) end() const{ return e.end();}
    bool operator<(const Set& s2) const{
        cout << "< check1" << endl;
        cout << "set = " << *this << endl;
        cout << "set = " << s2 << endl;
        useless = getchar();
        if(s2.empty()) return 0;
        if(empty()) return 1;
        auto it2 = s2.begin();
        auto it1 = begin();
        while(it1 != end() && it2 != s2.end()){
            if(**it1 < **it2) return 1;
            if(**it2 < **it1) return 0;
            it1++;
            it2++;
        }
        if(it2 == end()) return 0;
        return 1;
    }
    bool operator>=(const Set& s2) const{ return !(*this < s2);}
    bool operator==(const Set& s2) const{ return *this >= s2 && s2 >= *this;}
    bool operator!=(const Set& s2) const{ return *this > s2 || s2 > *this;}
    bool operator<=(const Set& s2) const{ return s2 >= *this;}
    bool operator>(const Set& s2) const{ return s2 < *this;}

    Set* find(const Set& s2) const{
        cout << "find check1" << endl;
        cout << "set = " << *this << endl;
        cout << "set = " << s2 << endl;
        useless = getchar();
        for(auto& s3:e) if(s2 == *s3) return s3;
        return nullptr;
    }
    bool subset(const Set& s2) const{ // lesser time complexity algorithm
        if(empty()) return 1;
        if(s2.empty()) return 0;
        auto it2 = s2.begin();
        for(auto it1:e){        
            while(*it1 != **it2){
                it2++;
                if(it2 == s2.end()) return 0;
            }
        }
        return 1;
    }
    bool insert(const Set& s2){
        cout << "insert check1" << endl;
        cout << "set = " << *this << endl;
        cout << "set = " << s2 << endl;
        useless = getchar();
        if(find(s2)) return 0;
        Set* s3 = new Set(s2);
        e.insert(s3);
        return 1;
    }
    Set specify(function <bool(const Set&)> f1) const{
        Set result;
        for(auto& s3:e) if(f1(*s3)) result.insert(*s3);
        return result;
    }
    Set pair(const Set& s2) const{
        cout << "pair check1" << endl;
        cout << "set = " << *this << endl;
        cout << "set = " << s2 << endl;
        useless = getchar();
        Set result;
        result.insert(s2);
        result.insert(*this);
        cout << "pair check2" << endl;
        cout << "set = " << result << endl;
        useless = getchar();
        return result;
    }
    Set singleton() const{
        Set result = pair(*this);
        cout << "singleton check1" << endl;
        useless = getchar();
        return result;
    }
    Set Union() const{
        cout << "Union check1" << endl;
        cout << "set = " << *this << endl;
        useless = getchar();
        Set result;
        for(auto& s2:e) for(auto& s3:s2->e)
            result.insert(*s3);
        return result;
    } 
    Set Union(const Set& s2) const{ return pair(s2).Union();}
    bool erase(const Set& s2){
        auto it = find(s2);
        if(it == nullptr) return 0;
        e.erase(it);
        delete it;
        return 1;
    }
    Set intersection(const Set& s2) const{
        Set result;
        auto it2 = s2.begin();
        auto curr = it2;
        for(auto it1=begin(); it1!=end(); it1++){
            while(it2 != s2.end()){
                if(**it1 == **it2){
                    result.insert(**it1);
                    curr = it2;
                    break;
                }
                it2++;
            }
        }
        return result;
    }
    friend ostream& operator<<(ostream& os, const Set& obj){
        os << "{";
        for(auto s2:obj) os << *s2 << ",";
        os << "}";
        return os;
    }
    Set intersection() const{
        if(empty()) return Set();
        auto temp = [this](const Set& s2){
            for(auto &s1:*this) if(!s2.find(*s1)) return 0;
            return 1;
        };
        return (*begin())->specify(temp);
    }

    Set successor() const{ return Union(singleton());}
    ~Set(){
        for(auto s1:e) delete s1;
        e.clear();
    }
    void clear(){
        for(auto s1:e) delete(s1);
        e.clear();
    }
    void operator=(const Set& s1){
        this->clear();
        for(auto s2:s1.e) insert(*s2);
    }

};

int main(){
    Set* B = new Set();
    Set& A = *B;
    cout << A << endl;
    for(int i=0; i<5; i++){
        A = A.successor();
        cout << "A = " << A << endl;
    }
    return 0;
}
