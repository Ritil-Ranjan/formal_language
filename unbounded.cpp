#include "unbounded.h"
#include <stdexcept>
#include <limits>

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
    ull n = container.size();
    n = pow(2, n);
    sT temp;
    result.insert(temp);
    for(ull i=1; i<n; i++){
        temp.clear();
        ull j = i;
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

#pragma region whole
// Utility: Remove leading zeros
whole& whole::removeLeadingZeros(){
    while(head != tail && head->digit == 0){
        Node* temp = head;
        head = head->next;
        head->prev = nullptr;
        delete temp;
    }
    return *this;
}
// Utility: Check if number is zero
bool whole::isZero() const{
    return head == tail && head->digit == 0;
}
// Default constructor
whole::whole(){ head = tail = new Node(0);}
// String constructor
whole::whole(const char* s){
    head = tail = nullptr;
    *this = whole(string(s));
}
whole::whole(const string& s){
    // cout << "s[0]= "<<s[0] << " s[1]="<<s[1]<<endl;
    // cout << "in whole, s = " << s << endl; RS
    head = tail = nullptr;
    for(char ch : s){
        if(ch == '/') break;
        if(!isdigit(ch)) throw invalid_argument("Invalid digit");
        Node* newNode = new Node(ch - '0');
        // cout << "ok1";RS
        if(!head){
            head = tail = newNode;
            // cout << "ok2";RS
            // cout << "*this = " << *this;RS
        } else{
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        // cout << "ch= " << ch << " *this= " << *this; RS
    }
    // cout << "*this= " << *this << " this= " << this; RS
    removeLeadingZeros();
    // cout << "*this= " << *this << " this= " << this; RS
}
// Copy constructor
whole::whole(const whole& other){
    head = tail = nullptr;
    for(Node* curr = other.head; curr; curr = curr->next){
        Node* newNode = new Node(curr->digit);
        if(!head) head = tail = newNode;
        else{
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
}
whole::whole(const double& other): whole(((int2)other).magnitude){}
// Copy helper
// void whole::copy(const whole& other){
//     whole answer = other;
//     return answer;
// }
// Assignment
whole& whole::operator=(const whole& other){
    if(this != &other){
        clear();
        copy(other);
    }
    return *this;
}
// Destructor
whole::~whole(){ clear();}
void whole::clear(){
    while(head){
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    head = tail = nullptr;
}

// Comparison operators
bool whole::operator==(const whole& rhs) const{
    Node *a = head, *b = rhs.head;
    while(a && b){
        if(a->digit != b->digit) return false;
        a = a->next;
        b = b->next;
    }
    return !a && !b;
}
bool whole::operator!=(const whole& rhs) const{ return !(*this == rhs);}
bool whole::operator<(const whole& rhs) const{
    Node *a = head, *b = rhs.head;
    int lenA = 0, lenB = 0;
    for (Node* p = a; p; p = p->next) lenA++;
    for (Node* p = b; p; p = p->next) lenB++;
    if (lenA != lenB) return lenA < lenB;
    while (a && b){
        if (a->digit != b->digit) return a->digit < b->digit;
        a = a->next;
        b = b->next;
    }
    return false;
}
bool whole::operator>(const whole& rhs) const{ return rhs < *this;}
bool whole::operator<=(const whole& rhs) const{ return !(*this > rhs);}
bool whole::operator>=(const whole& rhs) const{ return !(*this < rhs);}

// Pre-increment: ++x
whole& whole::operator++(){
    *this = *this + whole("1");
    return *this;
}
// Post-increment: x++
whole whole::operator++(int){
    whole temp = *this;
    ++(*this);
    return temp;
}
// Pre-decrement: --x
whole& whole::operator--(){
    if (*this == whole("0")){
        throw std::underflow_error("whole cannot be negative.");
    }
    *this = *this - whole("1");
    return *this;
}
// Post-decrement: x--
whole whole::operator--(int){
    whole temp = *this;
    --(*this);
    return temp;
}
int2 whole::operator-() const{ return -(int2)*this;}
// Addition
whole whole::operator+(const whole& rhs) const{
    whole result;
    result.clear();
    result.head = result.tail = nullptr;

    Node *a = tail, *b = rhs.tail;
    int carry = 0;

    while (a || b || carry){
        int sum = carry;
        if (a){ sum += a->digit; a = a->prev; }
        if (b){ sum += b->digit; b = b->prev; }

        Node* newNode = new Node(sum % 10);
        carry = sum / 10;

        newNode->next = result.head;
        if (result.head) result.head->prev = newNode;
        result.head = newNode;
        if (!result.tail) result.tail = newNode;
    }

    return result;
}
whole& whole::operator+=(const whole& rhs){
    *this = *this + rhs;
    return *this;
}

// HCF using Euclidean Algorithm
whole whole::HCF(const whole& other) const{
    whole a = *this;
    whole b = other;
    while (!b.isZero()){
        whole temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}
sw whole::prime() const{
    sw answer;
    bool counter;
    for(whole curr=2; curr<*this; curr++){
        counter = 1;
        for(auto& p:answer) if(curr % p){
            counter = 0;
            break;
        }
        if(counter) answer.insert(curr);
    }
    return answer;
}
sw whole::factors() const{
    if(*this == 1) return {1};
    whole first = 2;
    while(!(*this % first)) first++;
    sw temp = (*this/first).factors();
    sw answer = temp;
    for(auto& factor:temp) answer.insert(factor * (whole)2);
    return answer;
}
whole whole::largest_factor() const{
    whole curr = 1;
    while(*this % curr) curr++;
    return *this/curr;
}
// Output
ostream& operator<<(ostream& os, const whole& bn){
    for (whole::Node* p = bn.head; p; p = p->next)
        os << p->digit;
    return os;
}
// Input
istream& operator>>(istream& is, whole& bn){
    string s;
    is >> s;
    bn.clear();
    bn = whole(s);
    return is;
}

// Subtraction (assumes *this >= rhs)
whole whole::operator-(const whole& rhs) const{
    if (*this < rhs) throw invalid_argument("Negative result not allowed");

    whole result;
    result.clear();
    result.head = result.tail = nullptr;

    Node *a = tail, *b = rhs.tail;
    int borrow = 0;

    while (a || b){
        int sub = (a ? a->digit : 0) - (b ? b->digit : 0) - borrow;
        if (sub < 0){
            sub += 10;
            borrow = 1;
        } else{
            borrow = 0;
        }

        Node* newNode = new Node(sub);
        newNode->next = result.head;
        if (result.head) result.head->prev = newNode;
        result.head = newNode;
        if (!result.tail) result.tail = newNode;

        if (a) a = a->prev;
        if (b) b = b->prev;
    }

    result.removeLeadingZeros();
    return result;
}
whole& whole::operator-=(const whole& rhs){
    *this = *this - rhs;
    return *this;
}
whole mult_help(whole This, whole rhs){
    while(rhs.tail->digit == 0){
        rhs.tail = rhs.tail->prev;
        This.tail->next = rhs.tail->next;
        This.tail->next->prev = This.tail;
        if(!rhs) throw "mult_help() rhs = 0";
        if(!rhs.tail) throw "mult_help() rhs.tail = nullptr";
    }
    return This * rhs;
}
whole whole::operator*(const whole& rhs) const{
    if(!rhs) return 0;
    if(!rhs.tail) throw "whole::* () rhs.tail = nullptr";
    if(rhs.tail->digit == 0) return mult_help(*this, rhs);
    whole result("0");
    int pos = 0;

    for (Node* b = rhs.tail; b; b = b->prev, pos++){
        // cout << "result = " << result; RS
        whole temp;
        temp.clear();
        temp.head = temp.tail = nullptr;

        for (int i = 0; i < pos; i++){
            Node* zero = new Node(0);
            if (!temp.head) temp.head = temp.tail = zero;
            else{
                temp.tail->next = zero;
                zero->prev = temp.tail;
                temp.tail = zero;
            }
        }

        int carry = 0;
        for (Node* a = tail; a; a = a->prev){
            int prod = a->digit * b->digit + carry;
            Node* newNode = new Node(prod % 10);
            carry = prod / 10;

            newNode->next = temp.head;
            if (temp.head) temp.head->prev = newNode;
            temp.head = newNode;
            if (!temp.tail) temp.tail = newNode;
        }

        if (carry){
            Node* newNode = new Node(carry);
            newNode->next = temp.head;
            if (temp.head) temp.head->prev = newNode;
            temp.head = newNode;
        }

        result += temp;
    }

    result.removeLeadingZeros();
    return result;
}
rational whole::operator*(const rational& rhs) const{ return (rational)*this * rhs;}
whole& whole::operator*=(const whole& rhs){
    *this = *this * rhs;
    return *this;
}
whole div_help(whole This, whole rhs, bool op = 1){
    while(rhs.tail->digit == 0 && This.tail->digit == 0){
        rhs.tail = rhs.tail->prev;
        This.tail = This.tail->prev;
        delete rhs.tail->next;
        delete This.tail->next;
        rhs.tail->next = nullptr;
        This.tail->next = nullptr;
        if(!rhs) throw "div_help() rhs = 0";
        if(!rhs.tail) throw "div_help() rhs.tail = nullptr";
        if(!This) throw "div_help() This = 0";
        if(!This.tail) throw "div_help() This.tail = nullptr";
    }
    if(op) return This / rhs;
    return This % rhs;
}
whole whole::operator/(const whole& rhs) const{
    if(rhs.isZero()) throw invalid_argument("Division by zero");
    if(!rhs.tail) throw "whole::/ () rhs.tail = nullptr";
    if(isZero()) return 0;
    if(!tail) throw "whole::/ () tail = nullptr";
    if(rhs.tail->digit == 0 && tail->digit == 0){ return div_help(*this, rhs);}
    whole dividend = *this;
    whole divisor = rhs;
    whole quotient;
    whole current;

    for (Node* p = dividend.head; p; p = p->next){
        Node* newDigit = new Node(p->digit);
        if (!current.head) current.head = current.tail = newDigit;
        else{
            current.tail->next = newDigit;
            newDigit->prev = current.tail;
            current.tail = newDigit;
        }
        current.removeLeadingZeros();

        int q = 0;
        while (current >= divisor){
            current = current - divisor;
            q++;
        }

        Node* qNode = new Node(q);
        if (!quotient.head) quotient.head = quotient.tail = qNode;
        else{
            quotient.tail->next = qNode;
            qNode->prev = quotient.tail;
            quotient.tail = qNode;
        }
    }

    quotient.removeLeadingZeros();
    // At this point, 'current' holds the remainder
    // To extract the remainder, just return 'current' instead of 'quotient'
    // For division, return 'quotient'; for remainder, return 'current'
    return quotient;
}
whole& whole::operator/=(const whole& rhs){
    *this = *this / rhs;
    return *this;
}
whole whole::operator^(const whole& rhs) const{
    // whole result("1");
    // whole base = *this;
    // whole exponent = rhs;
    // whole zero("0");
    // whole one("1");
    // whole two("2");
    // while (!(exponent == zero)){
    //     if ((exponent % two) == one)
    //         result *= base;
    //     base *= base;
    //     exponent = exponent / two;
    // }
    // return result;

    if(rhs == 0) return whole("1");
    if(rhs == 1) return *this;
    whole result = *this ^ (rhs / 2);
    result *= result;
    if((rhs % 2) != 0) result *= *this;
    return result;
}
whole& whole::operator^=(const whole& rhs){
    *this = *this ^ rhs;
    return *this;
}
whole whole::operator%(const whole& divisor) const{
    if(divisor.isZero()) throw invalid_argument("Division by zero");
    if(!divisor.tail) throw "whole::/ () divisor.tail = nullptr";
    if(isZero()) return 0;
    if(!tail) throw "whole::/ () tail = nullptr";
    if(divisor.tail->digit == 0 && tail->digit == 0){ return div_help(*this, divisor, 0);}
    const whole& dividend = *this;
    whole current;

    for (Node* p=dividend.head; p; p=p->next){
        Node* newDigit = new Node(p->digit);
        if (!current.head) current.head = current.tail = newDigit;
        else{
            current.tail->next = newDigit;
            newDigit->prev = current.tail;
            current.tail = newDigit;
        }
        current.removeLeadingZeros();

        while (current >= divisor){
            current = current - divisor;
        }
    }
    current.removeLeadingZeros();
    return current;
}
pww whole::div(const whole& rhs) const{
    if (rhs.isZero()) throw invalid_argument("Division by zero");
    whole dividend = *this;
    whole divisor = rhs;
    whole quotient;
    whole current;

    for (Node* p = dividend.head; p; p = p->next){
        Node* newDigit = new Node(p->digit);
        if (!current.head) current.head = current.tail = newDigit;
        else{
            current.tail->next = newDigit;
            newDigit->prev = current.tail;
            current.tail = newDigit;
        }
        current.removeLeadingZeros();

        int q = 0;
        while (current >= divisor){
            current = current - divisor;
            q++;
        }

        Node* qNode = new Node(q);
        if (!quotient.head) quotient.head = quotient.tail = qNode;
        else{
            quotient.tail->next = qNode;
            qNode->prev = quotient.tail;
            quotient.tail = qNode;
        }
    }

    quotient.removeLeadingZeros();
    current.removeLeadingZeros();
    return make_pair(quotient, current);
}

whole::operator bool() const{ return !(this->isZero());}
whole::operator int() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > static_cast<unsigned long long>(std::numeric_limits<int>::max()))
        throw std::overflow_error("whole to int overflow");
    return static_cast<int>(val);
}
whole::operator unsigned int() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned int>::max())
        throw std::overflow_error("whole to unsigned int overflow");
    return static_cast<unsigned int>(val);
}
whole::operator long() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > static_cast<unsigned long long>(std::numeric_limits<long>::max()))
        throw std::overflow_error("whole to long overflow");
    return static_cast<long>(val);
}
whole::operator unsigned long() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned long>::max())
        throw std::overflow_error("whole to unsigned long overflow");
    return static_cast<unsigned long>(val);
}
whole::operator long long() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > static_cast<unsigned long long>(std::numeric_limits<long long>::max()))
        throw std::overflow_error("whole to long long overflow");
    return static_cast<long long>(val);
}
whole::operator unsigned long long() const{
    unsigned long long result = 0;
    for (Node* curr = head; curr; curr = curr->next){
        if (result > (numeric_limits<unsigned long long>::max() - curr->digit) / 10)
            throw overflow_error("whole to unsigned long long overflow");
        result = result * 10 + curr->digit;
    }
    return result;
}
whole::operator size_t() const{
    size_t result = 0;
    for (Node* curr = head; curr; curr = curr->next){
        if (result > (numeric_limits<size_t>::max() - curr->digit) / 10)
            throw overflow_error("whole to size_t overflow");
        result = result * 10 + curr->digit;
    }
    return result;
}

