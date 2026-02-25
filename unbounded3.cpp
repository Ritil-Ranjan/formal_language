// digit.cpp
#include "unbounded3.h"

#pragma region Digit
Digit::Digit() : val('0'){log}
Digit::Digit(char c) : val(c){
    if (!isValidChar(c)) throw invalid_argument("Invalid digit char " + to_string(c));
}
Digit::Digit(int n) : Digit(static_cast<char>('0' + n % 10)) {log}// cout << "n " << n << " *this " << *this << endl;}
Digit::Digit(short n) : Digit(static_cast<int>(n)) {log}
Digit::Digit(unsigned int n) : Digit(static_cast<int>(n)) {log}
Digit::Digit(ull n) : Digit(static_cast<int>(n)) {log}
Digit::Digit(unsigned short n) : Digit(static_cast<int>(n)) {log}
Digit::Digit(const string& s) {
    if (s.length() != 1 || !isValidChar(s[0])) throw invalid_argument("Invalid string digit " + s);
    val = s[0];
}
Digit::Digit(const Digit& other) : val(other.val) {log}// cout << "other " << other << " *this " << *this << endl;}
bool Digit::isValidChar(char c){ log return c >= '0' && c <= '9';}
Digit& Digit::operator++() {
    val = (val == '9') ? '0' : val + 1;
    log return *this;
}
Digit Digit::operator++(int) {
    Digit temp(*this);
    ++(*this);
    log return temp;
}
Digit& Digit::operator--() {
    val = (val == '0') ? '9' : val - 1;
    log return *this;
}
Digit Digit::operator--(int) {
    Digit temp(*this);
    --(*this);
    log return temp;
}

// Lookup tables for arithmetic
static const vvpDb addTable = []() {
    vvpDb table(10);
    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            int sum = i + j;
            table[i].push_back({Digit(sum % 10), sum / 10});
        }
    }
    log return table;
}();
static const vvpDb subTable = []() {
    vvpDb table(10);
    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            int diff = i - j;
            if (diff >= 0) table[i].push_back({Digit(diff), false});
            else table[i].push_back({Digit(10 + diff), true});
        }
    }
    log return table;
}();
static const vvpDD mulTable = []() {
    vvpDD table(10);
    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            int prod = i * j;
            table[i].push_back({Digit(prod % 10), Digit(prod / 10)});
        }
    }
    log return table;
}();
static const vvpDD divTable = [](){
    vvpDD table(10);
    for(int i=0; i<10; ++i){
        table[i].push_back({0, 0});
        for(int j=1; j<10; ++j){
            table[i].push_back({Digit(i/j), Digit(i%j)});
        }
    }
    log return table;
}();

// Lookup tables for relational comparisons
static const vvb ltTable = []() {
    vvb table(10);
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j) table[i].push_back(i < j);
    log return table;
}();
static const vvb gtTable = []() {
    vvb table(10);
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j) table[i].push_back(i > j);
    log return table;
}();
static const vvb leTable = []() {
    vvb table(10);
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j) table[i].push_back(i <= j);
    log return table;
}();
static const vvb geTable = []() {
    vvb table(10);
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j) table[i].push_back(i >= j);
    log return table;
}();
static const vvb eqTable = []() {
    vvb table(10);
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j) table[i].push_back(i == j);
    log return table;
}();
static const vvb neTable = []() {
    vvb table(10);
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j) table[i].push_back(i != j);
    log return table;
}();

pDb operator+(const Digit& a, const Digit& b){ log return addTable[a.val - '0'][b.val - '0'];}
pDb operator-(const Digit& a, const Digit& b){ log return subTable[a.val - '0'][b.val - '0'];}
pDD operator*(const Digit& a, const Digit& b){ log return mulTable[a.val - '0'][b.val - '0'];}
whole Digit::operator*(const whole& num) const{ log return num * *this;}
pDD operator/(const Digit& a, const Digit& b){ log return divTable[a.val - '0'][b.val - '0'];}
bool operator<(const Digit& a, const Digit& b) { log return ltTable[a.val - '0'][b.val - '0']; }
bool operator>(const Digit& a, const Digit& b) { log return gtTable[a.val - '0'][b.val - '0']; }
bool operator<=(const Digit& a, const Digit& b) { log return leTable[a.val - '0'][b.val - '0']; }
bool operator>=(const Digit& a, const Digit& b) { log return geTable[a.val - '0'][b.val - '0']; }
bool operator==(const Digit& a, const Digit& b) { log return eqTable[a.val - '0'][b.val - '0']; }
bool operator!=(const Digit& a, const Digit& b) { log return neTable[a.val - '0'][b.val - '0']; }

// pDD operator+(const Digit& a, const Digit& b) {
//     int x = a.val - '0';
//     int y = b.val - '0';
//     int res = x + y;
//     log return {Digit(res % 10), Digit(res / 10)};
// }

// pDD operator-(const Digit& a, const Digit& b) {
//     int x = a.val - '0';
//     int y = b.val - '0';
//     int res = x - y;
//     if (res >= 0)
//         log return {Digit(res), Digit(0)};
//     else
//         log return {Digit(10 + res), Digit(1)};
// }

// pDD operator*(const Digit& a, const Digit& b) {
//     int x = a.val - '0';
//     int y = b.val - '0';
//     int res = x * y;
//     log return {Digit(res % 10), Digit(res / 10)};
// }

pDb Digit::operator+=(const Digit& other) {
    pDb result = *this + other;
    *this = result.first;
    log return result;
}
pDb Digit::operator-=(const Digit& other) {
    pDb result = *this - other;
    *this = result.first;
    log return result;
}
pDD Digit::operator*=(const Digit& other) {
    pDD result = *this * other;
    *this = result.first;
    log return result;
}

// bool operator<(const Digit& a, const Digit& b) { log return a.val < b.val; }
// bool operator>(const Digit& a, const Digit& b) { log return a.val > b.val; }
// bool operator<=(const Digit& a, const Digit& b) { log return a.val <= b.val; }
// bool operator>=(const Digit& a, const Digit& b) { log return a.val >= b.val; }
// bool operator==(const Digit& a, const Digit& b) { log return a.val == b.val; }
// bool operator!=(const Digit& a, const Digit& b) { log return a.val != b.val; }

ostream& operator<<(ostream& os, const Digit& d) {
    os << d.val;
    return os;
}
istream& operator>>(istream& is, Digit& d) {
    char c;
    is >> c;
    if (!Digit::isValidChar(c)) {
        throw invalid_argument("Digit::>>() c = " + to_string(c));
    } else {
        d.val = c;
    }
    log return is;
}

Digit::operator char() const { log return val; }
Digit::operator int() const { log return val - '0'; }
Digit::operator short() const { log return static_cast<short>(val - '0'); }
Digit::operator unsigned int() const { log return static_cast<unsigned int>(val - '0'); }
Digit::operator ull() const { log return static_cast<ull>(val - '0'); }
Digit::operator unsigned short() const { log return static_cast<unsigned short>(val - '0'); }
Digit::operator string() const { log return string(1, val); }
Digit::operator bool() const{ log return val != '0';}

