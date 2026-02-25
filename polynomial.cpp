// LIST OF WARNINGS:-

#include <bits/stdc++.h>
#include "unbounded.h"
using namespace std;
char useless;
#define RS useless = getchar();
#define vd vector<double>
#define ui unsigned int
#define pdd pair<double, double>
#define vpdd vector<pdd>
#define vb vector<bool>
#define pbb pair<bool, bool>
#define vpbb vector<pbb>
// #define SMALL 0.001
#define vr vector<rational>
#define prr pair<rational, rational>
#define vprr vector<prr>
#define ppp pair<polynomial, polynomial>
#define mprrw vector<pair<prr, whole>>

bool intersect(const prr& interval1, const prr& interval2){
    if(interval1.first <= interval2.first)
        if(interval2.first <= interval1.second) return 1;
    if(interval2.first <= interval1.first)
        if(interval1.first <= interval2.second) return 1;
    return 0;
}

class polynomial{
    public:
    vr coeff; // 1st element denotes constant term
    whole size() const{ return coeff.size();}
    void resize(const size_t& param){ coeff.resize(param);}
    void push_back(const rational& r){ coeff.push_back(r);}
    void pop_back(){ coeff.pop_back();}
    rational operator[](const whole& index) const{ return coeff[(ull)index];}
    polynomial& simplify(){
        while(!coeff.back()){ pop_back();}
        if(coeff.empty()) coeff.push_back(0);
        return *this;
    }
    polynomial(const vr& vec = {0}){ coeff = vec;}
    polynomial(const polynomial& other){ coeff = other.coeff;}
    polynomial(const rational& r){ coeff.push_back(r);}
    explicit operator bool() const{ if(size()==1 && coeff[0]==0) return 1; else return 0;}
    explicit operator rational() const{ return coeff[coeff.size()-1];}
    polynomial& operator=(const polynomial& other){
        coeff = other.coeff;
        return *this;
    }

    polynomial operator+(const polynomial& other) const{
        if(other.size() < size()){
            polynomial New = *this;
            for(whole i=0; i<other.size(); i++){
                New[i] += other[i];
            }
            return New;
        }
        polynomial New = other;
        for(whole i=0; i<size(); i++){
            New[i] += coeff[(ull)i];
        }
        return New.simplify();
    }
    polynomial& operator+=(const polynomial& other){
        for(whole i=0; i<size(); i++)
            coeff[(ull)i] += other[i];
        for(whole i=size(); i<other.size(); i++)
            push_back(other[i]);
        return simplify();
    }
    polynomial operator-() const{
        polynomial New = *this;
        for(whole i=0; i<size(); i++) New[i] = -coeff[(ull)i];
        return New.simplify();
    }
    polynomial operator-(const polynomial& other) const{
        return (-other + *this).simplify();
    }
    polynomial& operator-=(const polynomial& other){
        for(whole i=0; i<size(); i++)
            coeff[(ull)i] -= other[i];
        for(whole i=size(); i<other.size(); i++)
            push_back(-other[i]);
        return simplify();
    }
    polynomial operator*(const polynomial& other) const{
        polynomial answer;
        answer.resize((ull)(size() + other.size() - 1));
        for(whole i=0; i<answer.size(); i++){
            whole min;
            if(i < size()) min = i;
            else min = size();
            for(whole j=0; j<min; j++){
                answer[i] += coeff[(ull)j] * other[i-j];
            }
        }
        return answer;
    }
    polynomial operator*=(const polynomial& other){
        *this = *this * other;
        return *this;
    }
    polynomial operator*(const rational& other) const{
        if(!other) return polynomial();
        polynomial answer = *this;
        for(auto& r:answer.coeff) r *= other;
        return answer;
    }
    polynomial& operator*=(const rational& other){
        if(!other) return *this = polynomial();
        for(auto& r:coeff) r *= other;
        return *this;
    }
    void left_shift(const whole& num = 1){
        if(!num) return;
        for(whole i=0; i<(whole)size()-num; i++) coeff[(ull)i] = coeff[(ull)(i+num)];
        for(whole i=0; i<(whole)num; i++)
            if(size() != 1) pop_back();
            else return;
    }
    void right_shift(const whole& num = 1){
        whole n = size();
        for(whole i=0; i<num; i++) push_back(0);
        for(whole i=size()-1; i>=((whole)size()-n); i--)
            coeff[(ull)i] = coeff[(ull)(i-num)];
        if((whole)size() < n * (whole)2) n = (whole)size() - n;
        for(whole i=0; i<n; i++) coeff[(ull)i] = 0;
    }
    polynomial right_shift2(const whole& num=1){
        polynomial answer(vr((ull)(num + size()),0));
        whole n = answer.size() - size();
        for(whole i=0; i<size(); i++) answer[i+n] = coeff[(ull)i];
        return answer;
    }
    ppp operator/(const polynomial& divisor) const{// {quotient, remainder}
        polynomial dividend = *this;
        polynomial quotient;
        while(dividend.size() >= divisor.size()){
            rational r = (rational)dividend/(rational)divisor;
            quotient.right_shift();
            quotient[0] = r;
            dividend -= (divisor * r).right_shift2(dividend.size() - divisor.size());
            dividend.simplify();
        }
        quotient.simplify();
        return make_pair(quotient, dividend);
    }
    polynomial HCF(const polynomial& other) const{
        polynomial temp = (*this/other).second;
        if(!temp) return other;
        return other.HCF(temp);
    }
    
