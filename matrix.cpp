#include "vecvec.cpp"
#define mT matrix <T>
#define mT1 matrix <T1>

template <typename T>
class matrix : public vv_T{
    public:
    using vv_T :: vecvec;

    // template <typename T1>
    // matrix operator+(vvT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] += e1[i];
    //     return result;
    // }
    // template <typename T1>
    // matrix operator-(vvT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] -= e1[i];
    //     return result;
    // }
    // template <typename T1>
    // matrix operator*(vvT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] *= e1[i];
    //     return result;
    // }
    // template <typename T1>
    // matrix operator/(vvT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] /= e1[i];
    //     return result;
    // }
    matrix <int> zero_matrix(int row, int col){
        matrix <int> result(row, col);
        return result;
    }

    template <typename T1>
    matrix operator+(mT1 e1){
        matrix result = *this;
        for(int i=0; i<result.size(); i++) result[i] += e1[i];
        return result;
    }
    template <typename T1>
    matrix operator-(mT1 e1){
        matrix result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= e1[i];
        return result;
    }
    template <typename T1>
    matrix operator*(mT1 e1){
        int row = this->size();
        int col = e1[0].size();
        int op = min(e1.size(), (*this)[0].size());
        matrix result = *this;
        result.resize(row, col);
        result.zero();
        for(int i=0; i<row; i++){
            for(int j=0; j<col; j++){
                result[i][j] += (*this)[i][0] * e1[0][j];
                for(int k=1; k<op; k++){
                    result[i][j] += (*this)[i][k] * e1[k][j];
                }
            }
        }
        return result;
    }
    template <typename T1>
    matrix operator/(mT1 e1){
        matrix result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= e1[i];
        return result;
    }

    template <typename T1>
    void operator+=(mT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] += e1[i];}
    template <typename T1>
    void operator-=(mT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] -= e1[i];}
    template <typename T1>
    void operator*=(mT1 e1) {
        mT result((*this) * e1);
        *this = result;
    }
    template <typename T1>
    void operator/=(mT1 e1) {for(int i=0; i<(*this).size(); i++) (*this)[i] /= e1[i];}

    // template <typename T1>
    // matrix operator+(vT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] += (vT)e1;
    //     return result;
    // }
    // template <typename T1>
    // matrix operator-(vT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] -= (vT)e1;
    //     return result;
    // }
    // template <typename T1>
    // matrix operator*(vT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] *= (vT)e1;
    //     return result;
    // }
    // template <typename T1>
    // matrix operator/(vT1 e1){
    //     mT result = *this;
    //     for(int i=0; i<result.size(); i++) result[i] /= (vT)e1;
    //     return result;
    // }

    // template <typename T1>
    // matrix operator+(T1 e1){
    //     mT result = *this;
    //     for(auto &i:result) i += (T)e1;
    //     return result;
    // }
    // template <typename T1>
    // matrix operator-(T1 e1){
    //     mT result = *this;
    //     for(auto &i:result) i -= (T)e1;
    //     return result;
    // }
    // template <typename T1>
    // matrix operator*(T1 e1){
    //     mT result = *this;
    //     for(auto &i:result) i *= (T)e1;
    //     return result;
    // }
    // template <typename T1>
    // matrix operator/(T1 e1){
    //     mT result = *this;
    //     for(auto &i:result) i /= (T)e1;
    //     return result;
    // }

    void row_transform(int row, int col){
        T pivot = (*this)[row][col];
        (*this)[row] /= pivot;
        for(int i=0; i<this->size(); i++){
            if(i != row){
                (*this)[i] -= (*this)[row] * (*this)[i][col];
            }
        }
    }

    void row_transform_below(int row, int col){
        T pivot = (*this)[row][col];
        (*this)[row] /= pivot;
        for(int i=row+1; i<this->size(); i++){
            (*this)[i] -= (*this)[row] * (*this)[i][col];
        }
    }

    int find_non_zero(int crow, int ccol){
        for(int i=crow; i<this->size(); i++){
            if((*this)[i][ccol]) return i;
        }
        return this->size();
    }

    void row_echeleon(){
        int crow, ccol = 0;
        int trow = (*this).size();
        int tcol = (*this)[0].size();
        for(int i=0; i<trow; i++){
            do {crow = find_non_zero(i, ccol++);}
            while(crow == trow);
            i = crow;
            row_transform_below(crow, ccol - 1); 
        }
    }

    friend ostream& operator<<(ostream& os, const matrix& obj) {
        os << "(" << endl;
        for(int i=0; i<obj.size() - 1; i++){
            os << obj[i] << endl; 
        }
        os << obj[obj.size() - 1] << endl << ")";
        return os;
    }

    void row_exchange(int r1, int r2){
        vT temp = (*this)[r1];
        (*this)[r1] = (*this)[r2];
        (*this)[r2] = temp;
    }

    void coloum_exchange(int c1, int c2){
        vT temp;
        for(int i=0; i<this->size(); i++){
            temp.push_back((*this)[i][c1]);
        }
        for(int i=0; i<this->size(); i++){
            (*this)[i][c1] = (*this)[i][c2];
        }
        for(int i=0; i<this->size(); i++){
            (*this)[i][c2] = temp[i];
        }
    }

    vT col(int coloum){
        vT result;
        for(int i=0; i<this->size(); i++){
            result.push_back((*this)[i][coloum]);
        }
        return result;
    }

    vT dot(vT v1){
        vT result;
        result.resize(this->size());
        for(int i=0; i<result.size(); i++){
            result[i] = dot((*this)[i], v1);
        }
        return result;
    }
};