#pragma endregion

#pragma region whole

bool whole::emptyto0(){
    if(empty()){
        push_back('0');
        log return true;
    }
    log return false;
}
// Digit whole::back() const{
//     if(empty()) log return '0';
//     log return val.back();
// }
// Digit whole::front() const{
//     if(empty()) log return '0';
//     log return val.front();
// }
// Utility: Check if number is zero
bool whole::isZero() const{ log return end() == begin() + 1 && !front();}
bool whole::valid() const{ return (bool)back();}
// Digit& whole::front(){
//     if(empty()) val.push_back('0');
//     log return val.front();
// }
// Digit& whole::back(){
//     if(empty()) val.push_back('0');
//     log return val.back();
// }
// whole& whole::push_back(const Digit& d){
//     if(isZero()) front() = d;
//     else val.push_back(d);
//     log return *this;
// }
// whole& whole::pop_back(){
//     val.pop_back();
//     if(empty()) push_back('0');
//     log return *this;
// }
// size_t whole::size() const{ log return val.size();}
// whole& whole::resize(const size_t& new_size){
//     val.resize(new_size);
//     log return *this;
// }
// vD::iterator whole::begin(){ log return val.begin();}
// vD::const_iterator whole::begin() const{ log return val.begin();}
// vD::iterator whole::end(){ log return val.end();}
// vD::const_iterator whole::end() const{ log return val.end();}
// void whole::clear(){ val.clear();}
// vD::iterator whole::erase(vD::iterator it){ log return val.erase(it);}
// whole& whole::insert(vD::iterator it, const Digit& d, const size_t& n){
//     val.insert(it, n, d);
//     log return *this;
// }
// whole& whole::assign(const size_t& n, const Digit& d){
//     val.assign(n, d);
//     log return *this;
// }
// whole& whole::assign(vD::const_iterator start1, vD::const_iterator end1){
//     val.assign(start1, end1);
//     log return *this;
// }

// Utility: Remove ending zeros
whole& whole::removeEndingZeros(){
    while(!empty() && !back()){ pop_back();}
    log return *this;
}
// String constructor
whole::whole(const char* s): whole(string(s)){log}
whole::whole(const string& s){
    RS try{
        resize(s.size());
        auto it = end();
        for(char ch : s){
            if(ch == '/') break;
            if(!isdigit(ch)) throw "whole::whole() Invalid digit";
            --it;
            *it = ch;
        }
        removeEndingZeros();
    } catch(const char* str){
        cout << str << " s " << s;  
        abort();
    }
}
// Copy constructor
// whole::whole(const whole& other): val(other.val){log}
whole::whole(const double& other): whole(((int2)other).magnitude){log}// ERROR POSSIBILITY
whole::whole(const vD& v1): vD(v1){log}
whole::whole(const Digit& d): vD({d}){log}
whole::whole(vD::const_iterator start1, vD::const_iterator end1){
    RS try{// warning! may end with zeros
        if(start1 > end1) throw invalid_argument("whole::whole()");
        for(auto it=start1; it!=end1; ++it){ push_back(*it);}
    } catch(const exception& e){
        cout << e.what() << " &start1 " << &start1 << endl;
        cout << "&end1 " << &end1;
        abort();
    }
}
whole::whole(const whole& other, const size_t& start1, const size_t& end1){
    RS try{
        size_t temp = other.size();
        if(start1 < 0) throw invalid_argument("whole::whole()");
        if(start1 >= temp) throw invalid_argument("whole::whole()");
        if(end1 != -1){
            if(start1 > end1) throw invalid_argument("whole::whole()");
            if(end1 > temp) throw invalid_argument("whole::whole()");
            for(size_t i=start1; i!=end1; ++i) push_back(other[i]);
        }else for(size_t i=start1; i!=temp; ++i) push_back(other[i]);
    } catch(const exception& e){
        cout << e.what() << " start1 " << start1 << endl;
        cout << "end1 " << end1 << " other " << other;
        abort();
    }
}
// Copy helper
// void whole::copy(const whole& other){
//     whole answer = other;
//     log return answer;
// }
// Assignment
// whole& whole::operator=(const whole& other){
//     if(this != &other){ val = other.val;}
//     cout << "*this " << *this << " other " << other << endl;
//     log return *this;
// }
// Destructor
// whole::~whole(){ clear();}

// Comparison operators
bool whole::operator==(const whole& rhs) const{ log return static_cast<const vD&>(*this) == static_cast<const vD&>(rhs);}
//     RS try{
//         if(size() < rhs.size()) log return false;
//         if(size() > rhs.size()) log return false;
//         auto it1 = end() - 1;
//         auto it2 = rhs.end() - 1;
//         while(it1 != begin()){
//             if(*it1 > *it2) log return false;
//             if(*it1 < *it2) log return false;
//             it1--;
//             it2--;
//         }
//         log return *it1 == *it2;
//     } catch(const exception& e){
//         cout << "whole::==() const " << e.what() << endl;
//         cout << "rhs " << rhs << " *this " << *this;
//         abort();
//     }
// }
bool whole::operator!=(const whole& rhs) const{ log return static_cast<const vD&>(*this) != static_cast<const vD&>(rhs);}
bool whole::operator<(const whole& rhs) const{ log return static_cast<const vD&>(*this) < static_cast<const vD&>(rhs);}
//     if(size() < rhs.size()) log return true;
//     if(size() > rhs.size()) log return false;
//     auto it1 = end() - 1;
//     auto it2 = rhs.end() - 1;
//     while(it1 != begin()){
//         if(*it1 > *it2) log return false;
//         if(*it1 < *it2) log return true;
//         it1--;
//         it2--;
//     }
//     log return *it1 < *it2;
// }
bool whole::operator>(const whole& rhs) const{ log return static_cast<const vD&>(*this) > static_cast<const vD&>(rhs);}
bool whole::operator<=(const whole& rhs) const{ log return static_cast<const vD&>(*this) <= static_cast<const vD&>(rhs);}
bool whole::operator>=(const whole& rhs) const{ log return static_cast<const vD&>(*this) >= static_cast<const vD&>(rhs);}

