#include "whole_number2.h"
#include <stdexcept>
#include <limits>

#pragma region whole
// Utility: Remove leading zeros
void whole::removeLeadingZeros(){
    while(head != tail && head->digit == 0){
        Node* temp = head;
        head = head->next;
        head->prev = nullptr;
        delete temp;
    }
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
    // cout << "s = " << s << endl; RS
    head = tail = nullptr;
    for(char ch : s){
        if(ch == '/') break;
        if(!isdigit(ch)) throw invalid_argument("Invalid digit");
        Node* newNode = new Node(ch - '0');
        if(!head){
            head = tail = newNode;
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
whole::whole(const whole& other){ copy(other);}
// Copy helper
void whole::copy(const whole& other){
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
whole whole::operator*(const whole& rhs) const{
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
whole& whole::operator*=(const whole& rhs){
    *this = *this * rhs;
    return *this;
}
whole whole::operator/(const whole& rhs) const{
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
        if (result > (std::numeric_limits<unsigned long long>::max() - curr->digit) / 10)
            throw std::overflow_error("whole to unsigned long long overflow");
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
#pragma endregion

// #ifndef main_def
// #define main_def
// int main(){
//     whole num1("0");
//     whole num2("0");
//     cout << num1 << " and " << num2 << endl;
//     cout << (num1 ^ num2) << endl;
// }
// #endif

//// At line 467, I want "341" to be treated as a string but it is treated as a bool.
//// How to resolve this issue without losing any constructor