#ifndef integer4_H
#define integer4_H
#include <bits/stdc++.h>
using namespace std;
#ifndef si
#define si short int
#ifndef lli
#define lli long long int
#ifndef u
#define u unsigned
#ifndef pdb
#define pdb pair <digit, bool>
#ifndef pdd
#define pdd pair <digit, digit>
#ifndef pTT
#define pTT pair <T, T>
#ifndef LLd
#define LLd Linked_List <digit>
#ifndef SCb
#define SCb static_cast <bool>
#ifndef SCsi
#define SCsi static_cast <si>
#ifndef SClli
#define SClli static_cast <lli>
#ifndef pii
#define pii pair <int2, int2>
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
extern char useless;
class digit;
class int2;

ostream& operator<<(ostream& os, const digit& obj);
ostream& operator<<(ostream& os, const int2& obj);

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
    const int2 size() const;
};

class int2{
    public:
    bool sign; // 1 denotes negative and 0 denotes positive
    LLd value;
    void operator=(const digit& number);
    void operator=(const bool& number);
    void operator=(lli number);
    void operator=(const si& number);
    void operator=(const int& number);
    void operator=(const int2& number);
    void operator=(const char& c);
    int2(const bool& number);
    int2(const digit& number);
    int2(const lli& number);
    int2(const si& number);
    int2(const int& number);
    int2(const int2& number);
    int2(const char& c);
    int2();
    
    void infinity();
    bool undefined() const;

    void remove_extra();
    template <typename T>
    T v() const;
    template <typename T> explicit operator T() const;
    operator int() const;
    friend ostream& operator<<(ostream& os, const int2& obj);
    // WARNING! Comparison operators will work only if extra zeros are removed
    const bool operator==(const int2& d2) const;
    const int2 size() const;

    void increase();
    void decrease();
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
    const int2 add(const int2& num);
    const int2 difference(const int2& num);
    const int2 operator+=(int2 num);
    const int2 operator-=(int2 num);
    int2 operator+(const int2& num) const;
    int2 operator-(const int2& num) const;

    bool left_shift(int2 num = 1);
    void right_shift(int2 num = 1);
    digit face_value(int2 place);
    int2 place_value(int2 place);
    void mul1(const digit& d1);
    int2 mul2(const digit& d1) const;
    int2 operator*(int2 num) const;
    void operator*=(const int2& num);

    digit right_end(int2 pos) const;
    void add_extra(int2 size);
    const bool odd() const;
    int2 read(int2 size) const;
    void write(int2 num);
    int2 operator/=(int2 divisor);
    pii operator/(const int2& num) const;
    int2 operator^(const int2& num) const;
    void operator^=(const int2& num);
};

template <typename T>
const int2 Linked_List <T>::size() const{
    int2 result = 0;
    Node <T>* curr = begin();
    if(!curr) return result;
    else result++;
    while(curr != end()){
        curr = curr->next;
        result++;
    }
    return result;
}

class unsigned_int{

};
#define int int2
#endif