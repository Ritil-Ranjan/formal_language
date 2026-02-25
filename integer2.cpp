#include <bits/stdc++.h>
#define si short int
#define lli long long int
#define u unsigned
#define pdb pair <digit, bool>
#define pdd pair <digit, digit>
#define pTT pair <T, T>
#define LLd Linked_List <digit>
#define SCb static_cast <bool>
#define SCsi static_cast <si>
#define SClli static_cast <lli>
#define pii pair <int2, int2>
using namespace std;
char useless;
class int2;

class digit{
    public:
    bool a;
    bool b;
    bool c;
    bool d;

    void operator=(const si& n){
        if(n==1 || n==3 || n==5 || n==7 || n==9) a = 1;
        else a = 0;
        if(n==2 || n==3 || n==6 || n==7 || n==10) b = 1;
        else b = 0;
        if(n==4 || n==6 || n==5 || n==7) c = 1;
        else c = 0;
        if(n==8 || n==9 || n==10) d = 1;
        else d = 0;   
    }
    digit(){}
    digit(const si& n){(*this) = n;}

    void operator=(const digit& n){
        a = n.a;
        b = n.b;
        c = n.c;
        d = n.d;
    }
    digit(const digit& n){ *this = n;}

    const si value() const{ return 8 * d + 4 * c + 2 * b + a;}
    explicit operator short() const{ return value();}
    explicit operator bool() const{
        // cout << "check6.5" << endl;
        // cout << "a=" << a << ", b=" << b << ", c=" << c << ", d=" << d << endl;
        // useless = getchar();
        return (a||b)||(c||d);
    }

    friend ostream& operator<<(ostream& os, const digit& obj) {
        os << obj.value();
        return os;
    }

    const bool valid() const{
        if(d == 0) return 1;
        if(c == 1) return 0;
        if(b == 1) return 0;
        return 1;
    }

    const bool operator++(){
        // cout << "check 15.5" << endl;
        // useless = getchar();
        // cout << "bool digit ++ 1/2" << endl;
        // cout << "value() = " << value() << endl;
        // useless = getchar();
        a = !a;
        if(a == 0){
            b = !b;
            if(b == 0){
                c = !c;
                if(c == 0) d = 1;
            }
        }
        // cout << "bool digit ++ 2/2" << endl;
        // cout << "value() = " << value() << endl;
        // useless = getchar();
        if(this->value() > 9){
            *this = 0;
            return 1;
        }
        return 0;
    }
    const bool operator++(int){ return ++(*this); }
    const bool operator--(){
        a = !a;
        if(a){
            b = !b;
            if(b){
                c = !c;
                if(c) d = !d;
            }
        }
        // cout << "bool = digit--" << endl;
        // cout << "*this = " << *this << endl;
        // useless = getchar();
        if(this->value() > 9){
            *this = 9;
            return 1;
        }
        return 0;
    }
    const bool operator--(int){ return --(*this);}

    const bool operator==(const digit& d2) const{
        // cout << "check3" << endl;
        // cout << "*this = " << *this << endl;
        // cout << "d2 = " << d2 << endl;
        // useless = getchar();
        if(d != d2.d) return 0;
        if(c != d2.c) return 0;
        // cout << "check4" << endl;
        // useless = getchar();
        if(b != d2.b) return 0;
        if(a != d2.a) return 0;
        return 1;
    }
    const bool operator>(const digit& d2) const{
        if(d < d2.d) return 0;
        if(d > d2.d) return 1;
        if(c < d2.c) return 0;
        if(c > d2.c) return 1;
        if(b < d2.b) return 0;
        if(b > d2.b) return 1;
        if(a > d2.a) return 1;
        return 0; // outputs 1 iff (*this) > argument
    }
    const bool operator>=(const digit& d2) const{ return (*this == d2) || (*this > d2);}
    const bool operator<(const digit& d2) const{ return d2 > *this;}
    const bool operator<=(const digit& d2) const{ return d2 >= *this;}
    const bool operator!=(const digit& d2) const{ return 1 - (*this == d2);}
    // const bool operator==(const si& n) const{ return *this == digit(n);}
    // const bool operator>(const si& n) const{ return *this > digit(n);}
    // const bool operator>=(const si& n) const{ return *this >= digit(n);}
    // const bool operator<=(const si& n) const{ return *this <= digit(n);}
    // const bool operator<(const si& n) const{ return *this < digit(n);}
    // const bool operator!=(const si& n) const{ return 1 - (*this == n);}

