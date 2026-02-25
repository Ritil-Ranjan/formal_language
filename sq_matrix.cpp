#include "matrix.cpp"
#define sqT sq_matrix <T>
#define sqT1 sq_matrix <T1>

template <typename T>
class sq_matrix;
sq_matrix <int> zero_matrix(int row);
sq_matrix <int> identity_matrix(int row);

template <typename T>
class sq_matrix : public mT{
    public:
    using mT::matrix;

    template <typename T1>
    sq_matrix(vT1 e1){
        for(int i=0; i<e1.size(); i++){
            this->push_back((vT)e1);    
        }
    }

    template <typename T1>
    void operator=(mT1 mat){
        this->clear();
        for(auto &i:mat) this->push_back(i);
        this->resize((*this)[0].size());
    }
    // template <typename T1>
    // void operator=(T1 s){
    //     this->clear();
    //     vT temp;
    //     for(auto &j:s) temp.push_back((T)j);
    //     for(int i=0; i<s.size(); i++) this->push_back(temp);
    // }

    template <typename T1>
    sq_matrix operator+(vvT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] += e1[i];
        return result;
    }
    template <typename T1>
    sq_matrix operator-(vvT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= e1[i];
        return result;
    }
    template <typename T1>
    sq_matrix operator*(vvT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] *= e1[i];
        return result;
    }
    template <typename T1>
    sq_matrix operator/(vvT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= e1[i];
        return result;
    }

    template <typename T1>
    sq_matrix operator+(mT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] += e1[i];
        return result;
    }
    template <typename T1>
    sq_matrix operator-(mT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= e1[i];
        return result;
    }
    template <typename T1>
    sq_matrix operator*(mT1 e1){
        int row = this->size();
        int col = e1[0].size();
        sqT result(row, col);
        for(int i=0; i<row; i++){
            for(int j=0; j<col; j++){
                for(int k=0; k<row; k++){
                    result[i][j] += (*this)[i][k] * e1[k][j];
                }
            }
        }
        return result;
    }
    template <typename T1>
    sq_matrix operator/(mT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= e1[i];
        return result;
    }

    template <typename T1>
    sq_matrix operator+(sqT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] += e1[i];
        return result;
    }
    template <typename T1>
    sq_matrix operator-(sqT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= e1[i];
        return result;
    }
    template <typename T1>
    sq_matrix operator*(sqT1 e1){
        int row = this->size();
        sqT result(row, row);
        for(int i=0; i<row; i++){
            for(int j=0; j<row; j++){
                result[i][j] = (*this)[i][0] * e1[0][j];
                for(int k=1; k<row; k++){
                    result[i][j] += (*this)[i][k] * e1[k][j];
                }
            }
        }
        return result;
    }
    template <typename T1>
    sq_matrix operator/(sqT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= e1[i];
        return result;
    }

    template <typename T1>
    sq_matrix operator+(vT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] += (vT)e1;
        return result;
    }
    template <typename T1>
    sq_matrix operator-(vT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] -= (vT)e1;
        return result;
    }
    template <typename T1>
    sq_matrix operator*(vT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] *= (vT)e1;
        return result;
    }
    template <typename T1>
    sq_matrix operator/(vT1 e1){
        sqT result = *this;
        for(int i=0; i<result.size(); i++) result[i] /= (vT)e1;
        return result;
    }

    template <typename T1>
    sq_matrix operator+(T1 e1){
        sqT result = *this;
        for(auto &i:result) i += (T)e1;
        return result;
    }
    template <typename T1>
    sq_matrix operator-(T1 e1){
        sqT result = *this;
        for(auto &i:result) i -= (T)e1;
        return result;
    }
    template <typename T1>
    sq_matrix operator*(T1 e1){
        sqT result = *this;
        for(auto &i:result) i *= (T)e1;
        return result;
    }
    template <typename T1>
    sq_matrix operator/(T1 e1){
        sqT result = *this;
        for(auto &i:result) i /= (T)e1;
        return result;
    }

    sq_matrix operator^(int n){
        // cout << "n = " << n << ", count = " << ++count1 << endl;
        // useless = getchar();
        if(n == 1){
            cout << *this << endl;
            return *this;
        }
        if(n % 2 == 0){
            auto result = ((*this) ^ (n/2)) * ((*this) ^ (n/2));
            cout << result << endl;
            return result;
        }
        else{
            auto result = ((*this) ^ (1+n/2)) * (*this) ^ (n/2);
            cout << result << endl;
            return result;
        }
    }

    template <typename T1>
    sq_matrix Transpose(vvT1 e1){
        sqT result;
        result.resize(e1[0].size());
        for(int i=0; i<result.size(); i++){
            for(int j=0; j<e1.size(); j++){
                result[i].push_back((T)e1[j][i]);
            }
        }
        return result;
    }

    T det(){
        if(this->size() == 1) return (*this)[0][0];
        T result = 0;
        for(int i=0; i<this->size(); i++){
            result += pow(-1, i) * (*this)[0][i] * ((sq_matrix)(this->cofactor(0, i))).det();
        }
        return result;
    }

    sq_matrix inv(){
        if(!this->det()) return *this;
        int row = this->size();
        matrix <T> a1 = *this;
        matrix <T> a2 = identity_matrix(row);
        a1.put_right(a2);
        for(int i=0; i<row; i++){
            a1.row_transform(i, i);
        }
        for(int i=0; i<row; i++){
            for(int j=0; j<row; j++){
                a2[i][j] = a1[i][j+row];
            }
        }
        return a2;
    }

    friend ostream& operator<<(ostream& os, const sq_matrix& obj) {
        os << "(" << endl;
        for(int i=0; i<obj.size() - 1; i++){
            os << obj[i] << endl; 
        }
        os << obj[obj.size() - 1] << endl << ")";
        return os;
    }
    // template <typename T1>
    // T det(sqT )
};

sq_matrix <int> zero_matrix(int row){
    sq_matrix <int> result(row, row);
    return result;
}

sq_matrix <int> identity_matrix(int row){
    sq_matrix <int> result = zero_matrix(row);
    for(int i=0; i<row; i++){
        result[i][i] = 1;
    }
    return result;
}