// Addition
whole whole::operator+(const whole& rhs) const{
    // if(rhs.isZero()) log return *this;
    whole result;
    pDb curr;
    bool carry = false;
    // cout << "carry " << carry << endl;
    auto it_this = begin();
    auto it_rhs = rhs.begin();
    while(it_this != end() && it_rhs != rhs.end()){
        curr = *it_this + *it_rhs;
        // cout << "carry " << carry << endl;
        if(carry) curr.second |= !(++curr.first);
        carry = curr.second;
        result.push_back(curr.first);
        ++it_this;
        ++it_rhs;
        // cout << "result " << result << endl;
    }
    while(it_this != end()){
        curr = *it_this + carry;
        carry = curr.second;
        result.push_back(curr.first);
        ++it_this;
    }
    while(it_rhs != rhs.end()){
        curr = *it_rhs + carry;
        carry = curr.second;
        result.push_back(curr.first);
        ++it_rhs;
    }
    if(carry) result.push_back('1');
    // if(result.empty()) log return result.push_back('0');
    log return result;
}
whole& whole::add(const whole& rhs){
    // if(size() == 1) push_back('0');
    if(empty()) push_back('0');
    log return add(rhs, begin() + 1);
}
whole& whole::add(const whole& rhs, vD::iterator it_this){
    RS try{
        // if(rhs.isZero()) log return *this;
        if(it_this < begin() || it_this > end()) throw invalid_argument("whole::add() wrong iterator, rhs "
            + (string)rhs + " *this " + (string)*this);
        // if(isZero() && empty()) it_this = erase(it_this);
        // if(it_this == end()){ return *this = rhs;}
        auto it_rhs = rhs.begin();
        bool carry = false;
        while(it_this != end() && it_rhs != rhs.end()){
            if(carry) carry = !++*it_this;
            carry |= (*it_this += *it_rhs).second;
            ++it_this;
            ++it_rhs;
        }
        while(it_rhs != rhs.end()){
            push_back(*it_rhs);
            if(carry) carry = !++back();
            ++it_rhs;
        }
        while(carry && it_this != end()){
            carry = !++*it_this;
            ++it_this;
        }
        if(carry) push_back('1');
        // if(empty()) log return push_back('0');
        log return *this;
    } catch(const exception& e){
        cout << e.what() << endl << "*this " << *this;
        cout << " it_this " << &*it_this << " begin() ";
        cout << &*begin() << " end() " << &*end() << endl;
        abort();
    }
}
whole& whole::operator+=(const whole& rhs){ log return add(rhs, begin());}
// Subtraction (assumes *this >= rhs)
whole& whole::subtract(const whole& rhs, vD::iterator it_this, vD::const_iterator it_rhs){
    RS try{
        // if(rhs.isZero()) log return *this;
        if(it_this < begin() || it_this > end()) throw invalid_argument("whole::subtract() wrong iterator");
        if(it_rhs < rhs.begin() || it_rhs > rhs.end()) throw invalid_argument("whole::subtract() wrong iterator");
        if(it_this == end()){
            if(it_rhs == rhs.end()) return *this;
            else throw invalid_argument("whole::subtract() wrong iterator");
        }
        // if(isZero() && empty()) it_this = erase(it_this);
        bool borrow = false;
        while(it_rhs != rhs.end()){
            if(it_this == end()) throw invalid_argument("whole::subtract() rhs > *this");
            if(borrow) borrow = (--*it_this != '9');
            borrow |= (*it_this -= *it_rhs).second;
            ++it_this;
            ++it_rhs;
        }
        while(borrow && it_this != end()){
            borrow = (--*it_this == '9');
            ++it_this;
        }
        if(borrow) throw invalid_argument("whole::subtract() rhs > *this");
        // if(empty()) log return push_back('0');
        log return removeEndingZeros();
    } catch(const exception& e){
        cout << e.what() << endl << "*this " << *this;
        cout << " &it_this " << &it_this << " &it_rhs " << &it_rhs;
        abort();
    }
}
whole& whole::subtract(const whole& rhs, vD::iterator it_this){ log return subtract(rhs, it_this, rhs.begin());}
whole whole::operator-(const whole& rhs) const{
    RS try{
        // if(rhs.isZero()) log return *this;
        whole result;
        pDb curr;
        bool borrow = false;
        auto it_this = begin();
        auto it_rhs = rhs.begin();
        while(it_rhs != rhs.end()){
            if(it_this == end()) throw invalid_argument("whole::-() rhs > *this");
            curr = *it_this - *it_rhs;
            if(borrow) curr.second |= (--curr.first == '9');
            borrow = curr.second;
            result.push_back(curr.first);
            ++it_this;
            ++it_rhs;
        }
        while(it_this != end()){
            curr = *it_this - borrow;
            borrow = curr.second;
            result.push_back(curr.first);
            ++it_this;
        }
        if(borrow) throw invalid_argument("rhs > *this");
        log return result.removeEndingZeros();
    } catch(const exception& e){
        cout << "whole::-() " << e.what() << endl;
        cout << "rhs " << rhs << " *this " << *this;
        abort();
    }
}
whole& whole::operator-=(const whole& rhs){
    log return subtract(rhs, begin());
    // RS try{
    //     if(rhs.isZero()) log return *this;
    //     auto it1 = begin();
    //     auto it2 = rhs.begin();
    //     bool borrow;
    //     while(it2 != rhs.end()){
    //         if(borrow) borrow = (--*it1 == '9');
    //         borrow |= (*it1 -= *it2).second;
    //         it1++;
    //         it2++;
    //     }
    //     if(borrow) throw invalid_argument("rhs > *this");
    //     log return removeEndingZeros();
    // } catch(const exception& e){
    //     cout << "whole::-=() " << e.what() << endl;
    //     cout << "rhs " << rhs << " *this " << *this;
    //     abort();
    // }
}
// Pre-increment: ++x
whole& whole::operator++(){
    // *this = *this + whole("1");
    // log return *this;
    log return *this += 1;
}
// Post-increment: x++
whole whole::operator++(int){
    whole temp(*this);
    ++(*this);
    log return temp;
}
// Pre-decrement: --x
whole& whole::operator--(){
    RS try{
        if(empty()){ throw underflow_error("whole::-() whole cannot be negative.");}
        // *this = *this - whole("1");
        // log return *this;
        return *this -= 1;
    } catch(const exception& e){
        cout << e.what() << " *this " << *this;
        abort();
    }
}
// Post-decrement: x--
whole whole::operator--(int){
    whole temp = *this;
    --(*this);
    log return temp;
}
int2 whole::operator-() const{ log return -(int2)*this;}// CHECK THIS

// Output
ostream& operator<<(ostream& os, const whole& obj){
    if(obj.empty()) os << 0;
    else for(auto it=obj.end(); it!=obj.begin(); it--) os << *(it-1);
    log return os;
}
// Input
istream& operator>>(istream& is, whole& bn){
    string s;
    is >> s;
    bn.clear();
    bn = whole(s);
    log return is;
}

