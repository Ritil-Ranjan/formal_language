#ifndef rational_H
#define rational_H
#include <bits/stdc++.h>
// #define whole unsigned int // TOGGLE COMMENT
#ifndef whole
#include "integer3.h"
#endif
#ifdef whole
#define digit short int
#endif
using namespace std;
#ifndef piw
#define piw pair <int, whole>
#endif

class fraction{
    public:
    int numerator;
    whole denominator;
    fraction();
    fraction(const fraction&);
    fraction(const int&, const whole&);
    fraction(const piw&);
    void operator=(const fraction&);
    void operator=(const piw&);
    void operator=(const whole&);
    fraction(const whole&);
    void operator=(const decimal&);
    fraction(const decimal&);
    fraction(const long double&);
    void operator=(const long double&);
    fraction(const double&);
    void operator=(const double&);
    fraction(const float&);
    void operator=(const float&);
    fraction(const int&);
    void operator=(const int&);
    fraction(const int32_t&);
    void operator=(const int32_t&);
    fraction(const short&);
    void operator=(const short&);

    const whole reduce();

    fraction operator-() const;
    void operator+=(const fraction&);
    fraction operator+(const fraction&) const;
    void operator-=(const fraction&);
    fraction operator-(const fraction&) const;
    void operator*=(const fraction&);
    fraction operator*(const fraction&) const;
    void operator/=(const fraction&);
    fraction operator/(const fraction&) const;
};

class decimal{
    public:
    int base;
    whole non_recur;
    whole recur;
    decimal();
    decimal(const decimal&);
    decimal(const int&, const whole&, const whole& = 0);
    decimal(const piw&);
    void operator=(const decimal&);
    void operator=(const piw&);
    decimal(const long double&);
    void operator=(long double);
    decimal(const double&);
    void operator=(const double&);
    decimal(const float&);
    void operator=(const float&);
    decimal(const int&);
    void operator=(const int&);
    decimal(const int32_t&);
    void operator=(const int32_t&);
    decimal(const short&);
    void operator=(const short&);

    void operator+=(const decimal&) const;
    decimal operator+(const decimal&) const;
    void operator-=(const decimal&) const;
    decimal operator-(const decimal&) const;
    void operator*=(const decimal&) const;
    decimal operator*(const decimal&) const;
    void operator/=(const decimal&) const;
    decimal operator/(const decimal&) const;
};

class exp{
    public:
    bool sign;
    digit significant;
    whole base;
    int power;
    exp();
    exp(const exp&);
    exp(const int&, const whole&);
    exp(const piw&);
    void operator=(const exp&);
    void operator=(const piw&);
    exp(const long double&);
    void operator=(const long double&);
    exp(const double&);
    void operator=(const double&);
    exp(const float&);
    void operator=(const float&);
    exp(const int&);
    void operator=(const int&);
    exp(const int32_t&);
    void operator=(const int32_t&);
    exp(const short&);
    void operator=(const short&);

    void operator+=(const exp&) const;
    exp operator+(const exp&) const;
    void operator-=(const exp&) const;
    exp operator-(const exp&) const;
    void operator*=(const exp&) const;
    exp operator*(const exp&) const;
    void operator/=(const exp&) const;
    exp operator/(const exp&) const;
};

#endif