    rational evaluate(rational x = 0) const{
        if(!size()) return 0;
        rational answer = coeff[0];
        for(whole i=1; i<size(); i++) answer += coeff[(ull)i] * (x ^ i);
        return answer;
    }
    polynomial derivative() const{
        vr temp;
        for(whole i=1; i<size(); i++){
            temp.push_back(i * coeff[(ull)i]);
        }
        if(temp.empty()) temp.push_back(0);
        return polynomial(temp);
    }
    rational NR(rational start = 0, rational error = 0.01) const{
        rational old = start;
        polynomial del = derivative();
        rational diff = evaluate(old)/del.evaluate(old);
        while(diff > error || diff < -error){
            old -= diff;
            diff = evaluate(old)/del.evaluate(old);
        }
        return old;
    }
    bool positive(rational x) const{ return evaluate(x) > 0;}
    prr bisection(rational left = -1, rational right = 1, rational error = 0.01) const{
        bool sign = positive(right);
        if(sign == positive(left)) throw "wrong input to bisection method";
        rational middle;
        while(right - left > error){
            middle = (right - left) / 2;
            if(sign == positive(middle)) right = middle;
            else left = middle;
        }
        return make_pair(left, right);
    }
    void update(prr& interval) const{
        if(!evaluate(interval.second)){
            interval.first = interval.second;
            return;
        }
        if(!evaluate(interval.first)){
            interval.second = interval.first;
            return;
        }
        bool sign = positive(interval.second);
        rational middle = interval.first.find_middle(interval.second);
        if(sign == positive(middle)) interval.second = middle;
        else interval.first = middle;
    }
    bool check_root(prr& interval, const polynomial& del) const{
        rational& left = interval.first;
        rational& right = interval.second;
        rational middle;
        while(positive(left) == positive(right)){
            if(left == right) return 0;
            if(!del.evaluate(left)) return 0;
            if(!del.evaluate(right)) return 0;
            if(right - evaluate(right)/del.evaluate(right) < left) return 0;
            if(left - evaluate(left)/del.evaluate(left) > right) return 0;
            del.update(interval);
        }
        return 1;
    }
    mprrw simple_roots() const{// assume every root has multiplicity 1
        polynomial del = derivative();
        mprrw del_root = del.roots();
        auto it = del_root.begin();
        while(it != del_root.end()){
            if(check_root(it->first, del)){// if the peak is on correct side of x axis
                prr& interval = it->first;
                rational& left = interval.first;
                rational& right = interval.second;
                while(positive(left) != positive(right)) del.update(interval);
                it++; // ensure both intervals are also on correct side of x axis
                continue;
            }
            it = del_root.erase(it);// is peak is on wrong side then delete it
        }

        it--;
        rational left_end = del_root.begin()->first.first;
        rational right_end = it->first.second;
        left_end -= evaluate(left_end)/del.evaluate(left_end);
        right_end -= evaluate(right_end)/del.evaluate(right_end);
        
        mprrw answer;
        answer.push_back(make_pair(make_pair(left_end, del_root.begin()->first.first),1));
        for(whole i=1; i<del.size(); i++){
            answer.push_back(make_pair(make_pair(del_root[(ull)i-1].first.second,
                del_root[(ull)i].first.first),1));
        }
        answer.push_back(make_pair(make_pair(it->first.second, right_end), 1));
        for(whole i=1; i<answer.size(); i++) if(answer[(ull)i-1] < answer[(ull)i])
            throw "simple_roots not sorted";
        return answer;
    }
    // mprrw common_roots(const polynomial& other) const{
    //     mprrw root1 = roots();
    //     mprrw root2 = other.roots();
    //     for(auto& r1:root1){
    //         for(auto& r2:root2){
    //             while(intersect(r1.first, r2.first)){
    //                 update(r1.first);
    //             }
    //         }
    //     }
    // }
    mprrw roots(rational error = 0) const{
        if(size() <= 1) return {};
        if(size() == 2){
            rational temp = -coeff[0]/coeff[1];
            prr answer = make_pair(temp-1, temp+1); // 1 was added and subtracted
            // so as to avoid rounding errors of rational data type
            if(error) while(answer.second - answer.first > error) update(answer);
            return {make_pair(answer,1)};
        }
        polynomial del = derivative();
        polynomial hcf = HCF(del);
        polynomial simple = (*this/hcf).first;
        mprrw answer = simple.simple_roots();
        if(hcf.size() == 1) return answer;

        mprrw hcf_roots = hcf.roots();
        mprrw temp1;
        for(auto& root:hcf_roots){// for every pw root interval of HCF
            temp1 = answer;// stores the vp of root interval overlapping
            while(temp1.size() > 1){
                hcf.update(root.first);
                auto it = temp1.begin();
                while(it != temp1.end()){
                    if(intersect(it->first, root.first)) it++;
                    else it = temp1.erase(it);
                }
            }
            if(!temp1.size()) throw "hcf root not overlapping with any root";
        }

        for(whole i=1; i<hcf.size(); i++) if(hcf[(ull)i-1] < hcf[(ull)i])
            throw "hcf_roots not sorted";
        auto it1 = answer.begin();
        auto it2 = hcf_roots.begin();
        while(it1 != answer.end()){
            if(intersect(it1->first, it2->first)){
                it1->second += it2->second;
                it2++;
            }
            it1++;
        }

        if(error){
            for(auto& roots:answer){
                while(roots.first.second - roots.first.first > error)
                    update(roots.first);
            }
        }
        return answer;
        // mprrw answer, prev = del.roots();
        // whole n = prev.size();
        // for(auto& interval:prev){
        //     while(positive(interval.first) != positive(interval.second)){
        //         del->update(interval);
        //     }
        // }// this step ensured that no roots of this polynomial are present in prev's intervals
        // rational left = prev[(ull)n-1].second;
    }
};

int main(){
    
    return 0;
}