#include "integer5.h"
#include <stdexcept>

int2::int2() : isNegative(false), magnitude("0"){}
int2::int2(const std::string& s){
    if(s[0] == '-'){
        isNegative = true;
        magnitude = whole(s.substr(1));
    }else{
        isNegative = false;
        magnitude = whole((s[0] == '+' ? s.substr(1) : s));
    }
}
int2::int2(const int2& other){
    isNegative = other.isNegative;
    magnitude = other.magnitude;
}
int2& int2::operator=(const int2& other){
    if(this != &other){
        isNegative = other.isNegative;
        magnitude = other.magnitude;
    }
    return *this;
}

// Helper: Add |a| + |b|
int2 int2::addMagnitudes(const int2& a, const int2& b){
    int2 result;
    result.isNegative = a.isNegative;
    result.magnitude = a.magnitude + b.magnitude;
    return result;
}
// Helper: Subtract |a| - |b|, assumes |a| >= |b|
int2 int2::subtractMagnitudes(const int2& a, const int2& b){
    int2 result;
    result.isNegative = a.isNegative;
    result.magnitude = a.magnitude - b.magnitude;
    return result;
}

// Pre-increment: ++x
int2& int2::operator++() {
    *this = *this + 1;
    return *this;
}

// Post-increment: x++
int2 int2::operator++(int) {
    int2 temp = *this;
    ++(*this);
    return temp;
}

// Pre-decrement: --x
int2& int2::operator--() {
    *this = *this - 1;
    return *this;
}

// Post-decrement: x--
int2 int2::operator--(int) {
    int2 temp = *this;
    --(*this);
    return temp;
}

// Addition
int2 int2::operator+(const int2& rhs) const{
    if(isNegative == rhs.isNegative)
        return addMagnitudes(*this, rhs);
    else{
        if(magnitude >= rhs.magnitude)
            return subtractMagnitudes(*this, rhs);
        else{
            int2 res = subtractMagnitudes(rhs, *this);
            res.isNegative = rhs.isNegative;
            return res;
        }
    }
}
int2& int2::operator+=(const int2& rhs){
    *this = *this + rhs;
    return *this;
}
// Subtraction
int2 int2::operator-(const int2& rhs) const{
    int2 neg_rhs = rhs;
    neg_rhs.isNegative = !rhs.isNegative;
    return *this + neg_rhs;
}
int2& int2::operator-=(const int2& rhs){
    *this = *this - rhs;
    return *this;
}
// Multiplication
int2 int2::operator*(const int2& rhs) const{
    int2 result;
    result.isNegative = (isNegative != rhs.isNegative);
    result.magnitude = magnitude * rhs.magnitude;
    return result;
}
int2& int2::operator*=(const int2& rhs){
    *this = *this * rhs;
    return *this;
}
// Division
int2 int2::operator/(const int2& rhs) const{
    if(rhs.magnitude == whole("0"))
        throw std::invalid_argument("Division by zero");

    int2 result;
    result.isNegative = (isNegative != rhs.isNegative);
    result.magnitude = magnitude / rhs.magnitude;
    return result;
}

pi2i2 int2::div(const int2& rhs) const{
    if(rhs.magnitude == whole("0"))
        throw std::invalid_argument("Division by zero");
    pi2i2 result = make_pair(result.first.magnitude, result.second.magnitude);
    if(result.first.isNegative && result.second.isNegative){
        result.first--;
        result.second += rhs;
    }
    return result;
}

int2 int2::operator-() const {
    int2 result = *this;
    if (result != 0) {
        result.isNegative = !result.isNegative;
    }
    return result;
}