    const bool subtract10(){
        if(!d) return 0;
        if(!c && !b) return 0;
        d = 0;
        b = !b;
        if(b) c = !c;
        return 1; 
    }
    const bool operator+=(digit d2){
        bool result = 0;
        while(d2 > 0){
            d2--;
            result += (*this)++;
        }
        return result;
    }
    pdb operator+(const digit& d2) const{
        digit result = (*this);
        bool r2 = (result += d2);
        return make_pair(result, r2);
    }

    const bool complement(){
        this->a = 1 - this->a;
        this->b = 1 - this->b;
        this->c = 1 - this->c;
        this->d = 1 - this->d;
        return this->valid();
    }
    const bool operator-=(digit d2){
        bool result = 0;
        while(d2 > 0){
            // cout << "bool = digit -= digit" << endl;
            // cout << "d2 = " << d2 << endl;
            // cout << "*this = " << *this << endl;
            // useless = getchar();
            d2--;
            result += (*this)--;
        }
        return result;
    }
    pdb operator-(const digit& d2) const{
        digit result = *this;
        bool r2 = (result -= d2);
        return make_pair(result, r2);
    }

    pdd operator*(const digit& d2) const{
        // cout << "pdd = digit * digit 1/3" << endl;
        // cout << "*this = " << *this << endl;
        // cout << "d2 = " << d2 << endl;
        // useless = getchar();
        digit product = 0;
        digit extra = 0;
        // cout << "pdd = digit * digit 2/3" << endl;
        // useless = getchar();
        digit i = 0;
        while(i < d2){
            // cout << "pdd = digit * digit 3/3" << endl;
            // cout << "i = " << i << endl;
            // cout << "d2 = " << d2 << endl;
            // cout << "product = " << product << endl;
            // cout << "extra = " << extra << endl;
            // cout << "*this = " << *this << endl;
            // useless = getchar();
            extra += (product += *this);
            // cout << "i++ = " << i++ << endl;
            // cout << "i = " << i << endl;
            // cout << "d2 = " << d2 << endl;
            // cout << "product = " << product << endl;
            // cout << "extra = " << extra << endl;
            // cout << "*this = " << *this << endl;
            //useless = getchar();
            i++;
        }
        return make_pair(product, extra);
    }
    digit operator*=(const digit& d2){
        digit result;
        make_pair(*this, result) = *this * d2;
        return result;
    }
};

digit right_most(const u lli& number){
    return digit(number - 10 * (number / 10));
}

template <typename T>
class Node{
    public:
    Node* prev;
    Node* next;
    T v;
    Node(const T& value = 0, Node* n1 = nullptr){
        if(n1) n1->next = this;
        prev = n1;
        next = nullptr;
        v = value;
    }
};

template <typename T>
class Linked_List{
    Node <T>* begin1;
    Node <T>* end1;
    public:
    Node <T>* begin() const{ return begin1;}
    Node <T>* end() const{
        // cout << "check6" << endl;
        // useless = getchar();
        return end1;
    }
    Linked_List(){
        begin1 = nullptr;
        end1 = begin1;    
    }

    void push_back1(Node <T>* n1){
        // cout << "check8" << endl;
        // useless = getchar();
        if(end() == nullptr){
            begin1 = n1;
            end1 = n1;
            n1->prev = nullptr;
            return;
        }
        end()->next = n1;
        n1->prev = end();
        end1 = n1;
    }
    void pop_back(){
        // cout << "LL pop_back 1/1" << endl;
        // useless = getchar();
        Node <T>* n2 = end();
        end1 = n2->prev;
        delete n2;
        n2->next = n2->prev = nullptr;
        n2->v = 0;
        if(end()) end()->next = nullptr;
        else begin1 = nullptr;
    }
    void push_front1(Node <T>* n1){
        if(begin() == nullptr){
            begin1 = n1;
            end1 = n1;
            n1->next = nullptr;
            return;
        }
        n1->next = begin();
        begin()->prev = n1;
        begin1 = n1;
    }
    void pop_front(){
        Node <T>* n2 = begin();
        begin1 = n2->next;
        delete n2;
        n2->prev = n2->next = nullptr;
        n2->v = 0;
        if(begin()) begin()->prev = nullptr;
        else end1 = nullptr;
    }

