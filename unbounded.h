#ifndef UNBOUNDED_H
#define UNBOUNDED_H
#define pww pair<whole, whole>
#define pi2i2 pair<int2, int2>
#define pir pair<int2, rational>
#define ll long long
#define ull unsigned ll
#define si short int
#define usi unsigned si
#define sw set<whole>
#define sr set<rational>
#include <bits/stdc++.h>
using namespace std;

whole mult_help(whole This, whole rhs);
whole div_help(whole This, whole rhs, bool type);
class rational;
class int2;
class whole{
private:
    struct Node{
        int digit;
        Node* prev;
        Node* next;
        Node(int d) : digit(d), prev(nullptr), next(nullptr){}
    };

    bool isZero() const;
    whole& removeLeadingZeros();
    void copy(const whole& other);

public:
    Node* head;// leftmost digit
    Node* tail;// rightmost digit
    void clear();
    whole();                      // Default constructor (0)
    whole(const string& s); // Construct from string
    whole(const char* s);
    whole(const whole& other); // Copy constructor
    whole(const double& other);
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
    int2 operator-() const;
    
    whole operator+(const whole& rhs) const;
    whole operator-(const whole& rhs) const;
    whole operator*(const whole& rhs) const;
    rational operator*(const rational& rhs) const;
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

    sw prime() const;
    sw factors() const;
    whole largest_factor() const;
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
    explicit operator size_t() const;
};

class int2{
private:
        static int2 addMagnitudes(const int2& a, const int2& b);
    static int2 subtractMagnitudes(const int2& a, const int2& b); // assumes |a| >= |b|

public:
    bool isNegative;
    whole magnitude;
    int2(const char* s);

    int2(bool value);
    int2(int value);
    int2(unsigned int value);
    int2(long value);
    int2(unsigned long value);
    int2(long long value);
    int2(unsigned long long value);
    int2(const whole& value);
    int2(const double& value);

    int2();
    int2(const string& s);
    int2(const int2& other);
    int2& operator=(const int2& other);

    // Pre-increment and post-increment
    int2& operator++();      // ++x
    int2 operator++(int);    // x++

    // Pre-decrement and post-decrement
    int2& operator--();      // --x
    int2 operator--(int);    // x--

    int2 operator+(const int2& rhs) const;
    int2 operator-(const int2& rhs) const;
    int2 operator*(const int2& rhs) const;
    rational operator*(const rational& rhs) const;
    int2 operator/(const int2& rhs) const;
    int2 operator%(const int2& rhs) const;
    int2 operator^(const whole& rhs) const;
    pi2i2 div(const int2& rhs) const;

    int2& operator+=(const int2& rhs);
    int2& operator-=(const int2& rhs);
    int2& operator*=(const int2& rhs);
    int2& operator/=(const int2& rhs);
    int2& operator%=(const int2& rhs);
    int2& operator^=(const whole& rhs);
    // pi2i2 div(const int2& divisor) const;
    int2 operator-() const;

    bool operator<(const int2& rhs) const;
    bool operator>(const int2& rhs) const;
    bool operator==(const int2& rhs) const;
    bool operator<=(const int2& rhs) const;
    bool operator>=(const int2& rhs) const;
    bool operator!=(const int2& rhs) const;

    int2 HCF(const int2& other) const;

    friend std::ostream& operator<<(std::ostream& os, const int2& bi);
    friend std::istream& operator>>(std::istream& is, int2& bi);

    explicit operator bool() const;
    explicit operator int() const;
    explicit operator unsigned int() const;
    explicit operator long() const;
    explicit operator unsigned long() const;
    explicit operator long long() const;
    explicit operator unsigned long long() const;
    explicit operator rational() const;
};

class rational{
private:
    rational& simplify();

public:
    // Constructors
    int2 numerator;
    whole denominator;

    rational();
    rational(const int2& num);
    rational(const int2& num, const whole& denom);
    rational(const string& s); // Construct from string
    rational(const char* s);
    rational(const rational& other);
    rational& operator=(const rational& other);

    rational(bool value);
    rational(int value);
    rational(unsigned int value);
    rational(long value);
    rational(unsigned long value);
    rational(long long value);
    rational(unsigned long long value);
    rational(const whole& value);
    rational(float value);
    rational(double value);

    explicit operator bool() const;
    explicit operator int() const;
    explicit operator unsigned int() const;
    explicit operator long() const;
    explicit operator unsigned long() const;
    explicit operator long long() const;
    explicit operator unsigned long long() const;
    explicit operator double() const;

    // Arithmetic operators
    rational operator+(const rational& rhs) const;
    rational operator-(const rational& rhs) const;
    rational operator*(const rational& rhs) const;
    rational operator/(const rational& rhs) const;
    rational operator^(const int2& exponent) const;
    rational under_root(const whole& n, const whole& precision = 1e-10) const;
    rational exp(const rational& exponent, const whole& precision = 1e-10) const;

    // Compound assignment operators
    rational& operator+=(const rational& rhs);
    rational& operator-=(const rational& rhs);
    rational& operator*=(const rational& rhs);
    rational& operator/=(const rational& rhs);
    rational operator-() const;

    // Comparison operators
    bool operator==(const rational& rhs) const;
    bool operator!=(const rational& rhs) const;
    bool operator<(const rational& rhs) const;
    bool operator<=(const rational& rhs) const;
    bool operator>(const rational& rhs) const;
    bool operator>=(const rational& rhs) const;

    // Accessors
    int2 getNumerator() const;
    whole getDenominator() const;
    friend ostream& operator<<(ostream& os, const rational& obj);
    friend istream& operator>>(istream& is, rational& obj);
    pir mixed() const;
    rational next();
    rational prev();
    rational find_middle(const rational& other) const;
    rational round_down(const whole& digits = 10);
    rational abs() const;
};

#ifndef use
#define use
char useless;
#define RS useless = getchar();
#endif

#endif // UNBOUNDED_H