#include <iostream>
#include <stdexcept>
#include <string>
#include <algorithm>

using namespace std;

class DigitNode {
public:
    int digit;
    DigitNode* next;
    DigitNode(int d) : digit(d), next(nullptr) {}
};

class WholeNumber {
private:
    DigitNode* head; // Least significant digit first
    void clear() {
        while (head) {
            DigitNode* temp = head;
            head = head->next;
            delete temp;
        }
        head = new DigitNode(0);
    }

    void copyFrom(const WholeNumber& other) {
        if (!other.head) {
            head = nullptr;
            return;
        }
        head = new DigitNode(other.head->digit);
        DigitNode* curr = head;
        for (DigitNode* p = other.head->next; p; p = p->next) {
            curr->next = new DigitNode(p->digit);
            curr = curr->next;
        }
    }

public:
    WholeNumber() : head(new DigitNode(0)) {}

    WholeNumber(int n) : head(nullptr) {
        if (n == 0) {
            head = new DigitNode(0);
            return;
        }
        while (n > 0) {
            DigitNode* node = new DigitNode(n % 10);
            node->next = head;
            head = node;
            n /= 10;
        }
    }

    WholeNumber(const string& s) : head(nullptr) {
        for (int i = s.size() - 1; i >= 0; --i) {
            if (!isdigit(s[i])) throw invalid_argument("Non-digit character in string");
            DigitNode* node = new DigitNode(s[i] - '0');
            node->next = head;
            head = node;
        }
        if (!head) head = new DigitNode(0);
    }

    WholeNumber(const WholeNumber& other) { copyFrom(other); }

    WholeNumber& operator=(const WholeNumber& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~WholeNumber() { clear(); }

    void print(ostream& os) const {
        string result;
        for (DigitNode* p = head; p; p = p->next)
            result.push_back(p->digit + '0');
        reverse(result.begin(), result.end());
        os << result;
    }

    friend ostream& operator<<(ostream& os, const WholeNumber& n) {
        n.print(os);
        return os;
    }

    WholeNumber& operator++();
    WholeNumber operator++(int);
    WholeNumber& operator--();
    WholeNumber operator--(int);

    WholeNumber operator+(const WholeNumber& rhs) const;
    WholeNumber operator-(const WholeNumber& rhs) const;
    WholeNumber operator*(const WholeNumber& rhs) const;
    WholeNumber operator/(const WholeNumber& rhs) const;
    WholeNumber operator%(const WholeNumber& rhs) const;
    WholeNumber operator^(int power) const;

    WholeNumber& operator+=(const WholeNumber& rhs);
    WholeNumber& operator-=(const WholeNumber& rhs);
    WholeNumber& operator*=(const WholeNumber& rhs);
    WholeNumber& operator/=(const WholeNumber& rhs);

    bool operator<(const WholeNumber& rhs) const;
    bool operator>(const WholeNumber& rhs) const;
    bool operator<=(const WholeNumber& rhs) const;
    bool operator>=(const WholeNumber& rhs) const;
    bool operator==(const WholeNumber& rhs) const;
    bool operator!=(const WholeNumber& rhs) const;

    int operator[](size_t index) const;

    static WholeNumber HCF(const WholeNumber& a, const WholeNumber& b);
    static WholeNumber LCM(const WholeNumber& a, const WholeNumber& b);

    void swap(WholeNumber& other);
    void shiftLeft(); // multiply by 10
    void shiftRight(); // divide by 10
};
// // 
// Full implementation of WholeNumber class with linked list-based digit storage
#include <iostream>
#include <stdexcept>
#include <string>
#include <algorithm>

using namespace std;

class DigitNode {
public:
    int digit;
    DigitNode* next;
    DigitNode(int d) : digit(d), next(nullptr) {}
};

class WholeNumber {
private:
    DigitNode* head; // Least significant digit first

    void clear() {
        while (head) {
            DigitNode* temp = head;
            head = head->next;
            delete temp;
        }
        head = new DigitNode(0);
    }

