#ifndef rational_C
#define rational_C
#include "rational.h"
using namespace std;

#pragma region fraction
fraction::fraction(){
    numerator = whole(0);
    denominator = 1;
}
fraction::fraction(const fraction& f){
    numerator = f.numerator;
    denominator = f.denominator;
}
fraction::fraction(const int& num, const whole& den){
    numerator = num;
    denominator = den;
}
fraction::fraction(const piw& f){
    numerator = f.first;
    denominator = f.second;
}
void fraction::operator=(const fraction& f){
    numerator = f.numerator;
    denominator = f.denominator;
}
void fraction::operator=(const piw& f){
    numerator = f.first;
    denominator = f.second;
}

fraction::fraction(const int& num){
    numerator = num;
    denominator = 1;
}
void fraction::operator=(const int& num){ *this = num;}
fraction::fraction(const int32_t& num){ *this = (int)num;}
void fraction::operator=(const int32_t& num){ *this = num;}
fraction::fraction(const short& num){ *this = (int)num;}
void fraction::operator=(const short& num){ *this = num;}
void fraction::operator=(const whole& num){ *this = (int)num;}
fraction::fraction(const whole& num){ *this = num;}

const whole fraction::reduce(){
    whole HCF = numerator.mag.HCF(denominator);
    numerator /= HCF;
    denominator /= HCF;
    return HCF;
}
fraction fraction::operator-() const{ 
    fraction result = *this;
    result.numerator.sign = 1 - result.numerator.sign;
    return result;
}
void fraction::operator*=(const fraction& f){
    numerator *= f.numerator;
    denominator *= f.denominator;
    reduce();
}
fraction fraction::operator*(const fraction& f) const{
    fraction result = *this;
    result *= f;
    return result;
}
void fraction::operator/=(const fraction& f){
    numerator *= f.denominator;
    if(f.numerator.sign) numerator.sign = 1 - numerator.sign;
    denominator *= f.numerator.mag;
    reduce();
}
fraction fraction::operator/(const fraction& f) const{
    fraction result = *this;
    result /= f;
    return result;
}
void fraction::operator+=(const fraction& f){
    whole LCM = denominator.LCM(f.denominator);
    numerator *= (LCM / denominator).first;
    numerator += f.numerator * (LCM / f.denominator).first;
    denominator = LCM;
    reduce();
}
fraction fraction::operator+(const fraction& f) const{
    fraction result = *this;
    result += f;
    return result;
}
void fraction::operator-=(const fraction& f){ *this += -f;}
fraction fraction::operator-(const fraction& f) const{ return *this + (-f);}


void fraction::operator=(const decimal& d){
    fraction f1 = d.base;
    fraction f2 = d.non_recur;
    f2.denominator = ((whole)10 ^ f2.numerator.size().mag);
    fraction f3 = d.recur;
    f3.denominator = f2.denominator;
    f3.denominator *= ((whole)10 ^ f3.numerator.size().mag);
}

fraction::fraction(const long double& f){
    
}
#pragma endregion

#pragma region decimal
void decimal::operator=(const decimal& d){
    base = d.base;
    recur = d.recur;
    non_recur = d.non_recur;
}
void decimal::operator=(const piw& d){
    base = d.first;
    non_recur = d.second;
    recur = 0;
}
decimal::decimal(){ *this = 0;}
decimal::decimal(const decimal& d){ *this = d;}
decimal::decimal(const int& b, const whole& n, const whole& r){
    base = b;
    non_recur = n;
    recur = r;
}
decimal::decimal(const piw& d){ *this = d;}

void decimal::operator=(long double d){
    base = (int32_t)d;
    d -= base;
    if(d < 0) d = -d;
    while(d != (int32_t)d) d *= 10;
    non_recur = (int32_t)d;
    recur = 0;
}
decimal::decimal(const long double& d){ *this = d;}
void decimal::operator=(const double& d){ *this = (long double)d;}
decimal::decimal(const double& d){ *this = d;}
void decimal::operator=(const float& d){ *this = (long double)d;}
decimal::decimal(const float& d){ *this = d;}
void decimal::operator=(const int& d){ 
    base = d;
    recur = 0;
    non_recur = 0;
}
decimal::decimal(const int& d){ *this = d;}
void decimal::operator=(const int32_t& d){ *this = (int)d;}
decimal::decimal(const int32_t& d){ *this = d;}
void decimal::operator=(const short& d){ *this = (int)d;}
decimal::decimal(const short& d){ *this = d;}

#pragma endregion

#pragma region exp

#pragma endregion

#pragma region main

#ifndef main_def
#define main_def
int32_t main(){
    cout << "succesful" << endl;
    int num = int(2);
    char c = getchar();
    while(c == '\n'){
        num ^= 2;
        cout << "final answer = " << num << endl;
        c = getchar();
    }
}
#endif
#endif