    void push_back(const T& d1){
        // cout << "check5" << endl;
        // useless = getchar();
        Node <T>* n2 = new Node(d1);
        push_back1(n2);
    }
    void push_front(const T& d1){
        // cout << "push_front 1/1" << endl;
        // useless = getchar();
        Node <T>* n2 = new Node(d1);
        push_front1(n2);
    }

    T& back() const{ return end()->v;}
    T& front() const{ return begin()->v;}

    void clear(){
        while(begin() != end()) pop_back();
        delete begin();
        begin1 = nullptr;
        end1 = nullptr;
    }
    ~Linked_List(){ clear();}

    const int2 size() const;
};

class int2{
    public:
    bool sign; // 1 denotes negative and 0 denotes positive
    LLd value;
    void operator=(const digit& number){
        sign = 0;
        value.clear();
        value.push_back(number);
    }
    void operator=(const bool& number){ *this = digit(number);}
    void operator=(lli number){
        if (number < 0){
            sign = 1;
            number = -number;
        }
        else sign = 0;
        value.clear();
        while(number != 0){
            value.push_back(right_most(number));
            number /= 10;
        }
        // cout << "check3" << endl;
        // useless = getchar();
        if(!value.end()) value.push_back(0);
        // cout << "check4" << endl;
        // useless = getchar();
    }
    void operator=(const si& number){ *this = (lli)number;}
    void operator=(const int& number){ *this = (lli)number;}
    void operator=(const int2& number){ // deep copy
        value.clear();
        auto curr = number.value.begin();
        while(curr){
            value.push_back(curr->v);
            curr = curr->next;
        }
        sign = number.sign;
    }
    int2(const bool& number){ *this = number;}
    int2(const digit& number){ *this = number;}
    int2(const lli& number){ *this = number;}
    int2(const si& number){ *this = number;}
    int2(const int& number){ *this = number;}
    int2(const int2& number){ *this = number;}
    int2(){}
    
    void remove_extra(){
        while(value.end()->v == 0){
            if(value.end() == value.begin()) return;
            value.pop_back();
        }
        if(!value.end()) value.push_back(0);
    }
    template <typename T>
    T v() const{
        // cout << "check15" << endl;
        // useless = getchar();
        T result = 0;
        T multiplier = 1;
        Node <digit>* curr = value.begin();
        while(curr != nullptr){
            result += curr->v.value() * multiplier;
            multiplier *= 10;
            curr = curr->next;
        }
        if(!sign) return result;
        else return -result;
    }
    template <typename T> explicit operator T() const{ return v <T>();}
    operator int() const{ return v <int>();}
    friend ostream& operator<<(ostream& os, const int2& obj){
        if(obj.sign == 1) os << "-";
        auto it = obj.value.end();
        while(it != nullptr){
            os << it->v;
            it = it->prev;
        }
        return os;
    }
    // WARNING! Comparison operators will work only if extra zeros are removed
    const bool operator==(const int2& d2) const{
        // d2.remove_extra();
        // remove_extra();
        auto it = value.begin();
        auto itd = d2.value.begin();
        while(it && itd){
            if(it->v != itd->v) return 0;
            it = it->next;
            itd = itd->next;
        }
        if((bool)it ^ (bool)itd) return 0;
        return 1;
    }
    const int2 size() const{
        if(*this == int2(0)) return 0;
        return value.size();
    }