void whole::constructFromUnsigned(unsigned long long value){
    if(value == 0){
        head = new Node(0);
        tail = head;
        return;
    }
    head = nullptr;
    while(value > 0){
        int digit = value % 10;
        Node* newNode = new Node(digit);
        if(!head) head = tail = newNode;
        else{
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        value /= 10;
    }
}
whole::whole(bool value){ constructFromUnsigned(value ? 1 : 0);}
whole::whole(int value){ constructFromUnsigned(value < 0 ? -static_cast<long long>(value) : value);}
whole::whole(unsigned int value){ constructFromUnsigned(value);}
whole::whole(long value){ constructFromUnsigned(value < 0 ? -static_cast<long long>(value) : value);}
whole::whole(unsigned long value){ constructFromUnsigned(value);}
whole::whole(long long value){ constructFromUnsigned(value < 0 ? -value : value);}
whole::whole(unsigned long long value){ constructFromUnsigned(value);}
#pragma endregion // whole

#pragma region int2
int2::int2(): isNegative(false), magnitude("0"){}
int2::int2(const char* s){
    if(*s == '-') isNegative = true;
    if(*s == '+' || *s == '-') s++;
    magnitude = whole(string(s));
}
int2::int2(const std::string& s){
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
int2::int2(const double& other): int2(((rational)other).numerator){}
int2& int2::operator=(const int2& other){
    if(this != &other){
        isNegative = other.isNegative;
        magnitude = other.magnitude;
    }
    return *this;
}

// Helper: Add |a| + |b|
int2 int2::addMagnitudes(const int2& a, const int2& b){
    int2 result;
    result.isNegative = a.isNegative;
    result.magnitude = a.magnitude + b.magnitude;
    return result;
}
// Helper: Subtract |a| - |b|, assumes |a| >= |b|
int2 int2::subtractMagnitudes(const int2& a, const int2& b){
    int2 result;
    result.isNegative = a.isNegative;
    result.magnitude = a.magnitude - b.magnitude;
    return result;
}

// Pre-increment: ++x
int2& int2::operator++() {
    *this = *this + 1;
    return *this;
}

// Post-increment: x++
int2 int2::operator++(int) {
    int2 temp = *this;
    ++(*this);
    return temp;
}

// Pre-decrement: --x
int2& int2::operator--() {
    *this = *this - 1;
    return *this;
}

// Post-decrement: x--
int2 int2::operator--(int) {
    int2 temp = *this;
    --(*this);
    return temp;
}

// Addition
int2 int2::operator+(const int2& rhs) const{
    if(isNegative == rhs.isNegative)
        return addMagnitudes(*this, rhs);
    else{
        if(magnitude >= rhs.magnitude)
            return subtractMagnitudes(*this, rhs);
        else{
            int2 res = subtractMagnitudes(rhs, *this);
            res.isNegative = rhs.isNegative;
            return res;
        }
    }
}
int2& int2::operator+=(const int2& rhs){
    *this = *this + rhs;
    return *this;
}
// Subtraction
int2 int2::operator-(const int2& rhs) const{
    int2 neg_rhs = rhs;
    neg_rhs.isNegative = !rhs.isNegative;
    return *this + neg_rhs;
}
int2& int2::operator-=(const int2& rhs){
    *this = *this - rhs;
    return *this;
}
// Multiplication
int2 int2::operator*(const int2& rhs) const{
    int2 result;
    result.isNegative = (isNegative != rhs.isNegative);
    result.magnitude = magnitude * rhs.magnitude;
    return result;
}
int2& int2::operator*=(const int2& rhs){
    *this = *this * rhs;
    return *this;
}
rational int2::operator*(const rational& rhs) const{ return (rational)*this * rhs;}

// Division
int2 int2::operator/(const int2& rhs) const{
    if(rhs.magnitude == whole("0"))
        throw std::invalid_argument("Division by zero");

    int2 result;
    result.isNegative = (isNegative != rhs.isNegative);
    result.magnitude = magnitude / rhs.magnitude;
    return result;
}
pi2i2 int2::div(const int2& rhs) const{
    if(rhs.magnitude == whole("0"))
        throw std::invalid_argument("Division by zero");
    pi2i2 result = make_pair(result.first.magnitude, result.second.magnitude);
    if(result.first.isNegative && result.second.isNegative){
        result.first--;
        result.second += rhs;
    }
    return result;
}

int2 int2::operator-() const{
    // cout << "*this = " << *this;RS
    int2 result = *this;
    if (result != 0) {
        result.isNegative = !result.isNegative;
    }
    // cout << "*this = " << *this;RS
    return result;
}
int2& int2::operator/=(const int2& rhs){
    *this = *this / rhs;
    return *this;
}
// Modulus
int2 int2::operator%(const int2& rhs) const{
    int2 result;
    result.isNegative = isNegative;
    result.magnitude = magnitude % rhs.magnitude;
    return result;
}
int2& int2::operator%=(const int2& rhs){
    *this = *this % rhs;
    return *this;
}
// Exponentiation
int2 int2::operator^(const whole& rhs) const{
    int2 result;
    result.isNegative = this->isNegative && (bool)(rhs % whole("2"));
    result.magnitude = magnitude ^ rhs;
    return result;
}
int2& int2::operator^=(const whole& rhs){
    *this = *this ^ rhs;
    return *this;
}
// Comparisons
bool int2::operator==(const int2& rhs) const{
    return isNegative == rhs.isNegative && magnitude == rhs.magnitude;
}
bool int2::operator!=(const int2& rhs) const{
    return !(*this == rhs);
}
bool int2::operator<(const int2& rhs) const{
    if(isNegative != rhs.isNegative)
        return isNegative;
    if(isNegative)
        return rhs.magnitude < magnitude;
    return magnitude < rhs.magnitude;
}
bool int2::operator>(const int2& rhs) const{
    return rhs < *this;
}
bool int2::operator<=(const int2& rhs) const{
    return !(*this > rhs);
}
bool int2::operator>=(const int2& rhs) const{
    return !(*this < rhs);
}

// HCF
int2 int2::HCF(const int2& other) const{
    int2 a = *this, b = other;
    a.isNegative = b.isNegative = false;
    int2 result;
    result.magnitude = a.magnitude.HCF(b.magnitude);
    result.isNegative = false;
    return result;
}

// Output
std::ostream& operator<<(std::ostream& os, const int2& bi){
    if(bi.isNegative && !(bi.magnitude == whole("0")))
        os << '-';
    os << bi.magnitude;
    return os;
}

// Input
std::istream& operator>>(std::istream& is, int2& bi){
    std::string s;
    is >> s;
    bi = int2(s);
    return is;
}

int2::operator bool() const{ return static_cast<bool>(magnitude);}
int2::operator int() const{
    long long val = static_cast<long long>(*this);
    if (val < std::numeric_limits<int>::min() || val > std::numeric_limits<int>::max())
        throw std::overflow_error("int2 to int overflow");
    return static_cast<int>(val);
}
int2::operator unsigned int() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned int>::max())
        throw std::overflow_error("int2 to unsigned int overflow");
    return static_cast<unsigned int>(val);
}
int2::operator long() const{
    long long val = static_cast<long long>(*this);
    if (val < std::numeric_limits<long>::min() || val > std::numeric_limits<long>::max())
        throw std::overflow_error("int2 to long overflow");
    return static_cast<long>(val);
}
int2::operator unsigned long() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned long>::max())
        throw std::overflow_error("int2 to unsigned long overflow");
    return static_cast<unsigned long>(val);
}
int2::operator long long() const{
    unsigned long long mag = static_cast<unsigned long long>(magnitude);
    if (isNegative) {
        if (mag > static_cast<unsigned long long>(std::numeric_limits<long long>::max()) + 1)
            throw std::overflow_error("int2 to long long overflow");
        return -static_cast<long long>(mag);
    } else {
        if (mag > static_cast<unsigned long long>(std::numeric_limits<long long>::max()))
            throw std::overflow_error("int2 to long long overflow");
        return static_cast<long long>(mag);
    }
}
int2::operator unsigned long long() const{
    if (isNegative)
        throw std::overflow_error("Negative int2 to unsigned cast");
    return static_cast<unsigned long long>(magnitude);
}
int2::operator rational() const{ return (rational)*this;}

