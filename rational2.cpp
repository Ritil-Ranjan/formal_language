#include "rational2.h"
#include <stdexcept>

// Utility GCD function using Euclidean algorithm
// whole gcd(const whole& a, const whole& b){
//     whole x = a, y = b;
//     while(y != 0){
//         whole temp = y;
//         y = x % y;
//         x = temp;
//     }
//     return x;
// }

// Simplify the rational number
void rational::simplify(){
    if(numerator == 0){
        denominator = 1;
        return;
    }
    whole gcdVal = numerator.magnitude.HCF(denominator);
    numerator /= int2(gcdVal);
    denominator /= gcdVal;
}

rational::rational(const char* s){
    const char* t = s;
    while(*t != '/' && *t != '\0') t++;
    if(*t == '\0'){
        *this = int2(string(s));
        return;
    }
    t++;
    numerator = int2(string(s));
    denominator = whole(string(t));
}
rational::rational(const string& s){ *this = rational(&s[0]);}
// Constructors
rational::rational() : numerator(0), denominator(1){}
rational::rational(const int2& num) : numerator(num), denominator(1){}
rational::rational(const int2& num, const whole& denom) : numerator(num), denominator(denom){
    if(denominator == 0)
        throw std::invalid_argument("Denominator cannot be zero.");
    simplify();
}

// Arithmetic Operators
rational rational::operator+(const rational& rhs) const{
    whole lcm = (denominator * rhs.denominator) / denominator.HCF(rhs.denominator);
    int2 left = numerator * int2(lcm / denominator);
    int2 right = rhs.numerator * int2(lcm / rhs.denominator);
    return rational(left + right, lcm);
}
rational rational::operator-(const rational& rhs) const{
    whole lcm = (denominator * rhs.denominator) / denominator.HCF(rhs.denominator);
    int2 left = numerator * int2(lcm / denominator);
    int2 right = rhs.numerator * int2(lcm / rhs.denominator);
    return rational(left - right, lcm);
}
rational rational::operator*(const rational& rhs) const{
    int2 newNumerator = numerator * rhs.numerator;
    whole newDenominator = denominator * rhs.denominator;
    return rational(newNumerator, newDenominator);
}
rational rational::operator/(const rational& rhs) const{
    if(rhs.numerator == 0) throw std::invalid_argument("Division by zero");
    int2 newNumerator = numerator * int2(rhs.denominator);
    whole newDenominator = denominator * rhs.numerator.magnitude;
    if(rhs.numerator < 0) newNumerator = -newNumerator;
    return rational(newNumerator, newDenominator);
}
rational rational::operator^(const int2& exponent) const{
    if(exponent == 0) return rational(1);
    // rational base = *this;
    // rational result(1);
    // for (whole i = 0; i < exponent.magnitude; ++i) result *= base;
    // if(exponent < 0) return rational(int2(result.denominator), whole(result.numerator.magnitude));
    // return result;
    if(exponent.isNegative) return (rational)1 /(*this ^ -exponent);
    if(exponent == 1) return *this;
    rational result = *this ^ (exponent.magnitude / 2);
    result *= result;
    if(exponent.magnitude % 2) result *= *this;
    return result;

}

// Compound assignment operators
rational& rational::operator+=(const rational& rhs){
    *this = *this + rhs;
    return *this;
}
rational& rational::operator-=(const rational& rhs){
    *this = *this - rhs;
    return *this;
}
rational& rational::operator*=(const rational& rhs){
    *this = *this * rhs;
    return *this;
}
rational& rational::operator/=(const rational& rhs){
    *this = *this / rhs;
    return *this;
}
rational rational::operator-() const {
    return rational(-numerator, denominator);
}

// Comparison operators
bool rational::operator==(const rational& rhs) const{
    return numerator == rhs.numerator && denominator == rhs.denominator;
}
bool rational::operator!=(const rational& rhs) const{ return !(*this == rhs);}
bool rational::operator<(const rational& rhs) const{
    return numerator * int2(rhs.denominator) < rhs.numerator * int2(denominator);
}
bool rational::operator<=(const rational& rhs) const{
    return *this < rhs || *this == rhs;
}
bool rational::operator>(const rational& rhs) const{ return !(*this <= rhs);}
bool rational::operator>=(const rational& rhs) const{ return !(*this < rhs);}

// Accessors
int2 rational::getNumerator() const{ return numerator;}
whole rational::getDenominator() const{ return denominator;}
ostream& operator<<(ostream& os, const rational& obj){
    os << obj.numerator << "/" << obj.denominator;
    return os;
}
istream& operator>>(istream& is, rational& obj){
    string s; 
    is >> s;
    obj = rational(s);
    return is;
}
pir rational::mixed() const{
    pi2i2 temp = numerator.div(denominator);
    return make_pair(temp.first, rational(temp.second, denominator));
}