whole whole::multiply(const Digit& d, vD::const_iterator it_this) const{
    RS try{
        if(it_this < begin() || it_this > end()) throw invalid_argument("wrong iterator");
        if(d == 0 || it_this == end()) log return 0;
        if(d == 1) log return whole(it_this, end());
        // if(isZero()) log return *this;
        whole result;
        pDD curr;
        Digit carry;
        while(!*it_this){// MIRACLE
            result.push_back('0');
            ++it_this;
            if(it_this == end()) throw invalid_argument("ending with 0");
        }
        while(it_this!=end()){
            curr = *it_this * d;
            carry = (curr.second += (curr.first += carry).second).first;
            result.push_back(curr.first);
            ++it_this;
        }
        if(carry) result.push_back(carry);
        // log return result.removeEndingZeros();
        log return result;
    } catch(const exception& e){
        cout << "whole::multiply() const " << e.what() << endl;
        cout << "d " << d << " *this " << *this << endl;
        cout << "&it_this " << &it_this << " begin() " << &*begin() << " end() " << &*end();
        abort();
    }
}
whole whole::operator*(const Digit& d) const{ log return multiply(d, begin());}
whole whole::operator*(const whole& rhs) const{
    // if(isZero()) log return 0;
    if(empty() || rhs.empty()) return 0;
    auto it_this = begin();
    auto it_rhs = rhs.begin();
    whole result;
    while(!*it_this){
        ++it_this;
        result.push_back('0');
        if(it_this == end()) throw invalid_argument("whole::* ending with 0, *this "
            + (string)*this + " rhs, " + (string)rhs);
    }
    while(!*it_rhs){
        ++it_rhs;
        result.push_back('0');
        if(it_rhs == rhs.end()) throw invalid_argument("whole::* rhs ending with 0, *this "
            + (string)*this + " rhs, " + (string)rhs);
    }
    // auto it_result = result.empty() ? result.begin() : result.end() - 1;
    auto it_result = result.end();
    while(it_this != end()){// POSSIBLE ERROR
        // cout << "result " << result << " *this " << *this << " rhs " << rhs << endl;
        cout << "result.begin() " << &*result.begin() << " it_result " << &*it_result << endl;
        if(it_result == result.end()) result.push_back('0');// This step ensures that if it_result dont go beyond result.end()
        cout << "result.begin() " << &*result.begin() << " it_result " << &*it_result << endl;
        result.add(rhs.multiply(*it_this, it_rhs), it_result);
        ++it_result;
        ++it_this;
    }
    log return result.removeEndingZeros();
}
rational whole::operator*(const rational& rhs) const{ log return (rational)*this * rhs;}
whole& whole::multiply(const Digit& d, vD::iterator it_this){
    RS try{
        if(it_this < begin() || it_this > end()) throw invalid_argument("wrong iterator");
        if(d == 0) log return *this = 0;
        if(d == 1 || it_this == end()) log return *this;
        // if(isZero()) log return *this;
        pDD curr;
        Digit carry;
        while(!*it_this){
            ++it_this;
            if(it_this == end()) throw invalid_argument("ending with 0");
        }
        while(it_this!=end()){
            curr = *it_this * d;
            carry = (curr.second += (curr.first += carry).second).first;
            *it_this = curr.first;
            ++it_this;
        }
        if(carry) push_back(carry);
        log return removeEndingZeros();
    } catch(const exception& e){
        cout << "whole::multiply() " << e.what() << endl;
        cout << "d " << d << " *this " << *this << endl;
        cout << "&it_this " << &it_this;
        abort();
    }
}
whole& whole::operator*=(const Digit& d){ log return multiply(d, begin());}
whole& whole::operator*=(const whole& rhs){ log return *this = *this * rhs;}
bool whole::right_greater(const whole& rhs) const{
    RS try{
        if(rhs.empty()) return true;
        if(empty()) return false;
        auto it_this = end() - 1;
        auto it_rhs = rhs.end() - 1;
        while(it_this != begin() && it_rhs != rhs.begin() && *it_this == *it_rhs){
            it_rhs--;
            it_this--;
        }
        log return *it_this <= *it_rhs;
    } catch(const exception& e){
        cout << e.what() << " whole::right_greater" << endl;
        cout << "rhs " << rhs << " *this " << *this;
        abort();
    }
}
Digit whole::division_helper2(const whole& divisor) const{
    if(divisor.empty()) throw invalid_argument("whole::division_helper2");
    if(empty()) return '0';
    auto it_this = end() - 1;
    auto it_divisor = divisor.end() - 1;
    pDD temp = back()/divisor.back();
    Digit quotient = temp.first;
    if(temp.second || !quotient) log return quotient;
    while(it_this != begin() && it_divisor != divisor.begin()){
        it_this--;
        it_divisor--;
        if(!*it_divisor){
            if(!*it_this) continue;
            else log return quotient;
        }
        temp = *it_this / *it_divisor;
        if(temp.first < quotient) log return (quotient - '1').first;
        if(temp.first > quotient || temp.second) log return quotient;
    }
    if(it_divisor == divisor.begin()) log return quotient;
    cout << "whole::division_helper2 should not have reached this stage" << endl;
    log return '0';// because *this < divisor
}
whole whole::division_helper1(const whole& divisor, vD::const_iterator it_divisor){
    RS try{
        size_t result_size = size() - divisor.size();
        if(result_size < 0) return 0;
        auto it_this = end() - divisor.size();
        if(divisor.right_greater(*this)) ++result_size;
        else it_this--;
        whole result;
        result.resize(result_size);
        auto it_result = result.end() - 1;
        for (size_t i=0; i<result_size; ++i) {
            if(it_this < begin()) throw runtime_error("*this too small unexpected");
            Digit count = division_helper2(divisor);
            whole minute = divisor.multiply(count, it_divisor);
            subtract(minute, it_this);
            *it_result = count;
            it_this--;
            it_result--;
        }
        log return result;
    } catch(const exception& e){
        cout << e.what() << "whole::division_helper1() " << endl << "*this";
        cout << *this << " divisor " << divisor << " &it_divisor " << &it_divisor;
        abort();
    }
}
whole whole::operator/(const whole& divisor) const{
    RS try{// *this is dividend
        if(divisor.empty()) throw domain_error("Division by zero");
        if(*this < divisor) log return '0';
        // Count and remove trailing zeros (i.e., leading zeros in base-10)
        size_t tz_this = 0, tz_divisor = 0;
        auto it_this = begin();
        auto it_divisor = divisor.begin();
        while (*it_this == '0'){
            ++it_this;
            ++tz_this;
            if(it_this == end()) throw invalid_argument("ending with 0");
        }
        while (divisor[tz_divisor] == '0'){
            ++it_divisor;
            ++tz_divisor;
            if(it_divisor == divisor.end()) throw domain_error("rhs ending with 0");
        }

        whole trimmedDividend(it_this, end());
        // whole trimmedDivisor(divisor.begin() + tz_divisor, divisor.end());

        whole quotient = trimmedDividend.division_helper1(divisor, it_divisor);

        // whole current;
        // for (size_t i = trimmedDividend.size() - 1; i >= 0; --i) {
        //     current.insert(current.begin(), trimmedDividend[i]);
        //     Digit count;
        //     while (!(current < trimmedDivisor)) {
        //         current = current - trimmedDivisor;
        //         ++count;
        //     }
        //     quotient.insert(quotient.begin(), count);
        // }

        // Remove leading zeros from quotient
        // quotient.removeEndingZeros();
        size_t diff = tz_this - tz_divisor;
        if(diff > 0) quotient.insert(quotient.begin(), diff, '0');
        else quotient.assign(quotient.begin() - diff, quotient.end());
        // Append trailing zeros equal to the net gain from divisor's zeros
        // int trailingZeroBoost = max((size_t)0, tz_dividend - tz_divisor);
        // quotient.insert(quotient.begin(), '0', trailingZeroBoost);
        log return quotient;
    } catch(const exception& e){
        cout << "whole::/() const" << e.what() << endl;
        cout << "divisor " << divisor << " *this " << *this;
        abort();
    }
    // RS try{
    //     if (rhs.isZero()) throw invalid_argument("Division by zero");
    //     whole quotient;
    //     whole current;
    //     quotient.resize(size());
    //     auto it_quotient = quotient.end();
    //     for (size_t i = size() - 1; i >= 0; --i) {
    //         current.insert(current.begin(), val[i]);// SCOPE FOR IMPROVEMENT
    //         Digit count = current.divide(rhs);
    //         current -= rhs * count;
    //         *(--it_quotient) = count;
    //     }
    //     log return quotient.removeEndingZeros();
    // } catch(const exception& e){
    //     cout << "whole::/() const" << e.what() << endl;
    //     cout << "rhs " << rhs << " *this " << *this;
    //     abort();
    // }
////                                                                        
    // RS try{
    //     if(rhs.isZero()) throw invalid_argument("Division by zero");
    //     if(isZero()) log return 0;
    //     if(*this < rhs) log return 0;
    //     whole quotient;
    //     quotient.resize(size() - rhs.size() + rhs.right_greater(*this));
}
whole& whole::operator/=(const whole& rhs){ log return *this = *this / rhs;}
whole whole::operator^(const whole& rhs) const{
    if(rhs == 0) log return '1';
    if(rhs == 1) log return *this;
    whole result = *this ^ (rhs / 2);
    result *= result;
    if((rhs % 2) != 0) result *= *this;
    log return result;
}
whole& whole::operator^=(const whole& rhs){ log return *this = *this ^ rhs;}
whole& whole::modulo_helper(const whole& divisor, vD::const_iterator it_divisor){
    RS try{
        size_t result_size = size() - divisor.size();
        if(result_size < 0) return *this;
        auto it_this = end() - divisor.size();
        if(divisor.right_greater(*this)) ++result_size;
        else it_this--;
        whole result;
        result.resize(result_size);
        auto it_result = result.end() - 1;
        for (size_t i=0; i<result_size; ++i) {
            if(it_this < begin()) throw runtime_error("*this too small unexpected");
            Digit count = division_helper2(divisor);
            whole minute = divisor.multiply(count, it_divisor);
            subtract(minute, it_this);
            *it_result = count;
            it_this--;
            it_result--;
        }
        log return *this;
    } catch(const exception& e){
        cout << e.what() << "whole::division_helper1() " << endl << "*this";
        cout << *this << " divisor " << divisor << " &it_divisor " << &it_divisor;
        abort();
    }
}
whole whole::operator%(const whole& divisor) const{
    // log return *this - divisor * (*this / divisor);
    RS try{// *this is dividend
        if(divisor.empty()) throw domain_error("Division by zero");
        if(*this < divisor) log return *this;
        size_t tz_this = 0, tz_divisor = 0;
        auto it_this = begin();
        auto it_divisor = divisor.begin();
        while (*it_this == '0'){
            ++it_this;
            ++tz_this;
            if(it_this == end()) throw invalid_argument("ending with 0");
        }
        while (divisor[tz_divisor] == '0'){
            ++it_divisor;
            ++tz_divisor;
            if(it_divisor == divisor.end()) throw domain_error("rhs ending with 0");
        }

        whole trimmedDividend(it_this, end());
        // whole trimmedDivisor(divisor.begin() + tz_divisor, divisor.end());
        trimmedDividend.modulo_helper(divisor, it_divisor);
        trimmedDividend.insert(trimmedDividend.begin(), tz_divisor, '0');
        return trimmedDividend;
    } catch(const exception& e){
        cout << "whole::div const" << e.what() << endl;
        cout << "divisor " << divisor << " *this " << *this;
        abort();
    }
}
pww whole::div(const whole& divisor) const{
    RS try{// *this is dividend
        if(divisor.empty()) throw domain_error("Division by zero");
        if(*this < divisor) log return {'0', *this};
        size_t tz_this = 0, tz_divisor = 0;
        auto it_this = begin();
        auto it_divisor = divisor.begin();
        while (*it_this == '0'){
            ++it_this;
            ++tz_this;
            if(it_this == end()) throw invalid_argument("ending with 0");
        }
        while (divisor[tz_divisor] == '0'){
            ++it_divisor;
            ++tz_divisor;
            if(it_divisor == divisor.end()) throw domain_error("rhs ending with 0");
        }

        whole trimmedDividend(it_this, end());
        // whole trimmedDivisor(divisor.begin() + tz_divisor, divisor.end());
        whole quotient = trimmedDividend.division_helper1(divisor, it_divisor);

        size_t diff = tz_this - tz_divisor;
        if(diff > 0) quotient.insert(quotient.begin(), diff, '0');
        else quotient.assign(quotient.begin() - diff, quotient.end());
        // Append trailing zeros equal to the net gain from divisor's zeros
        // int trailingZeroBoost = max((size_t)0, tz_dividend - tz_divisor);
        // quotient.insert(quotient.begin(), '0', trailingZeroBoost);
        log return {quotient, trimmedDividend};
    } catch(const exception& e){
        cout << "whole::div const" << e.what() << endl;
        cout << "divisor " << divisor << " *this " << *this;
        abort();
    }
//     RS try{
//         if (rhs.isZero()) throw invalid_argument("Division by zero");
//         whole quotient;
//         whole current;
//         quotient.resize(size());
//         auto it_quotient = quotient.end();
//         for (size_t i = size() - 1; i >= 0; --i) {
//             current.insert(current.begin(), val[i]);// SCOPE FOR IMPROVEMENT
//             Digit count = current.divide(rhs);
//             current -= rhs * count;
//             *(--it_quotient) = count;
//         }
//         log return {quotient.removeEndingZeros(), current};
//     } catch(const exception& e){
//         cout << "whole::/() const" << e.what() << endl;
//         cout << "rhs " << rhs << " *this " << *this;
//         abort();
//     }
}