    void copyFrom(const WholeNumber& other) {
        if (!other.head) {
            head = nullptr;
            return;
        }
        head = new DigitNode(other.head->digit);
        DigitNode* curr = head;
        for (DigitNode* p = other.head->next; p; p = p->next) {
            curr->next = new DigitNode(p->digit);
            curr = curr->next;
        }
    }

    int length() const {
        int len = 0;
        for (DigitNode* p = head; p; p = p->next) ++len;
        return len;
    }

public:
    WholeNumber() : head(new DigitNode(0)) {}

    WholeNumber(int n) : head(nullptr) {
        if (n == 0) {
            head = new DigitNode(0);
            return;
        }
        while (n > 0) {
            DigitNode* node = new DigitNode(n % 10);
            node->next = head;
            head = node;
            n /= 10;
        }
    }

    WholeNumber(const string& s) : head(nullptr) {
        for (int i = s.size() - 1; i >= 0; --i) {
            if (!isdigit(s[i])) throw invalid_argument("Non-digit character in string");
            DigitNode* node = new DigitNode(s[i] - '0');
            node->next = head;
            head = node;
        }
        if (!head) head = new DigitNode(0);
    }

    WholeNumber(const WholeNumber& other) { copyFrom(other); }

    WholeNumber& operator=(const WholeNumber& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~WholeNumber() { clear(); }

    void print(ostream& os) const {
        string result;
        for (DigitNode* p = head; p; p = p->next)
            result.push_back(p->digit + '0');
        reverse(result.begin(), result.end());
        os << result;
    }

    friend ostream& operator<<(ostream& os, const WholeNumber& n) {
        n.print(os);
        return os;
    }

    WholeNumber operator+(const WholeNumber& rhs) const {
        WholeNumber result;
        delete result.head;
        result.head = nullptr;
        DigitNode *p = head, *q = rhs.head, *r = nullptr;
        int carry = 0;
        while (p || q || carry) {
            int sum = carry;
            if (p) { sum += p->digit; p = p->next; }
            if (q) { sum += q->digit; q = q->next; }
            DigitNode* node = new DigitNode(sum % 10);
            if (!result.head) result.head = r = node;
            else { r->next = node; r = node; }
            carry = sum / 10;
        }
        return result;
    }

    WholeNumber& operator+=(const WholeNumber& rhs) {
        *this = *this + rhs;
        return *this;
    }

    bool operator==(const WholeNumber& rhs) const {
        DigitNode *p = head, *q = rhs.head;
        while (p && q) {
            if (p->digit != q->digit) return false;
            p = p->next; q = q->next;
        }
        return !p && !q;
    }

    bool operator!=(const WholeNumber& rhs) const { return !(*this == rhs); }

    bool operator<(const WholeNumber& rhs) const {
        int len1 = length(), len2 = rhs.length();
        if (len1 != len2) return len1 < len2;
        string s1, s2;
        for (DigitNode* p = head; p; p = p->next) s1 += p->digit + '0';
        for (DigitNode* q = rhs.head; q; q = q->next) s2 += q->digit + '0';
        reverse(s1.begin(), s1.end());
        reverse(s2.begin(), s2.end());
        return s1 < s2;
    }

    bool operator>(const WholeNumber& rhs) const { return rhs < *this; }
    bool operator<=(const WholeNumber& rhs) const { return !(rhs < *this); }
    bool operator>=(const WholeNumber& rhs) const { return !(*this < rhs); }

    WholeNumber operator^(int power) const {
        WholeNumber result(1);
        for (int i = 0; i < power; ++i)
            result *= *this;
        return result;
    }

    WholeNumber operator*(const WholeNumber& rhs) const {
        WholeNumber result(0);
        int shift = 0;
        for (DigitNode* p = head; p; p = p->next) {
            WholeNumber temp;
            delete temp.head;
            temp.head = nullptr;
            for (int i = 0; i < shift; ++i) {
                DigitNode* zero = new DigitNode(0);
                zero->next = temp.head;
                temp.head = zero;
            }
            int carry = 0;
            for (DigitNode* q = rhs.head; q; q = q->next) {
                int prod = p->digit * q->digit + carry;
                carry = prod / 10;
                DigitNode* node = new DigitNode(prod % 10);
                node->next = temp.head;
                temp.head = node;
            }
            if (carry) {
                DigitNode* node = new DigitNode(carry);
                node->next = temp.head;
                temp.head = node;
            }
            result += temp;
            ++shift;
        }
        return result;
    }

    WholeNumber& operator*=(const WholeNumber& rhs) {
        *this = *this * rhs;
        return *this;
    }

    void shiftLeft() {
        DigitNode* node = new DigitNode(0);
        node->next = head;
        head = node;
    }

    void shiftRight() {
        if (!head) return;
        DigitNode* temp = head;
        head = head->next;
        delete temp;
        if (!head) head = new DigitNode(0);
    }

    static WholeNumber HCF(WholeNumber a, WholeNumber b) {
        while (b != WholeNumber(0)) {
            WholeNumber r = a - (a / b) * b;
            a = b;
            b = r;
        }
        return a;
    }

    static WholeNumber LCM(const WholeNumber& a, const WholeNumber& b) {
        return (a * b) / HCF(a, b);
    }
};

int main() {
    WholeNumber a("1234");
    WholeNumber b("567");

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "a + b = " << (a + b) << endl;
    cout << "a * b = " << (a * b) << endl;
    cout << "a ^ 2 = " << (a ^ 2) << endl;
    cout << "HCF(a, b) = " << WholeNumber::HCF(a, b) << endl;
    cout << "LCM(a, b) = " << WholeNumber::LCM(a, b) << endl;
    a.shiftLeft();
    cout << "a shifted left = " << a << endl;
    a.shiftRight();
    cout << "a shifted right = " << a << endl;
    return 0;
}
// //
// Continuation from previously defined WholeNumber class

#include <iostream>
#include <stdexcept>
#include <string>
#include <algorithm>

using namespace std;

// Define the full implementation for / and % operators

WholeNumber WholeNumber::operator/(const WholeNumber& rhs) const {
    if (rhs == WholeNumber(0)) throw domain_error("Division by zero");

    WholeNumber dividend = *this;
    WholeNumber divisor = rhs;
    WholeNumber quotient(0);
    WholeNumber current(0);

    string digits;
    DigitNode* p = head;
    while (p) {
        digits.push_back(p->digit + '0');
        p = p->next;
    }
    reverse(digits.begin(), digits.end());

    for (char ch : digits) {
        current = current * WholeNumber(10) + WholeNumber(ch - '0');
        int q = 0;
        while (current >= divisor) {
            current = current - divisor;
            q++;
        }
        quotient = quotient * WholeNumber(10) + WholeNumber(q);
    }
    return quotient;
}

WholeNumber WholeNumber::operator%(const WholeNumber& rhs) const {
    if (rhs == WholeNumber(0)) throw domain_error("Modulo by zero");

    WholeNumber dividend = *this;
    WholeNumber divisor = rhs;
    WholeNumber current(0);

    string digits;
    DigitNode* p = head;
    while (p) {
        digits.push_back(p->digit + '0');
        p = p->next;
    }
    reverse(digits.begin(), digits.end());

    for (char ch : digits) {
        current = current * WholeNumber(10) + WholeNumber(ch - '0');
        while (current >= divisor) {
            current = current - divisor;
        }
    }
    return current;
}

// Add a main function to demonstrate usage
int main() {
    WholeNumber a("12345");
    WholeNumber b("67");

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "a + b = " << (a + b) << endl;
    cout << "a - b = " << (a - b) << endl;
    cout << "a * b = " << (a * b) << endl;
    cout << "a / b = " << (a / b) << endl;
    cout << "a % b = " << (a % b) << endl;
    cout << "a ^ 3 = " << (a ^ 3) << endl;
    cout << "HCF(a, b) = " << WholeNumber::HCF(a, b) << endl;
    cout << "LCM(a, b) = " << WholeNumber::LCM(a, b) << endl;
    a.shiftLeft();
    cout << "a shifted left = " << a << endl;
    a.shiftRight();
    cout << "a shifted right = " << a << endl;
    return 0;
}