    void increase(){
        // digit result = 1;
        value.push_back(digit(0));
        auto it = value.begin();
        // cout << "check13.5" << endl;
        // cout << "it->v = " << it->v << endl;
        // useless = getchar();
        while(it->v == 9){
            // result++;
            (it->v)++;
            // cout << "check14" << endl;
            // useless = getchar();
            it = it->next;
        }
        // cout << "check 15" << endl;
        // cout << "it->v = " << it->v << endl;
        // useless = getchar();
        (it->v)++;
        // cout << "check 16" << endl;
        // useless = getchar();
        if(value.back() == 0) value.pop_back();
        // return result;
    }
    void decrease(){
        // cout << "check13.5" << endl;
        // useless = getchar();
        if(value.back() == 0){
            // cout << "check14" << endl;
            // useless = getchar();
            value.begin()->v = 1;
            sign = 1;
            return; // digit(0);
        }
        // cout << "check14" << endl;
        // useless = getchar();
        // digit result = 1;
        auto it = value.begin();
        // cout << "int2 decrease 1/3" << endl;
        // cout << "*this = " << *this << endl;
        // useless = getchar();
        while(it->v == 0){
            // result++;
            (it->v)--;
            it = it->next;
        }
        (it->v)--;
        // cout << "int2 decrease 2/3" << endl;
        // cout << "*this = " << *this << endl;
        // useless = getchar();
        if(value.back() == 0) value.pop_back();
        // cout << "int2 decrease 3/3" << endl;
        // cout << "*this = " << *this << endl;
        // useless = getchar();
        if(!value.end()) value.push_back(0);
        // return result;
    }
    void operator--(){
        if(sign) if(value.back() == 0) return;
        else this->increase();
        else this->decrease();
    }
    void operator++(){
        // cout << "check13" << endl;
        // useless = getchar();
        if(sign) if(value.back() == 0) return;
        else this->decrease();
        else this->increase();
    }
    void operator--(int){ --(*this);}
    void operator++(int){ ++(*this);}
    bool mod(){
        bool result = this->sign;
        this->sign = 0;
        return result;
    }

    const digit compare_size(const int2& d2) const{
        // d2.remove_extra();
        // remove_extra();
        auto it = value.begin();
        auto it2 = d2.value.begin();
        while((bool)it && (bool)it2){
            it = it->next;
            it2 = it2->next;
        }
        if(it) return digit(1);
        if(it2) return digit(0);
        return digit(2);
    }
    const bool operator>(const int2& d2) const{
        digit temp = compare_size(d2);
        // cout << "check2.5" << endl;
        // cout << "*this = " << *this << endl;
        // cout << "d2 = " << d2 << endl;
        // useless = getchar();
        if(temp != 2){
            // cout << "temp = " << temp << endl;
            // useless = getchar();
            return SCb(temp);
        }
        // cout << "check5.5" << endl;
        // useless = getchar();
        auto it = value.end();
        auto itd = d2.value.end();
        while(it){
            if(it->v < itd->v) return 0;
            if(it->v > itd->v) return 1;
            // cout << "check3.5" << endl;
            // useless = getchar();
            it = it->prev;
            itd = itd->prev;
        }
        return 0; // outputs 1 iff (*this) > argument
    }
    const bool operator>=(const int2& d2) const{
        digit temp = compare_size(d2);
        if(temp != 2) return SCb(temp);
        // if(size() > d2.size()) return 1;
        // if(size() < d2.size()) return 0;
        auto it = value.end();
        auto itd = d2.value.end();
        while(it){
            if(it->v < itd->v) return 0;
            if(it->v > itd->v) return 1;
            it = it->prev;
            itd = itd->prev;
        }
        return 1;
    }
    const bool operator<(const int2& d2) const{ return d2 > *this;}
    const bool operator<=(const int2& d2) const{ return d2 >= *this;}
    const bool operator!=(const int2& d2) const{ return 1 - (*this == d2);}