// HCF using Euclidean Algorithm
whole whole::HCF(const whole& other) const{
    whole a = *this;
    whole b = other;
    while (b){
        whole temp = a % b;
        a = b;
        b = temp;
    }
    log return a;
}
sw whole::prime() const{// all prime numbers smaller than *this
    sw answer;
    bool counter = false;
    for(whole curr=2; curr<*this; ++curr){
        counter = 1;
        for(auto& p:answer) if(curr % p){
            counter = 0;
            break;
        }
        if(counter) answer.insert(curr);
    }
    log return answer;
}
sw whole::factors() const{
    if(*this == 1) log return {1};
    whole first = 2;
    while(!(*this % first)) ++first;
    sw temp = (*this/first).factors();
    sw answer = temp;
    for(auto& factor:temp) answer.insert(factor * first);
    log return answer;
}
whole whole::largest_factor() const{
    whole curr = 1;
    while(*this % curr) ++curr;
    log return *this/curr;
}

whole::operator bool() const{ log return !empty() && !isZero();}
whole::operator int() const{
    ull val = static_cast<ull>(*this);
    if (val > static_cast<ull>(numeric_limits<int>::max()))
        throw overflow_error("whole to int overflow");
    log return static_cast<int>(val);
}
whole::operator unsigned int() const{
    ull val = static_cast<ull>(*this);
    if (val > numeric_limits<unsigned int>::max())
        throw overflow_error("whole to unsigned int overflow");
    log return static_cast<unsigned int>(val);
}
whole::operator long() const{
    ull val = static_cast<ull>(*this);
    if (val > static_cast<ull>(numeric_limits<long>::max()))
        throw overflow_error("whole to long overflow");
    log return static_cast<long>(val);
}
whole::operator ll() const{
    ull val = static_cast<ull>(*this);
    if (val > static_cast<ull>(numeric_limits<ll>::max()))
        throw overflow_error("whole to ll overflow");
    log return static_cast<ll>(val);
}
whole::operator ull() const{
    ull result = 0;
    for(auto it=begin(); it!=end(); ++it){
        if (result > (numeric_limits<ull>::max() - (int)*it) / 10)
            throw overflow_error("whole to ull overflow");
        result = result * 10 + (int)*it;
    }
    log return result;
}
whole::operator size_t() const{
    ull val = static_cast<ull>(*this);
    if (val > static_cast<ull>(numeric_limits<size_t>::max()))
        throw overflow_error("whole to size_t overflow");
    log return static_cast<size_t>(val);
}
whole::operator string() const{// prints in reverse
    string result;
    for(auto& d:*this) result.push_back((char)d);
    if(result.empty()) result.push_back('0');
    return result;
}