int2::int2(bool value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(int value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -static_cast<long long>(value) : value);
}
int2::int2(unsigned int value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(long value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -static_cast<long long>(value) : value);
}
int2::int2(unsigned long value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(long long value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -value : value);
}
int2::int2(unsigned long long value){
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
        return *this;
    }
    whole gcdVal = numerator.magnitude.HCF(denominator);
    numerator /= int2(gcdVal);
    denominator /= gcdVal;
    return *this;
}

rational::rational(const char* s){
    // cout << "s = " << s;RS
    // cout << "string(s) = " << string(s);RS
    denominator.clear();
    numerator.magnitude.clear();

    const char* t = s;
    while(*t != '/' && *t != '\0'){
        // cout << "*t = " << *t;RS
        t++;
    }
    // cout << "*t = " << *t;RS
    if(*t == '\0'){
        *this = int2(string(s));
        // cout << "*this = " << *this;RS
        return;
    }
    t++;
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
rational::rational() : numerator(0), denominator(1){}
rational::rational(const int2& num) : numerator(num), denominator(1){}
rational::rational(const int2& num, const whole& denom) : numerator(num), denominator(denom){
    if(denominator == 0) throw std::invalid_argument("Denominator cannot be zero.");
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
    return *this;
}

// Arithmetic Operators
rational rational::operator+(const rational& rhs) const{
    whole lcm = (denominator * rhs.denominator) / denominator.HCF(rhs.denominator);
    int2 left = numerator * int2(lcm / denominator);
    int2 right = rhs.numerator * int2(lcm / rhs.denominator);
    return rational(left + right, lcm).simplify();
}
rational rational::operator-(const rational& rhs) const{
    whole lcm = (denominator * rhs.denominator) / denominator.HCF(rhs.denominator);
    int2 left = numerator * int2(lcm / denominator);
    int2 right = rhs.numerator * int2(lcm / rhs.denominator);
    return rational(left - right, lcm).simplify();
}
rational rational::operator*(const rational& rhs) const{
    int2 newNumerator = numerator * rhs.numerator;
    whole newDenominator = denominator * rhs.denominator;
    return rational(newNumerator, newDenominator).simplify();
}
rational rational::operator/(const rational& rhs) const{
    if(rhs.numerator == 0) throw std::invalid_argument("Division by zero");
    int2 newNumerator = numerator * int2(rhs.denominator);
    whole newDenominator = denominator * rhs.numerator.magnitude;
    if(rhs.numerator < 0) newNumerator = -newNumerator;
    return rational(newNumerator, newDenominator).simplify();
}
rational rational::operator^(const int2& exponent) const{
    // cout << "exponent = " << exponent;RS
    if(exponent == 0) return rational(1);
    // rational base = *this;
    // rational result(1);
    // for (whole i = 0; i < exponent.magnitude; ++i) result *= base;
    // if(exponent < 0) return rational(int2(result.denominator), whole(result.numerator.magnitude));
    // return result;
    if(exponent.isNegative) return (rational)1 /(*this ^ (-exponent));
    if(exponent == 1) return *this;
    rational result = *this ^ (exponent.magnitude / 2);
    result *= result;
    if(exponent.magnitude % 2) result *= *this;
    return result.simplify();
}
rational rational::under_root(const whole& n, const whole& precision = 1e-10) const{
    rational prev = 1;
    rational New = ((prev * (n - 1) + *this * (prev ^ (-n))) / n).round_down();
    while(New - prev > precision && prev - New > precision){
        prev = New;
        New = ((prev * (n - 1) + *this * (prev ^ (-n))) / n).round_down();
    }
    return New;
}
rational rational::exp(const rational& exponent, const whole& precision = 1e-10) const{
    if(exponent < 0) return ((rational)1/(*this)).exp(-exponent, precision);
    return (*this ^ exponent.numerator).under_root(exponent.denominator, precision);
}

// Compound assignment operators
rational& rational::operator+=(const rational& rhs){
    *this = *this + rhs;
    return *this;
}
rational& rational::operator-=(const rational& rhs){
    *this = *this - rhs;
    return *this;
}
rational& rational::operator*=(const rational& rhs){
    *this = *this * rhs;
    return *this;
}
rational& rational::operator/=(const rational& rhs){
    *this = *this / rhs;
    return *this;
}
rational rational::operator-() const{
    return rational(-numerator, denominator);
}

// Comparison operators
bool rational::operator==(const rational& rhs) const{
    return numerator == rhs.numerator && denominator == rhs.denominator;
}
bool rational::operator!=(const rational& rhs) const{ return !(*this == rhs);}
bool rational::operator<(const rational& rhs) const{
    return numerator * int2(rhs.denominator) < rhs.numerator * int2(denominator);
}
bool rational::operator<=(const rational& rhs) const{
    return *this < rhs || *this == rhs;
}
bool rational::operator>(const rational& rhs) const{ return !(*this <= rhs);}
bool rational::operator>=(const rational& rhs) const{ return !(*this < rhs);}

// Accessors
int2 rational::getNumerator() const{ return numerator;}
whole rational::getDenominator() const{ return denominator;}
ostream& operator<<(ostream& os, const rational& obj){
    os << obj.numerator << "/" << obj.denominator;
    return os;
}
istream& operator>>(istream& is, rational& obj){
    string s; 
    is >> s;
    obj = rational(s);
    return is;
}
pir rational::mixed() const{
    pi2i2 temp = numerator.div(denominator);
    return make_pair(temp.first, rational(temp.second, denominator));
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
    return (*this + min).simplify();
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
    return (*this - min).simplify();
}
rational rational::find_middle(const rational& other) const{
    pir left = mixed();
    pir right = other.mixed();
    if(left.first != right.first)
        return (left.first + right.first)/2;
    rational answer = left.first;
    rational& l = left.second;
    rational& r = right.second;
    whole count = 0;
    while(l.mixed().first == r.mixed().first){
        l *= 10;
        r *= 10;
        count++;
    }
    return answer + (rational)(l.mixed().first + r.mixed().first)
        /((rational)2 * (rational)10 ^ count);
}
rational rational::round_down(const whole& digits = 10){
    simplify();
    whole temp = (whole)10 ^ digits;
    return (rational)(*this * temp).mixed().first / temp;
}
rational rational::abs() const{
    rational answer = *this;
    answer.numerator = numerator.magnitude;
    return answer;
}

rational::operator bool() const{ return static_cast<bool>(numerator);}
rational::operator int() const{
    long long val = static_cast<long long>(*this);
    if (val < std::numeric_limits<int>::min() || val > std::numeric_limits<int>::max())
        throw std::overflow_error("rational to int overflow");
    return static_cast<int>(val);
}
rational::operator unsigned int() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned int>::max())
        throw std::overflow_error("rational to unsigned int overflow");
    return static_cast<unsigned int>(val);
}
rational::operator long() const{
    long long val = static_cast<long long>(*this);
    if (val < std::numeric_limits<long>::min() || val > std::numeric_limits<long>::max())
        throw std::overflow_error("rational to long overflow");
    return static_cast<long>(val);
}
rational::operator unsigned long() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned long>::max())
        throw std::overflow_error("rational to unsigned long overflow");
    return static_cast<unsigned long>(val);
}
rational::operator long long() const{
    // unsigned long long mag = static_cast<unsigned long long>(magnitude);
    // if (isNegative) {
    //     if (mag > static_cast<unsigned long long>(std::numeric_limits<long long>::max()) + 1)
    //         throw std::overflow_error("rational to long long overflow");
    //     return -static_cast<long long>(mag);
    // } else {
    //     if (mag > static_cast<unsigned long long>(std::numeric_limits<long long>::max()))
    //         throw std::overflow_error("rational to long long overflow");
    //     return static_cast<long long>(mag);
    // }
    return static_cast<long long>(mixed().first);
}
rational::operator unsigned long long() const{
    if (numerator.isNegative)
        throw std::overflow_error("Negative rational to unsigned cast");
    return static_cast<unsigned long long>(mixed().first);
}
rational::operator double() const{
    return (ll)numerator / (ll)denominator;
}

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
rational::rational(unsigned long value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(long long value){
    denominator = 1;
    numerator = int2(value);
}
rational::rational(unsigned long long value){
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
        count++;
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
        count++;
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
    rational num1 = "5"; 
    int2 num2 = "-1";
    cout << num1 << " and " << num2 << endl;
    cout << (num1 ^ num2) << endl;
}
