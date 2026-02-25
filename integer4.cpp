#include "integer4.h"
using namespace std;
char useless;
#ifdef int
#undef int
#pragma region digit
void digit::operator=(const si& n){
    if(n==1 || n==3 || n==5 || n==7 || n==9) a = 1;
    else a = 0;
    if(n==2 || n==3 || n==6 || n==7 || n==10) b = 1;
    else b = 0;
    if(n==4 || n==6 || n==5 || n==7) c = 1;
    else c = 0;
    if(n==8 || n==9 || n==10) d = 1;
    else d = 0;   
}
digit::digit(){}
digit::digit(const si& n){(*this) = n;}
void digit::operator=(const digit& n){
    a = n.a;
    b = n.b;
    c = n.c;
    d = n.d;
}
digit::digit(const digit& n){ *this = n;}

const si digit::value() const{ return 8 * d + 4 * c + 2 * b + a;}
digit::operator short() const{ return value();}
digit::operator bool() const{ return (a||b)||(c||d);}

ostream& operator<<(ostream& os, const digit& obj) {
    os << obj.value();
    return os;
}
const bool digit::valid() const{
    if(d == 0) return 1;
    if(c == 1) return 0;
    if(b == 1) return 0;
    return 1;
}

const bool digit::operator++(){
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
const bool digit::operator++(int){ return ++(*this);}
const bool digit::operator--(){
    a = !a;
    if(a){
        b = !b;
        if(b){
            c = !c;
            if(c) d = !d;
        }
    }
    if(this->value() > 9){
        *this = 9;
        return 1;
    }
    return 0;
}
const bool digit::operator--(int){ return --(*this);}
const bool digit::operator==(const digit& d2) const{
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
const bool digit::operator>(const digit& d2) const{
    if(d < d2.d) return 0;
    if(d > d2.d) return 1;
    if(c < d2.c) return 0;
    if(c > d2.c) return 1;
    if(b < d2.b) return 0;
    if(b > d2.b) return 1;
    if(a > d2.a) return 1;
    return 0; // outputs 1 iff (*this) > argument
}
const bool digit::operator>=(const digit& d2) const{ return (*this == d2) || (*this > d2);}
const bool digit::operator<(const digit& d2) const{ return d2 > *this;}
const bool digit::operator<=(const digit& d2) const{ return d2 >= *this;}
const bool digit::operator!=(const digit& d2) const{ return 1 - (*this == d2);}

const bool digit::subtract10(){
    if(!d) return 0;
    if(!c && !b) return 0;
    d = 0;
    b = !b;
    if(b) c = !c;
    return 1; 
}
const bool digit::operator+=(digit d2){
    bool result = 0;
    while(d2 > 0){
        d2--;
        result += (*this)++;
    }
    return result;
}
pdb digit::operator+(const digit& d2) const{
    digit result = (*this);
    bool r2 = (result += d2);
    return make_pair(result, r2);
}

const bool digit::complement(){
    this->a = 1 - this->a;
    this->b = 1 - this->b;
    this->c = 1 - this->c;
    this->d = 1 - this->d;
    return this->valid();
}
const bool digit::operator-=(digit d2){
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
pdb digit::operator-(const digit& d2) const{
    digit result = *this;
    bool r2 = (result -= d2);
    return make_pair(result, r2);
}

pdd digit::operator*(const digit& d2) const{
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
digit digit::operator*=(const digit& d2){
    digit result;
    make_pair(*this, result) = *this * d2;
    return result;
}
#pragma endregion
digit right_most(const u lli& number){
    return digit(number - 10 * (number / 10));
}

#pragma region node
template <typename T>
Node <T>::Node(const T& value, Node* n1){
    if(n1) n1->next = this;
    prev = n1;
    next = nullptr;
    v = value;
}
#pragma endregion

#pragma region linked
template <typename T>
Node <T>* Linked_List <T>::begin() const{ return begin1;}
template <typename T>
Node <T>* Linked_List <T>::end() const{ return end1;}
template <typename T>
Linked_List <T>::Linked_List(){
    begin1 = nullptr;
    end1 = begin1;    
}
template <typename T>
void Linked_List <T>::push_back1(Node <T>* n1){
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
template <typename T>
void Linked_List <T>::pop_back(){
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
template <typename T>
void Linked_List <T>::push_front1(Node <T>* n1){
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
template <typename T>
void Linked_List <T>::pop_front(){
    Node <T>* n2 = begin();
    begin1 = n2->next;
    delete n2;
    n2->prev = n2->next = nullptr;
    n2->v = 0;
    if(begin()) begin()->prev = nullptr;
    else end1 = nullptr;
}
template <typename T>
void Linked_List <T>::push_back(const T& d1){
    // cout << "check5" << endl;
    // useless = getchar();
    Node <T>* n2 = new Node <T>(d1);
    push_back1(n2);
}
template <typename T>
void Linked_List <T>::push_front(const T& d1){
    // cout << "push_front 1/1" << endl;
    // useless = getchar();
    Node <T>* n2 = new Node <T> (d1);
    push_front1(n2);
}
template <typename T>
T& Linked_List <T>::back() const{ return end()->v;}
template <typename T>
T& Linked_List <T>::front() const{ return begin()->v;}
template <typename T>
void Linked_List <T>::clear(){
    while(begin() != end()) pop_back();
    delete begin();
    begin1 = nullptr;
    end1 = nullptr;
}
template <typename T>
Linked_List <T>::~Linked_List(){ clear();}
#pragma endregion

#pragma region int2
void int2::operator=(const digit& number){
    sign = 0;
    value.clear();
    value.push_back(number);
}
void int2::operator=(const bool& number){ *this = digit(number);}
void int2::operator=(lli number){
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
    if(!value.end()) value.push_back(0);
}

void int2::operator=(const si& number){ *this = (lli)number;}
void int2::operator=(const int& number){ *this = (lli)number;}
void int2::operator=(const int2& number){ // deep copy
    value.clear();
    auto curr = number.value.begin();
    while(curr){
        value.push_back(curr->v);
        curr = curr->next;
    }
    sign = number.sign;
}
void int2::operator=(const char& c){ *this = (lli)c;}
int2::int2(const bool& number){ *this = number;}
int2::int2(const digit& number){ *this = number;}
int2::int2(const lli& number){ *this = number;}
int2::int2(const si& number){ *this = number;}
int2::int2(const int& number){ *this = number;}
int2::int2(const int2& number){ *this = number;}
int2::int2(const char& c){ *this = c;}
int2::int2(){}

void int2::infinity(){
    value.clear();
    value.push_back(0);
    sign = 0;
}
bool int2::undefined() const{
    if(value.end() != value.begin()) return 0;
    if(!sign) return 0;
    if(value.front() != 0) return 0;
    return 1;
}

void int2::remove_extra(){
    while(value.end()->v == 0){
        if(value.end() == value.begin()) return;
        value.pop_back();
    }
    if(!value.end()) value.push_back(0);
}
template <typename T>
T int2::v() const{
    if(undefined()) return 0/0;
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
template <typename T>
int2::operator T() const{ return v <T>();}
int2::operator int() const{ return v <int>();}
ostream& operator<<(ostream& os, const int2& obj){
    if(obj.undefined()){
        os << " inf ";
        return os;
    }
    if(obj.sign == 1) os << "-";
    auto it = obj.value.end();
    while(it != nullptr){
        os << it->v;
        it = it->prev;
    }
    return os;
}
// WARNING! Comparison operators will work only if extra zeros are removed
const bool int2::operator==(const int2& d2) const{
    if(undefined()){ if(d2.undefined()) return 1;}
    else return 0;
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
    return !(sign ^ d2.sign);
}
const int2 int2::size() const{
    if(*this == int2(0)) return 0;
    if(undefined()) return -1;
    return value.size();
}

void int2::increase(){
    if(undefined()) return;
    // digit result = 1;
    value.push_back(digit(0));
    auto it = value.begin();
    while(it->v == 9){
        // result++;
        (it->v)++;
        it = it->next;
    }
    (it->v)++;
    if(value.back() == 0) value.pop_back();
    // return result;
}
void int2::decrease(){
    if(undefined()) return;
    if(value.back() == 0){
        value.begin()->v = 1;
        sign = 1;
        return; // digit(0);
    }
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
void int2::operator--(){
    if(sign) this->increase();
    else this->decrease();
}
void int2::operator++(){
    if(sign) this->decrease();
    else this->increase();
}
void int2::operator--(int){ --(*this);}
void int2::operator++(int){ ++(*this);}
bool int2::mod(){ // change to unsigned int
    if(undefined()) return 1;
    bool result = this->sign;
    this->sign = 0;
    return result;
}

const digit int2::compare_size(const int2& d2) const{
    // d2.remove_extra();
    // remove_extra();
    if(undefined()){
        if(d2.undefined()) return 3; // both are inf
        else return 4; // only 1st is inf
    } else return 5; // only 2nd is inf
    auto it = value.begin();
    auto it2 = d2.value.begin();
    while((bool)it && (bool)it2){
        it = it->next;
        it2 = it2->next;
    }
    if(it) return digit(1); // 1st is larger
    if(it2) return digit(0); // 2nd is larger
    return digit(2); // both are same
}
const bool int2::operator>(const int2& d2) const{
    if(d2.undefined()) return 0;
    if(undefined()) return 1;
    digit temp = compare_size(d2);
    if(temp != 2){ return SCb(temp);}
    auto it = value.end();
    auto itd = d2.value.end();
    while(it){
        if(it->v < itd->v) return 0;
        if(it->v > itd->v) return 1;
        it = it->prev;
        itd = itd->prev;
    }
    return 0; // outputs 1 iff (*this) > argument
}
const bool int2::operator>=(const int2& d2) const{
    if(undefined()) return 1;
    if(d2.undefined()) return 0;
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
const bool int2::operator<(const int2& d2) const{ return d2 > *this;}
const bool int2::operator<=(const int2& d2) const{ return d2 >= *this;}
const bool int2::operator!=(const int2& d2) const{ return 1 - (*this == d2);}

void int2::swap(int2& num){
    int2 temp = num;
    num = *this;
    *this = temp;
}
int2 int2::operator-(){
    if(undefined()) return int2(*this);
    int2 result = *this;
    result.sign = 1 - sign;
    return result;
}
const int2 int2::add(const int2& num){ // perform this on unsigned int
    int2 result = 1;
    auto it = value.begin();
    auto itn = num.value.begin();
    bool carry = (it->v += itn->v);
    it = it->next;
    itn = itn->next;
    while(it){
        if(carry){
            carry = (it->v)++;
            if(!itn) result++;
        }
        if(itn){
            result++;
            carry += (it->v += itn->v);
            itn = itn->next;
        }
        it = it->next;
    }
    if(carry) value.push_back(1);
    return result;
}
const int2 int2::difference(const int2& num){ // perform this on unsigned int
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
const int2 int2::operator+=(int2 num){
    if(num.undefined()){
        if(undefined()) return -1; // both are inf
        *this = num;
        return -2; // only adder is inf
    }
    if(undefined()) return -3; // only addend is inf
    bool r1 = num.mod();
    bool r2 = this->mod();
    int2 result;
    if(r1 ^ r2){
        if(num > *this) swap(num);
        result = difference(num);
        if(r2) *this = -(*this);
    }else{
        if(num > *this) swap(num);
        result = add(num);
        if(r2) *this = -(*this);
    }
    return result;
}
const int2 int2::operator-=(int2 num){
    if(num.undefined()){
        if(undefined()){
            *this = 0;   
            return -1; // both are inf
        }
        *this = num;
        return -2; // only adder is inf
    }
    if(undefined()) return -3; // only addend is inf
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
int2 int2::operator+(const int2& num) const{
    int2 result = *this;
    result += num;
    return result;
}
int2 int2::operator-(const int2& num) const{
    int2 result = *this;
    result -= num;
    return result;
}

bool int2::left_shift(int2 num){
    if(undefined()) return 0;
    if(num.undefined()){
        *this = num;
        return 1;
    }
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
void int2::right_shift(int2 num){
    if(undefined()) return;
    if(num.undefined()){
        *this = num;
        return;
    }
    // cout << "right_shift 1/1" << endl;
    // cout << "num = " << num << endl;
    // cout << "*this = " << *this  << endl;
    // useless = getchar();
    while(num.value.back() != 0){
        value.push_front(0);
        num--;
    }
}
digit int2::face_value(int2 place){ 
    if(place.undefined()){
        if(undefined()) return 13; // both *this and place are inf
        return 12; // only place is inf
    }
    if(undefined()) return 11; // only *this is inf
    if(place <= int2(0)) return digit(15); // if place is -ve
    value.push_front(0);
    auto it = value.begin();
    while(place.value.back()){
        if(it->next == nullptr) return digit(14); // if the place does not exist
        it = it->next;
        place--;
    }
    value.pop_front();
    return it->v;
}
int2 int2::place_value(int2 place){
    int2 result = face_value(place);
    result.right_shift(place);
    return result;
}
void int2::mul1(const digit& d1){ // this works well
    // cout << "int2 mul1 1/4" << endl;
    // cout << "*this = " << *this << endl;
    // cout << "d1 = " << d1 << endl;
    // useless = getchar();
    if(d1 == 0){
        *this = 0;
        return;
    }
    if(undefined()) return;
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
int2 int2::mul2(const digit& d1) const{ // this works well
    // cout << "int2 mul2 1/2" << endl;
    // useless = getchar();
    int2 result = *this;
    result.mul1(d1);
    // cout << "int2 mul2 2/2" << endl;
    // useless = getchar();
    return result;
}
int2 int2::operator*(int2 num) const{ // this works well
    if(num.undefined()){
        if(*this == int2(0)) return 0;
        return int2(num);
    }
    if(undefined()){
        if(num == int2(0)) return 0;
        return int2(*this);
    }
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
    final_result.sign = final_result.sign ^ num.sign;
    return final_result;
}
void int2::operator*=(const int2& num){ *this = *this * num;} // this works well

digit int2::right_end(int2 pos) const{
    if(pos.undefined()){
        if(undefined()) return 13;
        return 12;
    }
    if(undefined()) return 11;
    auto curr = value.end();
    pos--;
    // cout << "right_end 1/2" << endl;
    // cout << "*this = " << *this << endl;
    // cout << "pos = " << pos << endl;
    // useless = getchar();
    while(pos > int2(0)){
        // cout << "right end 2/2" << endl;
        // cout << "pos = " << pos << endl;
        // cout << "curr->v = " << curr->v << endl;
        // useless = getchar();
        if(curr->prev) curr = curr->prev;
        else break;
        pos--;
    }
    return curr->v;
}
void int2::add_extra(int2 size){
    if(undefined()) return;
    if(size.undefined()) return;
    size -= value.size();
    while(size > int2(0)){
        value.push_back(0);
        size--;
    }
}
const bool int2::odd() const{
    digit d1 = value.begin()->v;
    if((d1==1) || (d1==3) || (d1==5) || (d1==7) || (d1==9)) return 1;
    else return 0;
}
int2 int2::read(int2 size) const{ // this always returns a non -ve no. or inf
    if(undefined() || size.undefined()) return int2(*this);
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
void int2::write(int2 num){ // argument of function should be unsigned int
    if(undefined()) return;
    if(num.undefined()){
        *this = int2(num);
        return; 
    }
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
int2 int2::operator/=(int2 divisor){ // outputs remainder, changes *this to quotient
    if(divisor == int2(0)){
        this->infinity();
        return 0;
    }
    if(divisor.undefined()){
        if(this->undefined()){
            *this = 1;
            return 0;
        }
        int2 temp = *this;
        *this = 0;
        return temp;
    }
    if(undefined()) return 0;
    if(*this == int2(0)) return 0;

    bool r2 = divisor.mod();
    const int2 size = divisor.size();
    int2 dividend = *this;
    bool r1 = dividend.mod();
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

    if(!r1){ // this part of code may be changed later
        *this = -(*this);
        (*this)--;
        dividend = divisor - dividend;
    }
    if(!r2){ // this part of code may be changed later
        *this = -(*this);
        dividend = -dividend;
    }
    return dividend;
}
pii int2::operator/(const int2& num) const{
    int2 quotient = *this;
    int2 remainder = (quotient /= num);
    return make_pair(quotient, remainder);
}
int2 int2::operator^(const int2& num) const{ // WARNING! argument must be positive
    if(num == int2(1)) return *this;
    pii temp = num / int2(2);
    const int2& quotient = temp.first;
    const bool& remainder = SCb(temp.second);
    int2 result = *this ^ quotient;
    result *= result;
    if(remainder) result *= (*this);
    return result;
}
void int2::operator^=(const int2& num){ *this = *this ^ num;} // WARNING! argument must be positive
#pragma endregion

#ifndef main_def
#define main_def
int main(){
    int2 num = int2(2);
    char c = getchar();
    while(c == '\n'){
        num ^= 2;
        cout << "final answer = " << num << endl;
        c = getchar();
    }
}   

#endif
#endif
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