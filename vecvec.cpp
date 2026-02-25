#include "vector.cpp"
#undef vT
#undef vvT
#define vT vec2 <T>
#define vvT vec2 <vT>
#define vv_T vecvec <T>
#undef vT1
#define vT1 vec2 <T1>
#define vvT1 vec2 <vT1>
#define vv_T1 vecvec <T1>

template <typename T>
class vecvec;
template <typename T>
class matrix;

template <typename T>
class vec2 : public vec <T>{
    public:
    using vector <T>::vector;
    template <typename T1>
    vv_T Transpose(vec2 <T1> e1){ // transpose
        vv_T result;
        vec2 <T> temp;
        for(int i=0; i<e1.size(); i++){
            temp.clear();
            temp.push_back((T)e1[i]);
            result.push_back(temp);
        }
        return result;
    }

    template <typename T1>
    void operator+=(vec2 <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] += (T)e1[i];}
    template <typename T1>
    void operator-=(vec2 <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] -= (T)e1[i];}
    template <typename T1>
    void operator*=(vec2 <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] *= (T)e1[i];}
    template <typename T1>
    void operator/=(vec2 <T1> e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] /= (T)e1[i];}

    template <typename T1>
    void operator+=(T1 e1) {for(auto &i:(*this)) i += e1;}
    template <typename T1>
    void operator-=(T1 e1) {for(auto &i:(*this)) i -= e1;}
    template <typename T1>
    void operator*=(T1 e1) {for(auto &i:(*this)) i *= e1;}
    template <typename T1>
    void operator/=(T1 e1) {for(auto &i:(*this)) i /= e1;}
    // template <typename T1>
    // vv_T put_below(vec2 <T1> e1){
    //     int size = max(this->size(), e1.size());
    //     this->resize(size);
    //     e1.resize(size);
    //     vv_T result(*this);
    //     resul;
    //     return result;
    // }
};

template <typename T>
class vecvec : public vvT{
    public:
    using vvT::vec2;

    // vecvec(int row){
    //     vi temp(0, row);
    //     for(int i=0; i<row; i++){
    //         this->push_back((vi)temp);
    //     }
    // }
    // vecvec(int row, int coloum){
    //     vi temp(0, coloum);
    //     for(int i=0; i<row; i++){
    //         this->push_back((vi)temp);
    //     }
    // }
    template <typename T1>
    vecvec(int row, T1 element){
        vT temp((T)element, row);
        for(int i=0; i<row; i++){
            this->push_back(temp);
        }
    }
    vecvec(int row){
        *this = vecvec(row, 0);
    }
    template <typename T1>
    vecvec(int row, int coloum, T1 element){
        vT temp(element, coloum);
        for(int i=0; i<row; i++){
            this->push_back(temp);
        }
    }
    vecvec(int row, int coloum){
        *this = vecvec(row, coloum, 0);
    }

    template <typename T1>
    vecvec(vvT1 e1){
        for(auto &i:e1) this->push_back((vT)i);
    }
    template <typename T1>
    vecvec(vT1 e1){
        this->push_back((vT)e1);
    }
    template <typename T1>
    vecvec(int row, vT1 e1){
        for(int i=0; i<row; i++) this->push_back((vT)e1);
    }

    template <typename T1>
    void operator=(vvT1 mat){
        this->clear();
        for(auto &i:mat) this->push_back(i);
        this->resize((*this)[0].size());
    }
    template <typename T1>
    void operator=(vv_T1 mat){
        this->clear();
        for(auto &i:mat) this->push_back(i);
        this->resize((*this)[0].size());
    }
    template <typename T1>
    void operator=(T1 s){
        for(int i=0; i<this->size(); i++){
            (*this)[i].clear();
            for(auto &j:s){
                (*this)[i].push_back((T)j);
            }
        }
    }

