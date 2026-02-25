#ifndef BIGINTEGER_H
#define BIGINTEGER_H
#define pi2i2 pair<int2, int2>
#include "whole_number2.h"

class int2 {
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
};

#endif