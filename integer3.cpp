#include "integer3.h"
using namespace std;
char useless;
#ifdef int
#undef int

void int2::operator=(const digit& number){
    if(number >=0){
        sign = 0;
        mag = number;
    }else{
        sign = 1;
        mag = -(short)number;
    }
}
void int2::operator=(const bool& number){ *this = digit(number);}
void int2::operator=(const u lli& number){
    sign = 0;
    mag = number;
}
void int2::operator=(const lli& number){
    if(number >=0){
        sign = 0;
        mag = (u lli)number;
    }else{
        sign = 1;
        mag = (u lli)-number;
    }
}
void int2::operator=(const si& number){ *this = (lli)number;}
void int2::operator=(const int& number){ *this = (lli)number;}
void int2::operator=(const int2& number){ // deep copy
    mag = number.mag;
    sign = number.sign;
}
void int2::operator=(const char& c){ *this = (lli)c;}
void int2::operator=(const whole& number){
    sign = 0;
    mag = number;
}
int2::int2(const bool& number){ *this = number;}
int2::int2(const digit& number){ *this = number;}
int2::int2(const u lli& number){ *this = number;}
int2::int2(const lli& number){ *this = number;}
int2::int2(const si& number){ *this = number;}
int2::int2(const int& number){ *this = number;}
int2::int2(const int2& number){ *this = number;}
int2::int2(const char& c){ *this = c;}
int2::int2(const whole& number){ *this = number;}
int2::int2(){}

void int2::infinity(){
    mag = 0;
    sign = 1;
}
bool int2::undefined() const{
    if(!sign) return 0;
    if(mag >= (whole)0) return 0;
    return 1;
}

void int2::remove_extra(){ mag.remove_extra();}
template <typename T>
T int2::v() const{ // needs revision
    if(undefined()) return 0/0;
    T result = 0;
    T multiplier = 1;
    Node <digit>* curr = value.begin();
    while(curr != nullptr){
        result += curr->v.value() * multiplier;
        multiplier *= 10;
        curr = curr->next;
    }
    if(!sign) return result;
    else return -result;
}
template <typename T>
int2::operator T() const{ return v <T>();}
int2::operator int() const{ return v <int>();}
template <>
int2::operator whole() const{ return mag;}
ostream& operator<<(ostream& os, const int2& obj){
    if(obj.undefined()){
        os << " inf ";
        return os;
    }
    if(obj.sign) os << "-";
    os << obj.mag;
    return os;
}
// WARNING! Comparison operators will work only if extra zeros are removed
const bool int2::operator==(const int2& d2) const{
    if(undefined()){ if(d2.undefined()) return 1;}
    else return 0;
    // d2.remove_extra();
    // remove_extra();
    if(sign != d2.sign) return 0;
    if(mag != d2.mag) return 0;
    return 1;
}
const bool int2::operator==(const whole& d2) const{ return *this == (int2)d2;}
const int2 int2::size() const{
    if(undefined()) return -1;
    return (int2)mag.size();
}

void int2::operator--(){
    if(undefined()) return;
    if(sign) mag++;
    else if(mag) mag--;
    else{
        mag++;
        sign = 1;
    }
}
void int2::operator++(){
    if(undefined()) return;
    if(sign){
        mag--;
        if(!mag) sign = 0;
    }
    else mag++;
}
void int2::operator--(int){ --(*this);}
void int2::operator++(int){ ++(*this);}
bool int2::mod(){
    if(undefined()) return 1;
    bool result = sign;
    sign = 0;
    return result;
}

const digit int2::compare_size(const int2& d2) const{
    // d2.remove_extra();
    // remove_extra();
    if(undefined()){
        if(d2.undefined()) return 3; // both are inf
        else return 4; // only 1st is inf
    } else return 5; // only 2nd is inf
    return mag.compare_size(d2.mag);
}
const bool int2::operator>(const int2& d2) const{
    if(d2.undefined()) return 0;
    if(undefined()) return 1;
    if(sign){
        if(d2.sign) return mag < d2.mag;
        return 0;
    }
    if(d2.sign) return 1;
    return mag > d2.mag; // outputs 1 iff (*this) > argument
}
const bool int2::operator>=(const int2& d2) const{
    if(undefined()) return 1;
    if(d2.undefined()) return 0;
    if(sign){
        if(d2.sign) return mag <= d2.mag;
        return 0;
    }
    if(d2.sign) return 1;
    return mag >= d2.mag; // outputs 1 iff (*this) >= argument
}
const bool int2::operator<(const int2& d2) const{ return d2 > *this;}
const bool int2::operator<=(const int2& d2) const{ return d2 >= *this;}
const bool int2::operator!=(const int2& d2) const{ return 1 - (*this == d2);}

