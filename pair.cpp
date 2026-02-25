template <typename T, typename U>
class pair2 : public pair<T, U>{
    public:
    pair2(){
        this->first = (T)0;
        this->second = (U)0;
    }
    template <typename T1, typename U1>
    pair2(T1 x, U1 y){
        this->first = (T)x;
        this->second = (U)y;
    }
    template <typename T1, typename U1>
    pair2 (pair <T1, U1> y){
        this->first = (T)y.first;
        this->second = (U)y.second;
    }
    template <typename T1, typename U1>
    pair2 (pair2 <T1, U1> y){
        this->first = (T)y.first;
        this->second = (U)y.second;
    }
    template <typename T1>
    pair2(T1 x){
        this->first = (T)x;
        this->second = (U)x;
    }

    template <typename T1, typename U1>
    pair2 invert(pair2 <T1, U1> y){
        pair2 result;
        result.first = (T)y.second;
        result.second = (U)y.first;
        return result;
    }

    template <typename T1, typename U1>
    void operator=(pair <T1, U1> p2){
        this->first = (T)p2.first;
        this->second = (U)p2.second;
    }
    template <typename T1, typename U1>
    void operator=(pair2 <T1, U1> p2){
        this->first = (T)p2.first;
        this->second = (U)p2.second;
    }

    template <typename T1, typename U1>
    pair2 operator+(pair2 <T1, U1> p2){
        pair2 result(*this);
        result.first += (T)p2.first;
        result.second += (U)p2.second;
        return result;
    }
    template <typename T1, typename U1>
    pair2 operator-(pair2 <T1, U1> p2){
        pair2 result(*this);
        result.first -= (T)p2.first;
        result.second -= (U)p2.second;
        return result;
    }
    template <typename T1, typename U1>
    pair2 operator*(pair2 <T1, U1> p2){
        pair2 result(*this);
        result.first *= (T)p2.first;
        result.second *= (U)p2.second;
        return result;
    }
    template <typename T1, typename U1>
    pair2 operator/(pair2 <T1, U1> p2){
        pair2 result(*this);
        result.first /= (T)p2.first;
        result.second /= (U)p2.second;
        return result;
    }
    template <typename T1, typename U1>
    pair2 operator^(pair2 <T1, U1> p2){
        pair2 result(*this);
        result.first = (T)pow(result.first, (T)p2.first);
        result.second = (U)pow(result.second, (U)p2.second);
        return result;
    }

    template <typename T1, typename U1>
    void operator+=(pair2 <T1, U1> p2){
        this->first += (T)p2.first;
        this->second += (U)p2.second;
    }
    template <typename T1, typename U1>
    void operator-=(pair2 <T1, U1> p2){
        this->first -= (T)p2.first;
        this->second -= (U)p2.second;
    }
    template <typename T1, typename U1>
    void operator*=(pair2 <T1, U1> p2){
        this->first *= (T)p2.first;
        this->second *= (U)p2.second;
    }
    template <typename T1, typename U1>
    void operator/=(pair2 <T1, U1> p2){
        this->first /= (T)p2.first;
        this->second /= (U)p2.second;
    }
    template <typename T1, typename U1>
    void operator^=(pair2 <T1, U1> p2){
        this->first = (T)pow(this->first, (T)p2.first);
        this->second = (U)pow(this->first, (U)p2.second);
    }

    template <typename T1>
    pair2 operator+(T1 p2){
        pair2 result(*this);
        result.first += (T)p2;
        result.second += (U)p2;
        return result;
    }
    template <typename T1>
    pair2 operator-(T1 p2){
        pair2 result(*this);
        result.first -= (T)p2;
        result.second -= (U)p2;
        return result;
    }
    template <typename T1>
    pair2 operator*(T1 p2){
        pair2 result(*this);
        result.first *= (T)p2;
        result.second *= (U)p2;
        return result;
    }
    template <typename T1>
    pair2 operator/(T1 p2){
        pair2 result(*this);
        result.first /= (T)p2;
        result.second /= (U)p2;
        return result;
    }
    template <typename T1>
    pair2 operator^(T1 p2){
        pair2 result(*this);
        result.first = (T)pow(result.first, (T)p2);
        result.second = (U)pow(result.second, (U)p2);
        return result;
    }
    
    friend ostream& operator<<(ostream& os, const pair2& obj) {
        os << "(" << obj.first << "," << obj.second << ")";
        return os;
    }

    void display(){
        cout << "(" << this->first << ", " << this->second << ")" << endl;
    }
};

template <typename T, typename U>
pair2 <T, U> make_pair2(T e1, U e2){
    pair2 <T, U> result(e1, e2);
    // result.first = e1;
    // result.second = e2;
    return result;
}
#define pair pair2
#define make_pair make_pair2