    void swap(int2& num){
        int2 temp = num;
        num = *this;
        *this = temp;
    }
    int2 operator-(){
        int2 result = *this;
        result.sign = 1 - sign;
        return result;
    }
    const int2 add(const int2& num){
        // cout << "num = " << num << endl;
        // cout << "*this = " << *this << endl;
        int2 result = 1;
        auto it = value.begin();
        auto itn = num.value.begin();
        bool carry = (it->v += itn->v);
        it = it->next;
        itn = itn->next;
        while(it){
            // cout << "it->v = " << it->v << endl;
            // cout << "carry = " << carry << endl;
            // cout << "result = " << result << endl;
            // cout << "check8" << endl;
            // useless = getchar();
            if(carry){
                carry = (it->v)++;
                if(!itn) result++;
            }
            // cout << "carry = " << carry << endl;
            // cout << "result = " << result << endl;
            // cout << "check9" << endl;
            // useless = getchar();
            if(itn){
                // cout << "itn->v = " << itn->v << endl;
                // cout << "check11" << endl;
                // useless = getchar();
                result++;
                // cout << "check12" << endl;
                // useless = getchar();
                carry += (it->v += itn->v);
                itn = itn->next;
            }
            it = it->next;
        }
        // cout << "check10" << endl;
        // useless = getchar();
        if(carry) value.push_back(1);
        // while(itn){
        //     result++;
        //     value.push_back(itn->v);
        //     if(carry) carry = value.back()++;
        //     itn = itn->next;
        // }
        return result;
    }
    const int2 difference(const int2& num){
        int2 result = 1;
        auto it = value.begin();
        auto itn = num.value.begin();
        // cout << "difference 1/5" << endl;
        // cout << "*this = " << *this << endl;
        // cout << "num = " << num << endl;
        // cout << "it->v = " << it->v << endl;
        // cout << "itn->v = " << itn->v << endl;
        // useless = getchar();
        bool borrow = (it->v -= itn->v);
        it = it->next;
        itn = itn->next;
        // cout << "difference 2/5" << endl;
        // cout << "borrow = " << borrow << endl;
        // cout << "*this = " << *this << endl;
        // cout << "num = " << num << endl;
        // cout << "it->v = " << it->v << endl;
        // cout << "itn->v = " << itn->v << endl;
        // useless = getchar();
        while(it){
            if(borrow){
                borrow = (it->v)--;
                if(!itn) result++;
            }
            // cout << "difference 3/5" << endl;
            // cout << "borrow = " << borrow << endl;
            // cout << "*this = " << *this << endl;
            // cout << "num = " << num << endl;
            // if(it) cout << "it->v = " << it->v << endl;
            // if(itn) cout << "itn->v = " << itn->v << endl;
            // useless = getchar();
            if(itn){
                result++;
                borrow += (it->v -= itn->v);
                itn = itn->next;
            }
            // cout << "difference 4/5" << endl;
            // cout << "borrow = " << borrow << endl;
            // cout << "*this = " << *this << endl;
            // cout << "num = " << num << endl;
            // if(it) cout << "it->v = " << it->v << endl;
            // if(itn) cout << "itn->v = " << itn->v << endl;
            // useless = getchar();
            it = it->next;
        }
        remove_extra();
        // cout << "difference 5/5" << endl;
        // cout << "borrow = " << borrow << endl;
        // cout << "*this = " << *this << endl;
        // cout << "num = " << num << endl;
        // if(it) cout << "it->v = " << it->v << endl;
        // if(itn) cout << "itn->v = " << itn->v << endl;
        // useless = getchar();
        return result;
    }
    const int2 operator+=(int2 num){
        bool r1 = num.mod();
        bool r2 = this->mod();
        // cout << "num = " << num << endl;
        // cout << "*this = " << *this << endl;
        int2 result;
        if(r1 ^ r2){
            if(num > *this) swap(num);
            result = difference(num);
            if(r2) *this = -(*this);
        }else{
            // cout << "check2" << endl;
            // useless = getchar();
            if(num > *this) swap(num);
            // cout << "just after swap" << endl;
            // cout << "num = " << num << endl;
            // cout << "*this = " << *this << endl;
            // cout << "check7.5" << endl;
            // useless = getchar();
            result = add(num);
            // cout << "*this = " << *this << endl;    
            if(r2) *this = -(*this);
        }
        // cout << "*this = " << *this << endl;
        return result;
    }
    const int2 operator-=(int2 num){
        bool r1 = num.mod();
        bool r2 = this->mod();
        int2 result;
        if(r1 ^ r2){
            if(num > *this) swap(num);
            result = add(num);
            if(r2) *this = -(*this);
        }else{
            if(num > *this) swap(num);
            // cout << "int2 = int2 -= int2 1/2" << endl;
            // cout << "*this = " << *this << endl;
            // cout << "num = " << num << endl;
            // useless = getchar(); 
            result = difference(num);
            // cout << "int2 = int2 -= int2 1/2" << endl;
            // cout << "*this = " << *this << endl;
            // cout << "result = " << result << endl;
            // useless = getchar();
            if(r2) *this = -(*this);
        }
        return result;
    }
    int2 operator+(const int2& num) const{
        int2 result = *this;
        result += num;
        return result;
    }
    int2 operator-(const int2& num) const{
        int2 result = *this;
        result -= num;
        return result;
    }

