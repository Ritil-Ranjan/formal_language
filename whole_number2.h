#ifndef BIGNUMBER_H
#define BIGNUMBER_H
#define pww pair<whole, whole>
#include <bits/stdc++.h>
using namespace std;

class whole{
private:
    struct Node{
        int digit;
        Node* prev;
        Node* next;
        Node(int d) : digit(d), prev(nullptr), next(nullptr){}
    };

    Node* head;
    Node* tail;
    bool isZero() const;
    void removeLeadingZeros();
    void copy(const whole& other);
    void clear();

public:
    whole();                      // Default constructor (0)
    whole(const string& s); // Construct from string
    whole(const char* s);
    whole(const whole& other); // Copy constructor
    whole& operator=(const whole& other); // Assignment operator
    ~whole();                    // Destructor

    void constructFromUnsigned(unsigned long long value);
    explicit whole(bool value);
    whole(int value);
    whole(unsigned int value);
    whole(long value);
    whole(unsigned long value);
    whole(long long value);
    whole(unsigned long long value);

    // Operator overloads
        // Pre-increment and post-increment
    whole& operator++();      // ++x
    whole operator++(int);    // x++

    // Pre-decrement and post-decrement
    whole& operator--();      // --x
    whole operator--(int);    // x--
    
    whole operator+(const whole& rhs) const;
    whole operator-(const whole& rhs) const;
    whole operator*(const whole& rhs) const;
    whole operator/(const whole& rhs) const;
    whole operator^(const whole& rhs) const;
    whole& operator+=(const whole& rhs);
    whole& operator-=(const whole& rhs);
    whole& operator*=(const whole& rhs);
    whole& operator/=(const whole& rhs);
    whole& operator^=(const whole& rhs);
    whole operator%(const whole& divisor) const;
    pww div(const whole& divisor) const;

    bool operator<(const whole& rhs) const;
    bool operator>(const whole& rhs) const;
    bool operator==(const whole& rhs) const;
    bool operator<=(const whole& rhs) const;
    bool operator>=(const whole& rhs) const;
    bool operator!=(const whole& rhs) const;

    whole HCF(const whole& other) const;
    friend ostream& operator<<(ostream& os, const whole& bn);
    friend istream& operator>>(istream& is, whole& bn);

    explicit operator bool() const;
    explicit operator int() const;
    explicit operator unsigned int() const;
    explicit operator long() const;
    explicit operator unsigned long() const;
    explicit operator long long() const;
    explicit operator unsigned long long() const;
};

#endif