int2& int2::operator/=(const int2& rhs){
    *this = *this / rhs;
    return *this;
}
// Modulus
int2 int2::operator%(const int2& rhs) const{
    int2 result;
    result.isNegative = isNegative;
    result.magnitude = magnitude % rhs.magnitude;
    return result;
}
int2& int2::operator%=(const int2& rhs){
    *this = *this % rhs;
    return *this;
}
// Exponentiation
int2 int2::operator^(const whole& rhs) const{
    int2 result;
    result.isNegative = this->isNegative && (bool)(rhs % whole("2"));
    result.magnitude = magnitude ^ rhs;
    return result;
}
int2& int2::operator^=(const whole& rhs){
    *this = *this ^ rhs;
    return *this;
}
// Comparisons
bool int2::operator==(const int2& rhs) const{
    return isNegative == rhs.isNegative && magnitude == rhs.magnitude;
}
bool int2::operator!=(const int2& rhs) const{
    return !(*this == rhs);
}
bool int2::operator<(const int2& rhs) const{
    if(isNegative != rhs.isNegative)
        return isNegative;
    if(isNegative)
        return rhs.magnitude < magnitude;
    return magnitude < rhs.magnitude;
}
bool int2::operator>(const int2& rhs) const{
    return rhs < *this;
}
bool int2::operator<=(const int2& rhs) const{
    return !(*this > rhs);
}
bool int2::operator>=(const int2& rhs) const{
    return !(*this < rhs);
}

// HCF
int2 int2::HCF(const int2& other) const{
    int2 a = *this, b = other;
    a.isNegative = b.isNegative = false;
    int2 result;
    result.magnitude = a.magnitude.HCF(b.magnitude);
    result.isNegative = false;
    return result;
}

// Output
std::ostream& operator<<(std::ostream& os, const int2& bi){
    if(bi.isNegative && !(bi.magnitude == whole("0")))
        os << '-';
    os << bi.magnitude;
    return os;
}

// Input
std::istream& operator>>(std::istream& is, int2& bi){
    std::string s;
    is >> s;
    bi = int2(s);
    return is;
}

int2::operator bool() const{ return static_cast<bool>(magnitude);}
int2::operator int() const{
    long long val = static_cast<long long>(*this);
    if (val < std::numeric_limits<int>::min() || val > std::numeric_limits<int>::max())
        throw std::overflow_error("int2 to int overflow");
    return static_cast<int>(val);
}
int2::operator unsigned int() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned int>::max())
        throw std::overflow_error("int2 to unsigned int overflow");
    return static_cast<unsigned int>(val);
}
int2::operator long() const{
    long long val = static_cast<long long>(*this);
    if (val < std::numeric_limits<long>::min() || val > std::numeric_limits<long>::max())
        throw std::overflow_error("int2 to long overflow");
    return static_cast<long>(val);
}
int2::operator unsigned long() const{
    unsigned long long val = static_cast<unsigned long long>(*this);
    if (val > std::numeric_limits<unsigned long>::max())
        throw std::overflow_error("int2 to unsigned long overflow");
    return static_cast<unsigned long>(val);
}
int2::operator long long() const{
    unsigned long long mag = static_cast<unsigned long long>(magnitude);
    if (isNegative) {
        if (mag > static_cast<unsigned long long>(std::numeric_limits<long long>::max()) + 1)
            throw std::overflow_error("int2 to long long overflow");
        return -static_cast<long long>(mag);
    } else {
        if (mag > static_cast<unsigned long long>(std::numeric_limits<long long>::max()))
            throw std::overflow_error("int2 to long long overflow");
        return static_cast<long long>(mag);
    }
}
int2::operator unsigned long long() const{
    if (isNegative)
        throw std::overflow_error("Negative int2 to unsigned cast");
    return static_cast<unsigned long long>(magnitude);
}

int2::int2(bool value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(int value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -static_cast<long long>(value) : value);
}
int2::int2(unsigned int value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(long value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -static_cast<long long>(value) : value);
}
int2::int2(unsigned long value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(long long value){
    isNegative = value < 0;
    magnitude = whole(isNegative ? -value : value);
}
int2::int2(unsigned long long value){
    isNegative = false;
    magnitude = whole(value);
}
int2::int2(const whole& value){ magnitude = value;}


int2::int2(const char* s){
    if(*s == '-') isNegative = true;
    if(*s == '+' || *s == '-') s++;
    magnitude = whole(string(s));
}


