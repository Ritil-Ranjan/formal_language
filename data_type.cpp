#include <bits/stdc++.h>
using namespace std;

class int2{
    int value;
    public:
    void display(){
        cout << this->value;
    }

    template <typename T>
    void operator=(T a){
        this->value = a.value;
    }

    void operator++(){
        (this->value)++;
    }
    void operator--(){
        (this->value)--;
    }
    

    template <typename T>
    void operator+=(T a){
        this->value += a.value;
    }
    template <typename T>
    void operator-=(T a){
        this->value -= a.value;
    }
    template <typename T>
    void operator*=(T a){
        this->value *= a.value;
    }
    template <typename T>
    void operator/=(T a){
        this->value /= a.value;
    }

    private:
    template <typename T>
    int2 operator+(T a){
        int2 result = *this;
        result += a;
        return result;
    }
    template <typename T>
    int2 operator-(T a){
        int2 result = *this;
        result -= a;
        return result;
    }
    template <typename T>
    int2 operator*(T a){
        int2 result = *this;
        result *= a;
        return result;
    }
    template <typename T>
    int2 operator/(T a){
        int2 result = *this;
        result /= a;
        return result;
    }
};
class float2 : public int2{
    float value;

    template <typename T>
    float2 operator+(T a){
        float2 result = *this;
        result += a;
        return result;
    }
    template <typename T>
    float2 operator-(T a){
        float2 result = *this;
        result -= a;
        return result;
    }
    template <typename T>
    float2 operator*(T a){
        float2 result = *this;
        result *= a;
        return result;
    }
    template <typename T>
    float2 operator/(T a){
        float2 result = *this;
        result /= a;
        return result;
    }
};

class bool2 : public int2{
    bool value;

    template <typename T>
    bool2 operator+(T a){
        bool2 result = *this;
        result += a;
        return result;
    }
    template <typename T>
    bool2 operator-(T a){
        bool2 result = *this;
        result -= a;
        return result;
    }
    template <typename T>
    bool2 operator*(T a){
        bool2 result = *this;
        result *= a;
        return result;
    }
    template <typename T>
    bool2 operator/(T a){
        bool2 result = *this;
        result /= a;
        return result;
    }
};

class double2 : public int2{
    double value;

    template <typename T>
    double2 operator+(T a){
        double2 result = *this;
        result += a;
        return result;
    }
    template <typename T>
    double2 operator-(T a){
        double2 result = *this;
        result -= a;
        return result;
    }
    template <typename T>
    double2 operator*(T a){
        double2 result = *this;
        result *= a;
        return result;
    }
    template <typename T>
    double2 operator/(T a){
        double2 result = *this;
        result /= a;
        return result;
    }
};

#define int int2
#define bool bool2
#define float float2
#define double double2