    bool left_shift(int2 num = 1){
        while(num.value.back()){
            if(!value.begin()){
                value.push_back(0);
                return 0;
            }
            // cout << "left_shift 1/3" << endl;
            // cout << "value = " << *this << endl;
            // cout << "num = " << num << endl;
            // useless = getchar();
            value.pop_front();
            // cout << "left_shift 2/3" << endl;
            // cout << "value = " << *this << endl;
            // useless = getchar();
            num--;
            // cout << "left_shift 3/3" << endl;
            // cout << "num = " << num << endl;
            // useless = getchar();
        }
        if(!value.begin()) value.push_back(0);
        return 1;
    }
    void right_shift(int2 num = 1){
        // cout << "right_shift 1/1" << endl;
        // cout << "num = " << num << endl;
        // cout << "*this = " << *this  << endl;
        // useless = getchar();
        while(num.value.back() != 0){
            value.push_front(0);
            num--;
        }
    }
    digit face_value(int2 place){ // if the place does not exist then return 10
        if(place <= int2(0)) return digit(10);
        value.push_front(0);
        auto it = value.begin();
        while(place.value.back()){
            if(it->next == nullptr) return digit(10);
            it = it->next;
            place--;
        }
        value.pop_front();
        return it->v;
    }
    int2 place_value(int2 place){
        int2 result = face_value(place);
        result.right_shift(place);
        return result;
    }
    void mul1(const digit& d1){
        // cout << "int2 mul1 1/4" << endl;
        // cout << "*this = " << *this << endl;
        // cout << "d1 = " << d1 << endl;
        // useless = getchar();
        if(d1 == 0){
            *this = 0;
            return;
        }
        auto curr = value.begin();
        digit carry1 = 0;
        digit carry2 = 0;
        // cout << "int2 mul1 2/4" << endl;
        // useless = getchar();
        while(curr){
            // cout << "int2 mul1 3/4" << endl;
            // cout << "*this = " << *this << endl;
            // cout << "curr->v = " << curr->v << endl;
            // cout << "carry1 = " << carry1 << endl;
            // cout << "carry2 = " << carry2 << endl;
            // useless = getchar();
            pdd temp = curr->v * d1;
            curr->v = temp.first;
            carry2 = temp.second;
            // cout << "*this = " << *this << endl;
            // cout << "curr->v = " << curr->v << endl;
            // cout << "carry2 = " << carry2 << endl;
            // useless = getchar();
            carry2 += (curr->v += carry1);
            carry1 = carry2;
            curr = curr->next;
        }
        // cout << "int2 mul1 4/4" << endl;
        // cout << "carry2 = " << carry2 << endl;
        // cout << "*this = " << *this << endl;
        // useless = getchar();
        if(carry1) value.push_back(carry1);
    }
    int2 mul2(const digit& d1) const{
        // cout << "int2 mul2 1/2" << endl;
        // useless = getchar();
        int2 result = *this;
        result.mul1(d1);
        // cout << "int2 mul2 2/2" << endl;
        // useless = getchar();
        return result;
    }
    int2 operator*(int2 num) const{
        // cout << "int2 = int2 * int2 1/5" << endl;
        // cout <<  "num = " << num << endl;
        // cout << "*this = " << *this << endl;
        // useless = getchar();
        int2 final_result = 0;
        int2 temp_result = 0;
        int2 multiplier = 0;
        // cout << "int2 = int2 * int2 2/5" << endl;
        // useless = getchar();
        while(num.value.back()){
            // cout << "int2 = int2 * int2 3/5" << endl;
            // cout << "final_result = " << final_result << endl;
            // useless = getchar();
            digit mul = num.value.front();
            // cout << "int2 = int2 * int2 4/5" << endl;
            // useless = getchar();
            num.left_shift();
            temp_result = mul2(mul);
            // cout << "int2 = int2 * int2 5/5" << endl;
            // cout << "temp_result = " << temp_result << endl;
            // useless = getchar();
            temp_result.right_shift(multiplier);
            final_result += temp_result;
            multiplier++;
        }
        return final_result;
    }
    void operator*=(const int2& num){ *this = *this * num;}