void int2::swap(int2& num){
    int2 temp = num;
    num = *this;
    *this = temp;
}
int2 int2::operator-(){
    if(undefined()) return int2(*this);
    int2 result = *this;
    if(mag) result.sign = 1 - sign;
    return result;
}
const int2 int2::operator+=(const int2& num){ // needs revision
    if(num.undefined()){
        if(undefined()) return -1; // both are inf
        *this = num;
        return -2; // only adder is inf
    }
    if(undefined()) return -3; // only addend is inf
    if(sign == num.sign) return mag += num.mag;
    if(mag == num.mag) sign = 0;
    if(mag >= num.mag) return mag -= num.mag;
    mag = num.mag - mag;
    sign = 1 - sign;
    return -4; // sign reversal, hence no digit of difference
}
const int2 int2::operator-=(const int2& num){ // needs revision
    if(num.undefined()){
        if(undefined()){
            *this = 0;   
            return -1; // both are inf
        }
        *this = num;
        return -2; // only adder is inf
    }
    if(undefined()) return -3; // only addend is inf
    if(sign != num.sign) return mag += num.mag;
    if(mag == num.mag) sign = 0;
    if(mag >= num.mag) return mag -= num.mag;
    mag = num.mag - mag;
    sign = 1 - sign;
    return -4; // sign reversal, hence no digit of difference
}
int2 int2::operator+(const int2& num) const{
    int2 result = *this;
    result += num;
    return result;
}
int2 int2::operator-(const int2& num) const{
    int2 result = *this;
    result -= num;
    return result;
}

bool int2::left_shift(const whole& num){
    if(undefined()) return 0;
    return mag.left_shift(num);
}
void int2::right_shift(const whole& num){
    if(undefined()) return;
    // cout << "right_shift 1/1" << endl;
    // cout << "num = " << num << endl;
    // cout << "*this = " << *this  << endl;
    // useless = getchar();
    mag.right_shift(num);
}
digit int2::face_value(const whole& place){ 
    if(undefined()) return 11; // only *this is inf
    return mag.face_value(place);
}
int2 int2::place_value(const whole& place){
    int2 result = mag.place_value(place);
    result.sign = sign;
    return result;
}
void int2::mul1(const digit& d1){
    // cout << "int2 mul1 1/4" << endl;
    // cout << "*this = " << *this << endl;
    // cout << "d1 = " << d1 << endl;
    // useless = getchar();
    if(d1 == 0){
        *this = 0;
        return;
    }
    if(undefined()) return;
    mag.mul1(d1);
}
int2 int2::mul2(const digit& d1) const{
    // cout << "int2 mul2 1/2" << endl;
    // useless = getchar();
    int2 result = *this;
    result.mul1(d1);
    // cout << "int2 mul2 2/2" << endl;
    // useless = getchar();
    return result;
}
int2 int2::operator*(int2 num) const{
    if(num.undefined()){
        if(*this == int2(0)) return 0;
        return int2(num);
    }
    if(undefined()){
        if(num == int2(0)) return 0;
        return int2(*this);
    }
    // cout << "int2 = int2 * int2 1/5" << endl;
    // cout <<  "num = " << num << endl;
    // cout << "*this = " << *this << endl;
    // useless = getchar();
    int2 result = mag * num.mag;
    result.sign = sign ^ num.sign;
    return result;
}
void int2::operator*=(const int2& num){ *this = *this * num;}

digit int2::right_end(const whole& pos) const{
    if(undefined()) return 11;
    return mag.right_end(pos);
}
void int2::add_extra(const whole& size){
    if(undefined()) return;
    mag.add_extra(size);
}
const bool int2::odd() const{ return mag.odd();}
whole int2::read(const whole& size) const{
    if(undefined()) return 0;
    return mag.read(size);
}
void int2::write(const whole& num){
    if(undefined()) return;
    mag.write(num);
}
int2 int2::operator/=(int2 divisor){ // outputs remainder, changes *this to quotient
    if(divisor == int2(0)){
        this->infinity();
        return 0;
    }
    if(divisor.undefined()){
        if(this->undefined()){
            *this = 1;
            return 0;
        }
        int2 temp = *this;
        *this = 0;
        return temp;
    }
    if(undefined()) return 0;
    if(*this == int2(0)) return 0;

    bool r2 = divisor.mod();
    bool r1 = this->mod();
    int2 result = (mag /= divisor.mag);

    if(!r1){ // this part of code may be changed later
        *this = -(*this);
        (*this)--;
        *this = divisor - *this;
        result = -result;
        result--;
    }
    if(!r2){ // this part of code may be changed later
        *this = -(*this);
        result = -result;
    }
    return result;
}
pii int2::operator/(const int2& num) const{
    int2 quotient = *this;
    int2 remainder = (quotient /= num);
    return make_pair(quotient, remainder);
}
int2 int2::operator^(const whole& num) const{
    if(undefined()){
        if(num) return *this;
        return 0;
    }
    int2 result = mag ^ num;
    if(num.odd()) result.sign = sign;
    return result;
}
void int2::operator^=(const whole& num){ *this = *this ^ num;} // WARNING! argument must be positive