void whole::constructFromUnsigned(ull value){
    // if(value == 0) *this = 0;
    clear();
    while(value){
        push_back(value - 10 * (value/10));
        value /= 10;
    }
}
whole::whole(bool value){ constructFromUnsigned(value ? 1 : 0);}
whole::whole(int value){ constructFromUnsigned(value < 0 ? -static_cast<ll>(value) : value);}
whole::whole(unsigned int value){ constructFromUnsigned(value);}
whole::whole(long value){ constructFromUnsigned(value < 0 ? -static_cast<ll>(value) : value);}
whole::whole(ul value){ constructFromUnsigned(value);}
whole::whole(ll value){ constructFromUnsigned(value < 0 ? -value : value);}
whole::whole(ull value){ constructFromUnsigned(value);}

#pragma endregion

#pragma region int2
int2::int2(): isNegative(false), magnitude("0"){log}
int2::int2(const char* s){
    if(*s == '-') isNegative = true;
    if(*s == '+' || *s == '-') ++s;
    magnitude = whole(string(s));
}
int2::int2(const string& s){
    // cout << "s = " << s;RS
    if(s[0] == '-'){
        isNegative = true;
        magnitude = whole(s.substr(1));
    }else{
        isNegative = false;
        magnitude = whole((s[0] == '+' ? s.substr(1) : s));
    }
    // cout << "*this = " << *this;RS

}
int2::int2(const int2& other){
    isNegative = other.isNegative;
    magnitude = other.magnitude;
}
int2::int2(const double& other): int2(((rational)other).numerator){log}
int2& int2::operator=(const int2& other){
    if(this != &other){
        isNegative = other.isNegative;
        magnitude = other.magnitude;
    }
    log return *this;
}

// Helper: Add |a| + |b|
int2 int2::addMagnitudes(const int2& a, const int2& b){
    int2 result;
    result.isNegative = a.isNegative;
    result.magnitude = a.magnitude + b.magnitude;
    log return result;
}
// Helper: Subtract |a| - |b|, assumes |a| >= |b|
int2 int2::subtractMagnitudes(const int2& a, const int2& b){
    int2 result;
    result.isNegative = a.isNegative;
    result.magnitude = a.magnitude - b.magnitude;
    log return result;
}

// Pre-increment: ++x
int2& int2::operator++() {
    *this = *this + 1;
    log return *this;
}

// Post-increment: x++
int2 int2::operator++(int) {
    int2 temp = *this;
    ++(*this);
    log return temp;
}

// Pre-decrement: --x
int2& int2::operator--() {
    *this = *this - 1;
    log return *this;
}

// Post-decrement: x--
int2 int2::operator--(int) {
    int2 temp = *this;
    --(*this);
    log return temp;
}

// Addition
int2 int2::operator+(const int2& rhs) const{
    if(isNegative == rhs.isNegative){
        log return addMagnitudes(*this, rhs);}
    else{
        if(magnitude >= rhs.magnitude){
            log return subtractMagnitudes(*this, rhs);}
        else{
            int2 res = subtractMagnitudes(rhs, *this);
            res.isNegative = rhs.isNegative;
            log return res;
        }
    }
}
int2& int2::operator+=(const int2& rhs){
    *this = *this + rhs;
    log return *this;
}
// Subtraction
int2 int2::operator-(const int2& rhs) const{
    int2 neg_rhs = rhs;
    neg_rhs.isNegative = !rhs.isNegative;
    log return *this + neg_rhs;
}
int2& int2::operator-=(const int2& rhs){
    *this = *this - rhs;
    log return *this;
}
// Multiplication
int2 int2::operator*(const int2& rhs) const{
    int2 result;
    result.isNegative = (isNegative != rhs.isNegative);
    result.magnitude = magnitude * rhs.magnitude;
    log return result;
}
int2& int2::operator*=(const int2& rhs){
    *this = *this * rhs;
    log return *this;
}
rational int2::operator*(const rational& rhs) const{ log return (rational)*this * rhs;}

// Division
int2 int2::operator/(const int2& rhs) const{
    if(rhs.magnitude == whole("0"))
        throw invalid_argument("Division by zero");

    int2 result;
    result.isNegative = (isNegative != rhs.isNegative);
    result.magnitude = magnitude / rhs.magnitude;
    log return result;
}
pi2i2 int2::div(const int2& rhs) const{
    if(rhs.magnitude == whole("0"))
        throw invalid_argument("Division by zero");
    pi2i2 result = make_pair(result.first.magnitude, result.second.magnitude);
    if(result.first.isNegative && result.second.isNegative){
        result.first--;
        result.second += rhs;
    }
    log return result;
}

