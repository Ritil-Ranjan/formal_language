#include "pow.cpp"
#define vT vector <T>
#define vT1 vector <T1>

template <typename T>
class vec : public vT{
    public:
    using vT::vector;
    template <typename T1>
    vec(vT1 e1){
        for(auto &i:e1) this->push_back(i);
    }

    template <typename T1>
    vec(T1 element, int size){
        // cout << "c2 called" << endl;
        for(int i=0; i<size; i++){
            this->push_back((T)element);
        }
    }

    template <typename T1, typename T2>
    vec(T1 a1, T2 b1, int c){
        T a = (T)a1;
        T b = (T)b1;
        this->push_back(a);
        for(int i=0; i<c-1; i++){
            a += b;
            this->push_back(a);
        }
    }

    // template <typename T1>
    // void operator=(vec <T1> s){
    //     this->clear();
    //     for(auto &i:s) this->push_back((T)i);
    // }

    template <typename T1>
    void operator=(T1 s){
        this->clear();
        // for(auto &i:s) this->push_back((T)i);
        this->push_back(s);
    }

    // template <typename T1>
    // void operator+=(vec <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] += e1[i];}
    // template <typename T1>
    // void operator-=(vec <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] -= e1[i];}
    // template <typename T1>
    // void operator*=(vec <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] *= e1[i];}
    // template <typename T1>
    // void operator/=(vec <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] /= e1[i];}

    template <typename T1>
    void operator+=(T1 e1) {for(auto &i:(*this)) i += e1;}
    template <typename T1>
    void operator-=(T1 e1) {for(auto &i:(*this)) i -= e1;}
    template <typename T1>
    void operator*=(T1 e1) {for(auto &i:(*this)) i *= e1;}
    template <typename T1>
    void operator/=(T1 e1) {for(auto &i:(*this)) i /= e1;}

    template <typename T1>
    vec operator+(vec <T1> e1){
        vec <T> result = *this;
        for(int i=0; i<result.size(); i++) result[i] += (T)e1[i];
        return result;
    }
    template <typename T1>
    vec operator-(vec <T1> e1){
        vec <T> result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= (T)e1[i];
        return result;
    }
    template <typename T1>
    vec operator*(vec <T1> e1){
        vec <T> result = *this;
        for(int i=0; i<result.size(); i++) result[i] *= (T)e1[i];
        return result;
    }
    template <typename T1>
    vec operator/(vec <T1> e1){
        vec <T> result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= (T)e1[i];
        return result;
    }

    template <typename T1>
    vec operator+(T1 e1){
        vec <T> result = *this;
        for(auto &i:result) i += (T)e1;
        return result;
    }
    template <typename T1>
    vec operator-(T1 e1){
        vec <T> result = *this;
        for(auto &i:result) i -= (T)e1;
        return result;
    }
    template <typename T1>
    vec operator*(T1 e1){
        vec <T> result = *this;
        for(auto &i:result) i *= (T)e1;
        return result;
    }
    template <typename T1>
    vec operator/(T1 e1){
        vec <T> result = *this;
        for(auto &i:result) i /= (T)e1;
        return result;
    }

    template <typename T1>
    vec operator++(T1 e1){ // right augmentation
        vec <T> result = *this;
        for(auto &i:e1) result.push_back((T)i);
        return result;
    }

    T dot(vT1 e1){
        double result = 0;
        for(int i=0; i<this->size(); i++){
            result += (*this)[i] * e1[i];
        }
        return result;
    }

    void display(){
        for(auto &i:(*this)) cout << i << " ";
        cout << endl;
    }

    friend ostream& operator<<(ostream& os, const vec& obj) {
        os << "(";
        for(int i=0; i<obj.size() - 1; i++){
            os << obj[i] << ","; 
        }
        os << obj[obj.size() - 1] << ")";
        return os;
    }

    int min_index(){
        int index = 0;
        T min_element = (*this)[0];
        for(int i=1; i<this->size(); i++){
            if((*this)[i] < min_element){
                index = i;
                min_element = (*this)[i];
            }
        }
        return index;
    }

    int max_index(){
        int index = 0;
        T max_element = (*this)[0];
        for(int i=1; i<this->size(); i++){
            if((*this)[i] > max_element){
                index = i;
                max_element = (*this)[i];
            }
        }
        return index;
    }
};

#define vector vec
