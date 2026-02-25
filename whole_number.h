#ifndef whole_H
#define whole_H
#include <bits/stdc++.h>
using namespace std;
#ifndef si
#define si short int
#endif
#ifndef lli
#define lli long long int
#endif
#ifndef ld
#define ld long double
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
#ifndef pww
#define pww pair <whole, whole>
#endif
extern char useless;
class digit;
class whole;

ostream& operator<<(ostream& os, const digit& obj);
ostream& operator<<(ostream& os, const whole& obj);

class digit{
    public:
    bool a;
    bool b;
    bool c;
    bool d;

    void operator=(const si& n);
    digit();
    digit(const si& n);
    void operator=(const digit& n);
    digit(const digit& n);

    const si value() const;
    explicit operator short() const;
    explicit operator bool() const;
    friend ostream& operator<<(ostream& os, const digit& obj);

    const bool valid() const;
    const bool operator++();
    const bool operator++(int);
    const bool operator--();
    const bool operator--(int);

    const bool operator==(const digit& d2) const;
    const bool operator>(const digit& d2) const;
    const bool operator>=(const digit& d2) const;
    const bool operator<(const digit& d2) const;
    const bool operator<=(const digit& d2) const;
    const bool operator!=(const digit& d2) const;

    const bool subtract10();
    const bool operator+=(digit d2);
    pdb operator+(const digit& d2) const;

    const bool complement();
    const bool operator-=(digit d2);
    pdb operator-(const digit& d2) const;

    pdd operator*(const digit& d2) const;
    digit operator*=(const digit& d2);
};

template <typename T>
class Node{
    public:
    Node* prev;
    Node* next;
    T v;
    Node(const T& value = 0, Node* n1 = nullptr);
};

template <typename T>
class Linked_List{
    Node <T>* begin1;
    Node <T>* end1;
    public:
    Node <T>* begin() const;
    Node <T>* end() const;
    Linked_List();

    void push_back1(Node <T>* n1);
    void pop_back();
    void push_front1(Node <T>* n1);
    void pop_front();

    void push_back(const T& d1);
    void push_front(const T& d1);

    T& back() const;
    T& front() const;

    void clear();
    ~Linked_List();
    const whole size() const;
};

class whole{
    public:
    LLd value;
    void operator=(const digit& number);
    void operator=(const bool& number);
    void operator=(u lli number);
    void operator=(const u si& number);
    void operator=(int number);
    void operator=(const whole& number);
    void operator=(const char& c);
    whole(const bool& number);
    whole(const digit& number);
    whole(const u lli& number);
    whole(const u si& number);
    whole(const int& number);
    whole(const whole& number);
    whole(const char& c);
    whole();

    void remove_extra();
    template <typename T>
    T v() const;
    template <typename T> explicit operator T() const;
    // operator int() const;
    friend ostream& operator<<(ostream& os, const whole& obj);
    // WARNING! Comparison operators will work only if extra zeros are removed
    const bool operator==(const whole& d2) const;
    const whole size() const;

    // void increase();
    // void decrease();
    bool operator--();
    void operator++();
    bool operator--(int);
    void operator++(int);

    const digit compare_size(const whole& d2) const;
    const bool operator>(const whole& d2) const;
    const bool operator>=(const whole& d2) const;
    const bool operator<(const whole& d2) const;
    const bool operator<=(const whole& d2) const;
    const bool operator!=(const whole& d2) const;

    void swap(whole& num);
    const whole operator+=(whole num);
    const whole operator-=(const whole& num);
    whole operator+(const whole& num) const;
    whole operator-(const whole& num) const;

    bool left_shift(whole num = 1);
    void right_shift(whole num = 1);
    digit face_value(whole place);
    whole place_value(whole place);
    void mul1(const digit& d1);
    whole mul2(const digit& d1) const;
    whole operator*(whole num) const;
    void operator*=(const whole& num);

    digit right_end(whole pos) const;
    void add_extra(whole size);
    const bool odd() const;
    whole read(whole size) const;
    void write(whole num);
    whole operator/=(whole divisor);
    pww operator/(const whole& num) const;
    whole operator^(const whole& num) const;
    void operator^=(const whole& num);

    whole HCF(const whole& num) const;
    whole LCM(const whole& num) const;
    void GIF(const ld& num);
    void decimal(ld num);
};

template <typename T>
const whole Linked_List <T>::size() const{
    whole result = 0;
    Node <T>* curr = begin();
    if(!curr) return result;
    else result++;
    while(curr != end()){
        curr = curr->next;
        result++;
    }
    return result;
}

#endif