#ifndef DIGIT_H
#define DIGIT_H
#include "bits/stdc++.h"
using namespace std;
char useless;
#define RS static unsigned int count = 0; ++count; std::cout << count <<  "*this " << *this; ; useless = getchar(); 
#define log std::cout << __PRETTY_FUNCTION__ << endl; useless = getchar();

#define pDD pair<Digit, Digit>
#define pD_D pair<Digit&, Digit>
#define vpDD vector<pDD>
#define vvpDD vector<vpDD>
#define vb vector<bool>
#define vvb vector<vb>
#define vD vector<Digit>
#define pww pair<whole, whole>
#define sw set<whole>
#define pDb pair<Digit, bool>
#define vpDb vector<pDb>
#define vvpDb vector<vpDb>
#define ul unsigned long
#define ull ul long
#define pi2i2 pair<int2, int2>
#define pir pair<int2, rational>
#define sr set<rational>
#define ll long long

class whole;
class Digit{
private:
    char val; // ASCII '0' to '9'

    static bool isValidChar(char c); // Helper to validate digit characters

public:
    // Constructors
    Digit();                                 // Default constructor (0)
    Digit(char c);                           // From char
    Digit(int n);                            // From int
    Digit(short n);                          // From short
    Digit(unsigned int n);                   // From unsigned int
    Digit(unsigned long long n);                   // From unsigned int
    Digit(unsigned short n);                // From unsigned short
    Digit(const string& s);             // From string
    Digit(const Digit& other);               // Copy constructor

    // Prefix/postfix increment/decrement
    Digit& operator++();       // ++a
    Digit operator++(int);     // a++
    Digit& operator--();       // --a
    Digit operator--(int);     // a--

    // Arithmetic with carry
    friend pDb operator+(const Digit& a, const Digit& b);
    friend pDb operator-(const Digit& a, const Digit& b);
    friend pDD operator*(const Digit& a, const Digit& b);
    whole operator*(const whole& num) const;
    friend pDD operator/(const Digit& a, const Digit& b);

    // Compound assignment (result only)
    pDb operator+=(const Digit& other);
    pDb operator-=(const Digit& other);
    pDD operator*=(const Digit& other);

    // Relational operators
    friend bool operator<(const Digit& a, const Digit& b);
    friend bool operator>(const Digit& a, const Digit& b);
    friend bool operator<=(const Digit& a, const Digit& b);
    friend bool operator>=(const Digit& a, const Digit& b);
    friend bool operator==(const Digit& a, const Digit& b);
    friend bool operator!=(const Digit& a, const Digit& b);

    // Stream I/O
    friend ostream& operator<<(ostream& os, const Digit& d);
    friend istream& operator>>(istream& is, Digit& d);

    // Type casting
    explicit operator char() const;
    explicit operator int() const;
    explicit operator short() const;
    explicit operator unsigned int() const;
    explicit operator unsigned long long() const;
    explicit operator unsigned short() const;
    explicit operator string() const;
    explicit operator bool() const;
};

class rational;
class int2;
class whole{
public:
    vD val;
    Digit& operator[](const size_t& place);
    Digit operator[](const size_t& place) const;
    whole& push_back(const Digit& d);
    whole& pop_back();
    size_t size() const;
    whole& resize(const size_t& new_size);
    vD::iterator begin();
    vD::const_iterator begin() const;
    vD::iterator end();
    vD::const_iterator end() const;
    vD::iterator erase(vD::iterator it);
    Digit& back();
    Digit back() const;
    Digit& front();
    Digit front() const;
    bool empty() const;
    whole& insert(vD::iterator it, const Digit& d, const size_t& n = 1);
    whole& assign(const size_t& n, const Digit& d);
    whole& assign(vD::const_iterator begin1, vD::const_iterator end1);

    bool emptyto0();
    bool isZero() const;
    whole& removeEndingZeros();
    void copy(const whole& other);
    void clear();
    whole();                      // Default constructor (0)
    whole(const string& s); // Construct from string
    whole(const char* s);
    whole(const whole& other); // Copy constructor
    whole(const double& other);
    whole(const vD& v1);
    whole(const Digit& d);
    whole(const whole& other, const size_t& start1, const size_t& end1 = -1);
    whole(vD::const_iterator start1, vD::const_iterator end1);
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
    whole operator+(const whole& rhs) const;
    whole& add(const whole& rhs);
    whole& add(const whole& rhs, vD::iterator it1);
    whole& subtract(const whole& rhs, vD::iterator it1);
    whole& subtract(const whole& rhs, vD::iterator it1, vD::const_iterator it2);
    whole operator-(const whole& rhs) const;
        // Pre-increment and post-increment
    whole& operator++();      // ++x
    whole operator++(int);    // x++
    // Pre-decrement and post-decrement
    whole& operator--();      // --x
    whole operator--(int);    // x--
    int2 operator-() const;

    whole multiply(const Digit& d, vD::const_iterator it1) const;
    whole operator*(const Digit& d) const;
    whole operator*(const whole& rhs) const;
    rational operator*(const rational& rhs) const;
    whole& operator*=(const whole& rhs);
    whole& multiply(const Digit& d, vD::iterator it1);
    whole& operator*=(const Digit& d);

    bool right_greater(const whole& rhs) const;
    Digit division_helper2(const whole& rhs) const;
    whole division_helper1(const whole& divisor, const size_t& tz);
    whole operator/(const whole& rhs) const;
    whole operator^(const whole& rhs) const;
    whole& operator+=(const whole& rhs);
    whole& operator-=(const whole& rhs);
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
    rational under_root(const whole& n, const rational& precision = 1e-10) const;
    rational exp(const rational& exponent, const rational& precision = 1e-10) const;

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
#endif // DIGIT_H