int2 int2::operator-() const{
    // cout << "*this = " << *this;RS
    int2 result = *this;
    if (result != 0) {
        result.isNegative = !result.isNegative;
    }
    // cout << "*this = " << *this;RS
    log return result;
}
int2& int2::operator/=(const int2& rhs){
    *this = *this / rhs;
    log return *this;
}
// Modulus
int2 int2::operator%(const int2& rhs) const{
    int2 result;
    result.isNegative = isNegative;
    result.magnitude = magnitude % rhs.magnitude;
    log return result;
}
int2& int2::operator%=(const int2& rhs){
    *this = *this % rhs;
    log return *this;
}
// Exponentiation
int2 int2::operator^(const whole& rhs) const{
    int2 result;
    result.isNegative = this->isNegative && (bool)(rhs % whole("2"));
    result.magnitude = magnitude ^ rhs;
    log return result;
}
int2& int2::operator^=(const whole& rhs){
    *this = *this ^ rhs;
    log return *this;
}
// Comparisons
bool int2::operator==(const int2& rhs) const{
    log return isNegative == rhs.isNegative && magnitude == rhs.magnitude;
}
bool int2::operator!=(const int2& rhs) const{
    log return !(*this == rhs);
}
bool int2::operator<(const int2& rhs) const{
    if(isNegative != rhs.isNegative)
        log return isNegative;
    if(isNegative)
        log return rhs.magnitude < magnitude;
    log return magnitude < rhs.magnitude;
}
bool int2::operator>(const int2& rhs) const{
    log return rhs < *this;
}
bool int2::operator<=(const int2& rhs) const{
    log return !(*this > rhs);
}
bool int2::operator>=(const int2& rhs) const{
    log return !(*this < rhs);
}

// HCF
int2 int2::HCF(const int2& other) const{
    int2 a = *this, b = other;
    a.isNegative = b.isNegative = false;
    int2 result;
    result.magnitude = a.magnitude.HCF(b.magnitude);
    result.isNegative = false;
    log return result;
}

// Output
ostream& operator<<(ostream& os, const int2& bi){
    if(bi.isNegative && !(bi.magnitude == whole("0")))
        os << '-';
    os << bi.magnitude;
    log return os;
}

// Input
istream& operator>>(istream& is, int2& bi){
    string s;
    is >> s;
    bi = int2(s);
    log return is;
}

int2::operator bool() const{ log return static_cast<bool>(magnitude);}
int2::operator int() const{
    ll val = static_cast<ll>(*this);
    if (val < numeric_limits<int>::min() || val > numeric_limits<int>::max())
        throw overflow_error("int2 to int overflow");
    log return static_cast<int>(val);
}
int2::operator unsigned int() const{
    ull val = static_cast<ull>(*this);
    if (val > numeric_limits<unsigned int>::max())
        throw overflow_error("int2 to unsigned int overflow");
    log return static_cast<unsigned int>(val);
}
int2::operator long() const{
    ll val = static_cast<ll>(*this);
    if (val < numeric_limits<long>::min() || val > numeric_limits<long>::max())
        throw overflow_error("int2 to long overflow");
    log return static_cast<long>(val);
}
int2::operator ul() const{
    ull val = static_cast<ull>(*this);
    if (val > numeric_limits<ul>::max())
        throw overflow_error("int2 to ul overflow");
    log return static_cast<ul>(val);
}
int2::operator ll() const{
    ull mag = static_cast<ull>(magnitude);
    if (isNegative) {
        if (mag > static_cast<ull>(numeric_limits<ll>::max()) + 1)
            throw overflow_error("int2 to ll overflow");
        log return -static_cast<ll>(mag);
    } else {
        if (mag > static_cast<ull>(numeric_limits<ll>::max()))
            throw overflow_error("int2 to ll overflow");
        log return static_cast<ll>(mag);
    }
}
int2::operator ull() const{
    if (isNegative)
        throw overflow_error("Negative int2 to unsigned cast");
    log return static_cast<ull>(magnitude);
}
int2::operator rational() const{ log return (rational)*this;}