    digit right_end(int2 pos) const{
        auto curr = value.end();
        pos--;
        cout << "right_end 1/2" << endl;
        cout << "*this = " << *this << endl;
        cout << "pos = " << pos << endl;
        useless = getchar();
        while(pos > int2(0)){
            cout << "right end 2/2" << endl;
            cout << "pos = " << pos << endl;
            cout << "curr->v = " << curr->v << endl;
            useless = getchar();
            if(curr->prev) curr = curr->prev;
            else break;
            pos--;
        }
        return curr->v;
    }
    void add_extra(int2 size){
        size -= value.size();
        while(size > int2(0)){
            value.push_back(0);
            size--;
        }
    }
    const bool odd() const{
        digit d1 = value.begin()->v;
        if((d1==1) || (d1==3) || (d1==5) || (d1==7) || (d1==9)) return 1;
        else return 0;
    }
    int2 read(int2 size) const{
        auto curr = value.end();
        int2 result = curr->v;
        size--;
        // cout << "read 1/2" << endl;
        // cout << "*this = " << *this << endl;
        // cout << "size = " << size << endl;
        // cout << "curr->v = " << curr->v << endl;
        // useless = getchar();
        while(size > int2(0)){
            if(curr->prev) curr = curr->prev;
            else return result;
            result.value.push_front(curr->v);
            size--;
            // cout << "read 2/2" << endl;
            // cout << "size = " << size << endl;
            // cout << "curr->v = " << curr->v << endl;
            // cout << "result = " << result << endl;
            // useless = getchar();
        }
        return result;
    }
    void write(int2 num){
        auto New = num.value.end();
        auto old = value.end();
        if(old) old = old->prev;
        else return;
        // cout << "write 1/2" << endl;
        // cout << "*this = " << *this << endl;
        // cout << "num = " << num << endl;
        // cout << "New->v = " << New->v << endl;
        // cout << "old->v = " << old->v << endl;
        // useless = getchar();
        while(New){
            old->v = New->v;
            old = old->prev;
            New = New->prev;
            // cout << "write 2/2" << endl;
            // cout << "*this = " << *this << endl;
            // if(old) cout << "old->v = " << old->v << endl;
            // if(New) cout << "New->v = " << New->v << endl;
            // useless = getchar();
        }
    }
    int2 operator/=(const int2& divisor){
        const int2 size = divisor.size();
        int2 dividend = *this;
        dividend.value.push_back(0);
        int2 temp1 = dividend.read(size + int2(1));
        int2 quotient = 0;
        // cout << "int2 = int2 /= int2 1/5" << endl;
        // cout << "size = " << size << endl;
        // cout << "divisor = " << divisor << endl;
        // cout << "dividend = " << dividend << endl;
        // cout << "temp1 = " << temp1 << endl;
        // useless = getchar();
        while(dividend.size() > size){
            temp1.remove_extra();
            // cout << "int2 = int2 /= int2 2/5" << endl;
            // useless = getchar();
            // cout << "int2 = int2 /= int2 3/5" << endl;
            // useless = getchar();
            digit temp2 = 0;
            while(divisor.mul2(temp2) <= temp1) temp2++;
            temp2--;
            // cout << "int2 = int2 /= int2 4/5" << endl;
            // cout << "size = " << size << endl;
            // cout << "quotient = " << quotient << endl;
            // cout << "dividend = " << dividend << endl;
            // cout << "temp1 = " << temp1 << endl;
            // cout << "temp2 = " << temp2 << endl;
            // useless = getchar();
            if(quotient == int2(0)) quotient = temp2;
            else quotient.value.push_front(temp2);
            temp1 -= divisor * temp2;
            temp1.add_extra(size);
            dividend.write(temp1);
            dividend.value.pop_back();
            if(!dividend.value.end()) dividend.value.push_back(0);
            // cout << "int2 = int2 /= int2 5/5" << endl;
            // cout << "size = " << size << endl;
            // cout << "quotient = " << quotient << endl;
            // cout << "dividend = " << dividend << endl;
            // cout << "temp1 = " << temp1 << endl;
            // cout << "temp2 = " << temp2 << endl;
            // useless = getchar();
            temp1 = dividend.read(size + int2(1));
        }
        *this = quotient;
        dividend.remove_extra();
        return dividend;
    }
    pii operator/(const int2& num) const{
        int2 quotient = *this;
        int2 remainder = (quotient /= num);
        return make_pair(quotient, remainder);
    }
    int2 operator^(const int2& num) const{
        if(num == int2(1)) return *this;
        pii temp = num / int2(2);
        const int2& quotient = temp.first;
        const bool& remainder = SCb(temp.second);
        int2 result = *this ^ quotient;
        result *= result;
        if(remainder) result *= (*this);
        return result;
    }
    void operator^=(const int2& num){ *this = *this ^ num;}
};

