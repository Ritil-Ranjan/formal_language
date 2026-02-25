#ifndef RATIONAL_H
#define RATIONAL_H

#include "integer5.h"
#include "whole_number2.h"
#define pir pair<int2, rational>

#ifndef use
#define use
char useless;
#define RS useless = getchar();
#endif

class rational {
private:
    void simplify();

public:
    // Constructors
    int2 numerator;
    whole denominator;

    rational();
    rational(const int2& num);
    rational(const int2& num, const whole& denom);
    rational(const string& s); // Construct from string
    rational(const char* s);
    // Arithmetic operators
    rational operator+(const rational& rhs) const;
    rational operator-(const rational& rhs) const;
    rational operator*(const rational& rhs) const;
    rational operator/(const rational& rhs) const;
    rational operator^(const int2& exponent) const;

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
};

#endif // RATIONAL_H