int2::int2(bool value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(int value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -static_cast<ll>(value) : value);
}
int2::int2(unsigned int value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(long value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -static_cast<ll>(value) : value);
}
int2::int2(ul value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(ll value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -value : value);
}
int2::int2(ull value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(const whole& value){ magnitude = value;}
#pragma endregion

#pragma region rational
// Simplify the rational number
rational& rational::simplify(){
    if(numerator == 0){
        denominator = 1;
        log return *this;
    }
    whole gcdVal = numerator.magnitude.HCF(denominator);
    numerator /= int2(gcdVal);
    denominator /= gcdVal;
    log return *this;
}

rational::rational(const char* s){
    // cout << "s = " << s;RS
    // cout << "string(s) = " << string(s);RS
    denominator.clear();
    numerator.magnitude.clear();

    const char* t = s;
    while(*t != '/' && *t != '\0'){
        // cout << "*t = " << *t;RS
        ++t;
    }
    // cout << "*t = " << *t;RS
    if(*t == '\0'){
        *this = int2(string(s));
        // cout << "*this = " << *this;RS
        log return;
    }
    ++t;
    // cout << "string(s) = " << string(s);RS
    // cout << "string(t) = " << string(t);RS
    numerator = int2(string(s));
    // cout << "numerator = " << numerator;RS
    denominator = whole(string(t));
    // cout << "denominator = " << denominator;RS
    simplify();
    // cout << "*this = " << *this;RS
}
rational::rational(const string& s){ *this = rational(&s[0]);}
// Constructors
rational::rational() : numerator(0), denominator(1){log}
rational::rational(const int2& num) : numerator(num), denominator(1){log}
rational::rational(const int2& num, const whole& denom) : numerator(num), denominator(denom){
    if(denominator == 0) throw invalid_argument("Denominator cannot be zero.");
    simplify();
}
rational::rational(const rational& other){
    numerator = other.numerator;
    denominator = other.denominator;
    simplify();
}
rational& rational::operator=(const rational& other){
    // cout << "*this = " << *this;RS
    // cout << "other = " << other;RS
    if(this != &other){
        numerator = other.numerator;
        denominator = other.denominator;
    }
    simplify();
    log return *this;
}

// Arithmetic Operators
rational rational::operator+(const rational& rhs) const{
    whole lcm = (denominator * rhs.denominator) / denominator.HCF(rhs.denominator);
    int2 left = numerator * int2(lcm / denominator);
    int2 right = rhs.numerator * int2(lcm / rhs.denominator);
    log return rational(left + right, lcm).simplify();
}
rational rational::operator-(const rational& rhs) const{
    whole lcm = (denominator * rhs.denominator) / denominator.HCF(rhs.denominator);
    int2 left = numerator * int2(lcm / denominator);
    int2 right = rhs.numerator * int2(lcm / rhs.denominator);
    log return rational(left - right, lcm).simplify();
}
rational rational::operator*(const rational& rhs) const{
    int2 newNumerator = numerator * rhs.numerator;
    whole newDenominator = denominator * rhs.denominator;
    log return rational(newNumerator, newDenominator).simplify();
}
rational rational::operator/(const rational& rhs) const{
    if(rhs.numerator == 0) throw invalid_argument("Division by zero");
    int2 newNumerator = numerator * int2(rhs.denominator);
    whole newDenominator = denominator * rhs.numerator.magnitude;
    if(rhs.numerator < 0) newNumerator = -newNumerator;
    log return rational(newNumerator, newDenominator).simplify();
}
rational rational::operator^(const int2& exponent) const{
    // cout << "exponent = " << exponent;RS
    if(exponent == 0) log return rational(1);
    // rational base = *this;
    // rational result(1);
    // for (whole i = 0; i < exponent.magnitude; ++i) result *= base;
    // if(exponent < 0) log return rational(int2(result.denominator), whole(result.numerator.magnitude));
    // log return result;
    if(exponent.isNegative) log return (rational)1 /(*this ^ (-exponent));
    if(exponent == 1) log return *this;
    rational result = *this ^ (exponent.magnitude / 2);
    result *= result;
    if(exponent.magnitude % 2) result *= *this;
    log return result.simplify();
}
rational rational::under_root(const whole& n, const rational& precision) const{
    rational prev = 1;
    rational New = ((prev * (n - 1) + *this * (prev ^ (-n))) / n).round_down();
    while(New - prev > precision && prev - New > precision){
        prev = New;
        New = ((prev * (n - 1) + *this * (prev ^ (-n))) / n).round_down();
    }
    log return New;
}
rational rational::exp(const rational& exponent, const rational& precision) const{
    if(exponent < 0) log return ((rational)1/(*this)).exp(-exponent, precision);
    log return (*this ^ exponent.numerator).under_root(exponent.denominator, precision);
}

// Compound assignment operators
rational& rational::operator+=(const rational& rhs){
    *this = *this + rhs;
    log return *this;
}
rational& rational::operator-=(const rational& rhs){
    *this = *this - rhs;
    log return *this;
}
rational& rational::operator*=(const rational& rhs){
    *this = *this * rhs;
    log return *this;
}
rational& rational::operator/=(const rational& rhs){
    *this = *this / rhs;
    log return *this;
}
rational rational::operator-() const{
    log return rational(-numerator, denominator);
}

// Comparison operators
bool rational::operator==(const rational& rhs) const{
    log return numerator == rhs.numerator && denominator == rhs.denominator;
}
bool rational::operator!=(const rational& rhs) const{ log return !(*this == rhs);}
bool rational::operator<(const rational& rhs) const{
    log return numerator * int2(rhs.denominator) < rhs.numerator * int2(denominator);
}
bool rational::operator<=(const rational& rhs) const{
    log return *this < rhs || *this == rhs;
}
bool rational::operator>(const rational& rhs) const{ log return !(*this <= rhs);}
bool rational::operator>=(const rational& rhs) const{ log return !(*this < rhs);}

// Accessors
int2 rational::getNumerator() const{ log return numerator;}
whole rational::getDenominator() const{ log return denominator;}
ostream& operator<<(ostream& os, const rational& obj){
    os << obj.numerator << "/" << obj.denominator;
    log return os;
}
istream& operator>>(istream& is, rational& obj){
    string s; 
    is >> s;
    obj = rational(s);
    log return is;
}
pir rational::mixed() const{
    pi2i2 temp = numerator.div(denominator);
    log return make_pair(temp.first, rational(temp.second, denominator));
}
rational rational::next(){
    simplify();
    rational answer = *this;
    sw s1 = denominator.factors();
    rational min = 1;
    for(auto& factor:s1){
        rational temp = (rational)1 - (rational)(numerator%factor)/factor;
        if(min > temp) min = temp;
    }
    min.denominator = denominator;
    log return (*this + min).simplify();
}
rational rational::prev(){
    simplify();
    rational answer = *this;
    sw s1 = denominator.factors();
    rational min = 1;
    for(auto& factor:s1){
        rational temp = (rational)(numerator%factor)/factor;
        if(min > temp) min = temp;
    }
    min.denominator = denominator;
    log return (*this - min).simplify();
}
rational rational::find_middle(const rational& other) const{
    pir left = mixed();
    pir right = other.mixed();
    if(left.first != right.first)
        log return (left.first + right.first)/2;
    rational answer = left.first;
    rational& l = left.second;
    rational& r = right.second;
    whole count = 0;
    while(l.mixed().first == r.mixed().first){
        l *= 10;
        r *= 10;
        ++count;
    }
    log return answer + (rational)(l.mixed().first + r.mixed().first)
        /((rational)2 * (rational)10 ^ count);
}
rational rational::round_down(const whole& digits){
    simplify();
    whole temp = (whole)10 ^ digits;
    log return (rational)(*this * temp).mixed().first / temp;
}
rational rational::abs() const{
    rational answer = *this;
    answer.numerator = numerator.magnitude;
    log return answer;
}

rational::operator bool() const{ log return static_cast<bool>(numerator);}
rational::operator int() const{
    ll val = static_cast<ll>(*this);
    if (val < numeric_limits<int>::min() || val > numeric_limits<int>::max())
        throw overflow_error("rational to int overflow");
    log return static_cast<int>(val);
}
rational::operator unsigned int() const{
    ull val = static_cast<ull>(*this);
    if (val > numeric_limits<unsigned int>::max())
        throw overflow_error("rational to unsigned int overflow");
    log return static_cast<unsigned int>(val);
}
rational::operator long() const{
    ll val = static_cast<ll>(*this);
    if (val < numeric_limits<long>::min() || val > numeric_limits<long>::max())
        throw overflow_error("rational to long overflow");
    log return static_cast<long>(val);
}
rational::operator ul() const{
    ull val = static_cast<ull>(*this);
    if (val > numeric_limits<ul>::max())
        throw overflow_error("rational to ul overflow");
    log return static_cast<ul>(val);
}
rational::operator ll() const{
    // ull mag = static_cast<ull>(magnitude);
    // if (isNegative) {
    //     if (mag > static_cast<ull>(numeric_limits<ll>::max()) + 1)
    //         throw overflow_error("rational to ll overflow");
    //     log return -static_cast<ll>(mag);
    // } else {
    //     if (mag > static_cast<ull>(numeric_limits<ll>::max()))
    //         throw overflow_error("rational to ll overflow");
    //     log return static_cast<ll>(mag);
    // }
    log return static_cast<ll>(mixed().first);
}
rational::operator ull() const{
    if (numerator.isNegative)
        throw overflow_error("Negative rational to unsigned cast");
    log return static_cast<ull>(mixed().first);
}
rational::operator double() const{ log return (ll)numerator / (ll)denominator;}

rational::rational(bool value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(int value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(unsigned int value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(long value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(ul value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(ll value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(ull value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(const whole& value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(double value){
    bool sign = value < 0;
    if(sign) value = -value;
    whole count = 0;
    while(value <= DBL_MAX / 2){
        value *= 2;
        ++count;
    }
    rational temp = (ull)value;
    while(count){
        temp /= 2;
        count--;
    }
    if(sign) temp.numerator.isNegative = true;
    *this = temp;
}
rational::rational(float value){
    bool sign = value < 0;
    if(sign) value = -value;
    whole count = 0;
    while(value <= DBL_MAX / 2){
        value *= 2;
        ++count;
    }
    *this = (ull)value;
    while(count){
        *this /= 2;
        count--;
    }
    if(sign) numerator.isNegative = true;
}
#pragma endregion

int main(){ 
    whole a(908);
    whole b(552);
    cout << a << " " << b << " ";
    cout << a * b;
    log return 0;
}