template <typename T>
const int2 Linked_List <T>::size() const{
    int2 result = 0;
    Node <T>* curr = begin();
    if(!curr) return result;
    else result++;
    while(curr != end()){
        curr = curr->next;
        result++;
    }
    return result;
}

int main(){
    // int2 num = int2(2);
    // char c = getchar();
    // while(c == '\n'){
    //     num ^= 2;
    //     cout << "final answer = " << num << endl;
    //     c = getchar();
    // }
    int2 num[3];
    // int2 num1 = 476;
    // digit d1 = 2;
    // cout << num1.mul2(2);
}   

#undef si
// #define int int2

        // while(*it == UINT32_MAX){
        //     it++;
        //     if(it == this->value.end()){
        //         while(it != this->value.begin()){
        //             it--;
        //             *it = 0;
        //         }
        //         value.push_back(1);
        //         return;
        //     }
        // }
        // (*it)++;
        // while(it != this->value.begin()){
        //     it--;
        //     *it = 0;
        // }

        // while(*it == 0){
        //     it++;
        //     if(it == this->value.end()){
        //         sign = 1 - sign;
        //         it--;
        //         (*it)++;
        //         return;
        //     }
        // }
        // (*it)--;
        // while(it != this->value.begin()){
        //     it--;
        //     *it = UINT32_MAX;
        // }

    // const int2 difference2(int2 num){
    //     if(num.mod() > this->mod()) swap(num);
    //     return difference(num);
    // }
    // int2 operator+=(int2 num){
    //     if(*this >= 0){
    //         if(*this < num){
    //             swap(num);
    //             return add(num);
    //         }
    //         if(num >= 0) return add(num);
    //         if(*this >= -num) return subtract(num);
    //         swap(num);
    //         auto result =  subtract(num);
    //         *this = -(*this);
    //         return result;
    //     }
    // }

        // int2 a = 1;
        // int2 q = 0;
        // int2 c = 0;
        // while(1) { 
        //     while(a * num < *this - num * q) {
        //         c = a;
        //         a += a;
        //     }
        //     if(c == 0) break;
        //     q += c;
        //     a = 1;
        //     c = 0;
        // }
        // q.swap(a);
        // swap(q);
        // return q - num * a;
    
        // bool carry_out = a * d2.a;
        // a = a ^ d2.a;
        // bool carry_in = carry_out;
        // carry_out = carry_in * b + carry_in * d2.b + b * d2.b;
        // b = b ^ carry_in ^ d2.b;
        // carry_in = carry_out;
        // carry_out = carry_in * c + carry_in * d2.c + c * d2.c;
        // c = c ^ carry_in ^ d2.c;
        // carry_in = carry_out;
        // carry_out = carry_in * d + carry_in * d2.d + d * d2.d;
        // d = d ^ carry_in ^ d2.d;
        // return carry_out + subtract10();