    template <typename T1>
    auto operator+(vvT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] += e1[i];
        return result;
    }
    template <typename T1>
    auto operator-(vvT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= e1[i];
        return result;
    }
    template <typename T1>
    auto operator*(vvT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] *= e1[i];
        return result;
    }
    template <typename T1>
    auto operator/(vvT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= e1[i];
        return result;
    }

    template <typename T1>
    auto operator+(vv_T1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] += e1[i];
        return result;
    }
    template <typename T1>
    auto operator-(vv_T1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= e1[i];
        return result;
    }
    template <typename T1>
    auto operator*(vv_T1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] *= e1[i];
        return result;
    }
    template <typename T1>
    auto operator/(vv_T1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= e1[i];
        return result;
    }

    template <typename T1>
    auto operator+(vT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] += (vT)e1;
        return result;
    }
    template <typename T1>
    auto operator-(vT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= (vT)e1;
        return result;
    }
    template <typename T1>
    auto operator*(vT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] *= (vT)e1;
        return result;
    }
    template <typename T1>
    auto operator/(vT1 e1){
        auto result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= (vT)e1;
        return result;
    }

    template <typename T1>
    auto operator+(T1 e1){
        auto result = *this;
        for(auto &i:result) i += (T)e1;
        return result;
    }
    template <typename T1>
    auto operator-(T1 e1){
        auto result = *this;
        for(auto &i:result) i -= (T)e1;
        return result;
    }
    template <typename T1>
    auto operator*(T1 e1){
        auto result = *this;
        for(auto &i:result) i *= (T)e1;
        return result;
    }
    template <typename T1>
    auto operator/(T1 e1){
        auto result = *this;
        for(auto &i:result) i /= (T)e1;
        return result;
    }

    template <typename T1>
    void operator+=(vT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] += (vT)e1;}
    template <typename T1>
    void operator-=(vT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] -= (vT)e1;}
    template <typename T1>
    void operator*=(vT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] *= (vT)e1;}
    template <typename T1>
    void operator/=(vT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] /= (vT)e1;}

    template <typename T1>
    void operator+=(vvT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] += (vT)e1[i];}
    template <typename T1>
    void operator-=(vvT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] -= (vT)e1[i];}
    template <typename T1>
    void operator*=(vvT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] *= (vT)e1[i];}
    template <typename T1>
    void operator/=(vvT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] /= (vT)e1[i];}

    template <typename T1>
    void operator+=(vv_T1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] += (vT)e1[i];}
    template <typename T1>
    void operator-=(vv_T1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] -= (vT)e1[i];}
    template <typename T1>
    void operator*=(vv_T1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] *= (vT)e1[i];}
    template <typename T1>
    void operator/=(vv_T1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] /= (vT)e1[i];}

    auto Transpose(){
        auto result = (*this);
        result.resize((*this)[0].size());
        for(int i=0; i<result.size(); i++){
            result[i].clear();
            for(int j=0; j<this->size(); j++){
                result[i].push_back((*this)[j][i]);
            }
        }
        return result;
    }

    template <typename T1>
    void put_right(vvT1 e1){ // right augmentation
        int row = this->size();
        int col = (*this)[0].size();
        for(int i=0; i<row; i++){
            for(int j=0; j<col; j++){
                (*this)[i].push_back(e1[i][j]);
            }
        }
    }
    template <typename T1>
    void put_below(vvT1 e1){
        vT temp;
        for(int i=0; i<e1.size(); i++){
            temp.clear();
            for(int j=0; j<(*this)[0].size(); j++){
                temp.push_back(e1[i][j]);
            }
            (*this).push_back(temp);
        }

        for(int i=0; i<e1.size(); i++){
            (*this)[(*this).size() - 1 - i].resize((*this)[0].size());
        }
    }

    vecvec cofactor(int frow, int fcol){
        vv_T result;
        vT temp;
        for(int i=0; i<(*this).size(); i++){
            if(i != frow){
                temp.clear();
                result.push_back(temp);
                for(int j=0; j<(*this)[0].size(); j++){
                    if(j != fcol){
                        result[i - (i>frow)].push_back((*this)[i][j]);
                    }
                }
            }
        }
        return result;
    }

    void display(){
        for(auto &i:(*this)) i.display();
    }

    friend ostream& operator<<(ostream& os, const vecvec& obj) {
        os << "(" << endl;
        for(int i=0; i<obj.size() - 1; i++){
            os << obj[i] << endl; 
        }
        os << obj[obj.size() - 1] << endl << ")";
        return os;
    }

    template <typename T1>
    void change_row(int row, vT1 elements){
        for(int i=0; i<(*this)[row-1].size(); i++){
            (*this)[row-1][i] = elements[i];
        }
    }

    template <typename T1>
    void change_coloum(int coloum, vT1 elements){
        for(int i=0; i<(*this).size(); i++){
            (*this)[i][coloum - 1] = elements[i];
        }
    }

    void resize2(int row, int col){
        this->resize(row);
        for(int i=0; i<row; i++){
            (*this)[i].resize(col);
        }
    }

    void zero(){
        for(int i=0; i<this->size(); i++){
            for(auto &j:(*this)[i]) j = (T)0;
        }
    }
};

#undef vector
#define vector vec2
// #define resize resize2