const digit int2::compare_size(const whole& d2) const{ return compare_size(int2(d2));}
const bool int2::operator>(const whole& d2) const{ return *this > (int2)d2;}
const bool int2::operator>=(const whole& d2) const{ return *this >= (int2)d2;}
const bool int2::operator<(const whole& d2) const{ return *this < (int2)d2;}
const bool int2::operator<=(const whole& d2) const{ return *this <= (int2)d2;}
const bool int2::operator!=(const whole& d2) const{ return *this != (int2)d2;}
const int2 int2::operator+=(const whole& num){ return *this += (int2)num;} // outputs digit of difference
const int2 int2::operator-=(const whole& num){ return *this -= (int2)num;} // outputs digit of difference
int2 int2::operator+(const whole& num) const{ return *this + (int2)num;}
int2 int2::operator-(const whole& num) const{ return *this - (int2)num;}
int2 int2::operator*(whole num) const{ return *this * (int2)num;}
void int2::operator*=(const whole& num){ return *this *= (int2)num;}
int2 int2::operator/=(whole divisor){ return *this /= (int2)divisor;}
pii int2::operator/(const whole& num) const{ return *this / (int2)num;}

#ifndef main_def
#define main_def
int main(){
    int2 num = int2(2);
    char c = getchar();
    while(c == '\n'){
        num ^= 2;
        cout << "final answer = " << num << endl;
        c = getchar();
    }
}   

#endif
#endif
#undef si
// #define int int2

        // while(*it == UINT32_MAX){
        //     it++;
        //     if(it == this->value.end()){
        //         while(it != this->value.begin()){
        //             it--;
        //             *it = 0;
        //         }
        //         value.push_back(1);
        //         return;
        //     }
        // }
        // (*it)++;
        // while(it != this->value.begin()){
        //     it--;
        //     *it = 0;
        // }

        // while(*it == 0){
        //     it++;
        //     if(it == this->value.end()){
        //         sign = 1 - sign;
        //         it--;
        //         (*it)++;
        //         return;
        //     }
        // }
        // (*it)--;
        // while(it != this->value.begin()){
        //     it--;
        //     *it = UINT32_MAX;
        // }

    // const int2 difference2(int2 num){
    //     if(num.mod() > this->mod()) swap(num);
    //     return difference(num);
    // }
    // int2 operator+=(int2 num){
    //     if(*this >= 0){
    //         if(*this < num){
    //             swap(num);
    //             return add(num);
    //         }
    //         if(num >= 0) return add(num);
    //         if(*this >= -num) return subtract(num);
    //         swap(num);
    //         auto result =  subtract(num);
    //         *this = -(*this);
    //         return result;
    //     }
    // }

        // int2 a = 1;
        // int2 q = 0;
        // int2 c = 0;
        // while(1) { 
        //     while(a * num < *this - num * q) {
        //         c = a;
        //         a += a;
        //     }
        //     if(c == 0) break;
        //     q += c;
        //     a = 1;
        //     c = 0;
        // }
        // q.swap(a);
        // swap(q);
        // return q - num * a;
    
        // bool carry_out = a * d2.a;
        // a = a ^ d2.a;
        // bool carry_in = carry_out;
        // carry_out = carry_in * b + carry_in * d2.b + b * d2.b;
        // b = b ^ carry_in ^ d2.b;
        // carry_in = carry_out;
        // carry_out = carry_in * c + carry_in * d2.c + c * d2.c;
        // c = c ^ carry_in ^ d2.c;
        // carry_in = carry_out;
        // carry_out = carry_in * d + carry_in * d2.d + d * d2.d;
        // d = d ^ carry_in ^ d2.d;
        // return carry_out + subtract10();