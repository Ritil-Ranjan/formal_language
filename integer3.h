#ifndef integer3_H
#define integer3_H
#include <bits/stdc++.h>
#include "whole_number.h"
using namespace std;
#ifndef si
#define si short int
#endif
#ifndef lli
#define lli long long int
#endif
#ifndef u
#define u unsigned
#endif
#ifndef pdb
#define pdb pair <digit, bool>
#endif
#ifndef pdd
#define pdd pair <digit, digit>
#endif
#ifndef pTT
#define pTT pair <T, T>
#endif
#ifndef LLd
#define LLd Linked_List <digit>
#endif
#ifndef SCb
#define SCb static_cast <bool>
#endif
#ifndef SCsi
#define SCsi static_cast <si>
#endif
#ifndef SClli
#define SClli static_cast <lli>
#endif
#ifndef SCw
#define SCw static_cast <whole>
#endif
#ifndef pii
#define pii pair <int2, int2>
#endif
extern char useless;
class digit;
class int2;

ostream& operator<<(ostream& os, const int2& obj);

class int2{
    public:
    bool sign; // 1 denotes negative and 0 denotes positive
    whole mag;
    void operator=(const digit& number);
    void operator=(const bool& number);
    void operator=(const u lli& number);
    void operator=(const lli& number);
    void operator=(const si& number);
    void operator=(const int& number);
    void operator=(const int2& number);
    void operator=(const char& c);
    void operator=(const whole& number);
    int2(const bool& number);
    int2(const digit& number);
    int2(const u lli& number);
    int2(const lli& number);
    int2(const si& number);
    int2(const int& number);
    int2(const int2& number);
    int2(const char& c);
    int2(const whole& number);
    int2();
    
    void infinity();
    bool undefined() const;

    void remove_extra();
    template <typename T>
    T v() const;
    template <typename T> explicit operator T() const;
    operator int() const;
    template <>
    explicit operator whole() const;
    friend ostream& operator<<(ostream& os, const int2& obj);
    // WARNING! Comparison operators will work only if extra zeros are removed
    const bool operator==(const int2& d2) const;
    const bool operator==(const whole& d2) const;
    const int2 size() const;

    void operator--();
    void operator++();
    void operator--(int);
    void operator++(int);
    bool mod();

    const digit compare_size(const int2& d2) const;
    const bool operator>(const int2& d2) const;
    const bool operator>=(const int2& d2) const;
    const bool operator<(const int2& d2) const;
    const bool operator<=(const int2& d2) const;
    const bool operator!=(const int2& d2) const;

    void swap(int2& num);
    int2 operator-();

    const int2 operator+=(const int2& num); // outputs digit of difference
    const int2 operator-=(const int2& num); // outputs digit of difference
    int2 operator+(const int2& num) const;
    int2 operator-(const int2& num) const;

    bool left_shift(const whole& num = 1);
    void right_shift(const whole& num = 1);
    digit face_value(const whole& place);
    int2 place_value(const whole& place);
    void mul1(const digit& d1);
    int2 mul2(const digit& d1) const;
    int2 operator*(int2 num) const;
    void operator*=(const int2& num);

    digit right_end(const whole& pos) const;
    void add_extra(const whole& size);
    const bool odd() const;
    whole read(const whole& size) const;
    void write(const whole& num);
    int2 operator/=(int2 divisor);
    pii operator/(const int2& num) const;
    int2 operator^(const whole& num) const;
    void operator^=(const whole& num);

    const digit compare_size(const whole& d2) const;
    const bool operator>(const whole& d2) const;
    const bool operator>=(const whole& d2) const;
    const bool operator<(const whole& d2) const;
    const bool operator<=(const whole& d2) const;
    const bool operator!=(const whole& d2) const;
    const int2 operator+=(const whole& num); // outputs digit of difference
    const int2 operator-=(const whole& num); // outputs digit of difference
    int2 operator+(const whole& num) const;
    int2 operator-(const whole& num) const;
    int2 operator*(whole num) const;
    void operator*=(const whole& num);
    int2 operator/=(whole divisor);
    pii operator/(const whole& num) const;
};

#define int int2
#endif