// LIST OF WARNINGS:-

// 1. (Matrix) constructor used when matrix was already filled 

#include "unbounded.h"
#include <stdexcept>
using namespace std;
#define vr vector<rational>
#define vvr vector<vr>
#define vRV vector<RowVector>
#define pMRV pair<Matrix, RowVector>
#define pMvr pair<Matrix, vr>
// Forward declarations
class ColumnVector;
class Matrix;

class RowVector{
public:
    vr data;
    RowVector(){}
    RowVector(whole n, const rational& val = 0): data((ull)n, val){}
    RowVector(const vr& vec): data(vec){}
    // Copy constructor
    RowVector(const RowVector& other): data(other.data){}
    // (Optional for clarity) also define:
    RowVector& operator=(const RowVector& other){
        if (this != &other) data = other.data;
        return *this;
    }
    // Add elements
    void push_back(const rational& x){ data.push_back(x);}
    void emplace_back(const rational& x){ data.emplace_back(x);}
    // Remove last element
    void pop_back(){ data.pop_back();}
    // Clear all
    void clear(){ data.clear();}
    bool empty() const{ return data.empty();}
    whole size() const{ return data.size();}
    // Element access
    rational& operator[](const int2& i){
        try{
            if(i >= size()) throw "RowVec::[]() index too high ";
            if(-i > size()) throw "RowVec::[]() index too low ";
            return data[i>=0 ? (ull)i: (ull)(i + size())];
        } catch(const string& str){
            cout << str << "i = " << i << endl;
            cout << "*this = " << *this;
        }
    }
    const rational& operator[](const int2& i) const{
        try{
            if(i >= size()) throw "RowVec::[] const() index too high ";
            if(-i > size()) throw "RowVec::[] const() index too low ";
            return data[i>=0 ? (ull)i: (ull)(i + size())];
        } catch(const string& str){
            cout << str << "i = " << i << endl;
            cout << "*this = " << *this;
        }
    }
    // Addition
    RowVector operator+(const RowVector& other) const{
        try{
            if(size() != other.size()) throw "RowVec::+() Size mismatch";
            RowVector res(size());
            for(whole i = 0; i < size(); ++i)
                res[i] = data[(ull)i] + other[i];
            return res;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    RowVector& operator+=(const RowVector& other){
        try{
            if(size() != other.size()) throw "RowVec::+=() Size mismatch";
            for(whole i = 0; i < size(); ++i)
                data[(ull)i] += other[i];
            return *this;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    // Subtraction
    RowVector operator-(const RowVector& other) const{
        try{
            if(size() != other.size()) throw "RowVec::-() Size mismatch";
            RowVector res(size());
            for(whole i = 0; i < size(); ++i)
                res[i] = data[(ull)i] - other[i];
            return res;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    RowVector& operator-=(const RowVector& other){
        try{
            if(size() != other.size()) throw "RowVec::-=() Size mismatch";
            for(whole i = 0; i < size(); ++i)
                data[(ull)i] -= other[i];
            return *this;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    // Scalar multiplication
    RowVector& operator*=(const rational& scalar){
        for(auto& element:*this) element *= scalar;
        return *this;
    }
    RowVector operator*(const rational& scalar) const{
        RowVector res(size());
        for(whole i = 0; i < size(); ++i) res[i] = data[(ull)i] * scalar;
        return res;
    }
    RowVector& operator/=(const rational& scalar){
        try{
            if(!scalar) throw "RowVector::/= () scalar = 0";
            return *this *= (rational)1/scalar;
        } catch(const string& str){
            cout << str << endl << "*this = " << *this;
        }
    }
    RowVector operator/(const rational& scalar){
        try{
            if(!scalar) throw "RowVector::/ () scalar = 0";
            return *this * (rational)1/scalar;
        } catch(const string& str){
            cout << str << endl << "*this = " << *this;
        }
    }
    // Dot product with ColumnVector
    rational operator*(const ColumnVector& col) const;
    rational dot(const RowVector& other) const{
        try{
            if(size() != other.size()) throw "Row_vector::dot() Size mismatch";
            rational dot = 0;
            for(whole i = 0; i < size(); ++i)
                dot += data[(ull)i] * other[(ull)i];
            return dot;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    // Transpose: RowVector to ColumnVector
    ColumnVector T() const;
    RowVector operator*(const Matrix& other) const{
        try{
            if(size() != other.cols()) throw "RowVector::* const() size mismatch";
            RowVector answer(size());
            for(whole i=0; i<size(); i++){
                for(auto& col1:other) answer[i] += data[(ull)i] * col1[i];
            }
            return answer;
        } catch(const string& str){
            cout << str << "*this = " << *this;
            cout << endl << "other = " << other;
        }
    }
    RowVector& operator*=(const Matrix& other){ return *this = *this * other;}
    bool operator==(const RowVector& other) const{ return data == other.data;}
    bool operator!=(const RowVector& other) const{ return data != other.data;}
    bool operator<(const RowVector& other) const{ return data < other.data;}
    bool operator<=(const RowVector& other) const{ return data <= other.data;}
    bool operator>(const RowVector& other) const{ return data > other.data;}
    bool operator>=(const RowVector& other) const{ return data >= other.data;}
    explicit operator vr() const{ return data;}
    explicit operator bool() const{ return !empty();}
    vr::iterator begin(){ return data.begin();}
    vr::iterator end(){ return data.end();}
    vr::const_iterator begin() const{ return data.begin();}
    vr::const_iterator end() const{ return data.end();}
    friend ostream& operator<<(ostream& os, const RowVector& obj){
        os << "[";
        for(auto it=obj.begin(); it+1!=obj.end(); it++) os << *it << " ";
        if(obj) os << obj[obj.size() - 1];
        os << "]";
        return os;
    }
    void print() const{
        for(auto v: data) cout << v << " ";
        cout << endl;
    }
    RowVector project(const RowVector& other) const{ return other * dot(other);}
    RowVector perpendicular(const RowVector& other) const{ return *this - project(other);}
    RowVector& perpendicular(const RowVector& other){ return *this -= project(other);}
    whole max_den() const{
        whole answer = 0;
        for(auto& r:*this) answer = max(answer, r.denominator);
        return answer;
    }
    rational norm() const{
        rational answer = 0;
        for(auto& r:*this) answer += r * r;
        return answer.under_root(2);
    }
    void normalise(){ *this /= norm();}
    RowVector& round_down(const whole& digits = 10){
        for(auto& r:*this) r.round_down(digits);
        return *this;
    }
};

class ColumnVector{
public:
    vr data;
    ColumnVector(){}
    ColumnVector(whole n, rational val = 0): data((ull)n, val){}
    ColumnVector(const vr& vec): data(vec){}
    // Copy constructor
    ColumnVector(const ColumnVector& other): data(other.data){}
    ColumnVector& operator=(const ColumnVector& other){
        if(this != &other) data = other.data;
        return *this;
    }

    // Add elements
    void push_back(const rational& x){ data.push_back(x);}
    void emplace_back(const rational& x){ data.emplace_back(x);}
    // Remove last element
    void pop_back(){ data.pop_back();}
    // Clear all
    void clear(){ data.clear();}
    bool empty() const{ return data.empty();}
    whole size() const{ return data.size();}

    // Element access
    rational& operator[](const int2& i){ 
        try{
            if(i >= size()) throw "ColVec::[]() index too high ";
            if(-i > size()) throw "ColVec::[]() index too low ";
            return data[i>=0 ?(ull)i:(ull)(i + size())];
        } catch(const string& str){
            cout << str << "i = " << i << endl;
            cout << "*this = " << *this;
        }
    }
    const rational& operator[](const int2& i) const{
        try{
            if(i >= size()) throw "ColVec::[] const() index too high ";
            if(-i > size()) throw "ColVec::[] const() index too low ";
            return data[i>=0 ?(ull)i:(ull)(i + size())];
        } catch(const string& str){
            cout << str << "i = " << i << endl;
            cout << "*this = " << *this;
        }
    }

    // Addition
    ColumnVector operator+(const ColumnVector& other) const{
        try{
            if(size() != other.size()) throw "ColVec::+() Size mismatch";
            ColumnVector res(size());
            for(whole i = 0; i < size(); ++i)
                res[i] = data[(ull)i] + other[i];
            return res;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    ColumnVector& operator+=(const ColumnVector& other){
        try{
            if(size() != other.size()) throw "ColVec::+=() Size mismatch";
            for(whole i = 0; i < size(); ++i)
                data[(ull)i] += other[i];
            return *this;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }

    // Subtraction
    ColumnVector operator-(const ColumnVector& other) const{
        try{
            if(size() != other.size()) throw "ColVec::-() Size mismatch";
            ColumnVector res(size());
            for(whole i = 0; i < size(); ++i)
                res[i] = data[(ull)i] - other[i];
            return res;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    ColumnVector& operator-=(const ColumnVector& other){
        try{
            if(size() != other.size()) throw "ColVec::-=() Size mismatch";
            for(whole i = 0; i < size(); ++i)
                data[(ull)i] -= other[i];
            return *this;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }

    // Scalar multiplication
    ColumnVector operator*(const rational& scalar) const{
        ColumnVector res(size());
        for(whole i = 0; i < size(); ++i) res[i] = data[(ull)i] * scalar;
        return res;
    }
    ColumnVector& operator*=(const rational& scalar){
        for(auto& element:*this) element *= scalar;
        return *this;
    }
    ColumnVector& operator/=(const rational& scalar){
        try{
            if(!scalar) throw "ColumnVector::/= () scalar = 0";
            return *this *= (rational)1/scalar;
        } catch(const string& str){
            cout << str << endl << "*this = " << *this;
        }
    }
    ColumnVector operator/(const rational& scalar){
        try{
            if(!scalar) throw "ColumnVector::/ () scalar = 0";
            return *this * (rational)1/scalar;
        } catch(const string& str){
            cout << str << endl << "*this = " << *this;
        }
    }
    rational dot(const RowVector& other) const{
        try{
            if(size() != other.size()) throw "Row_vector::dot() Size mismatch";
            rational dot = 0;
            for(whole i = 0; i < size(); ++i)
                dot += data[(ull)i] * other[(ull)i];
            return dot;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    Matrix operator*(const RowVector& other) const{
        Matrix answer;
        for(auto& r:*this) answer.push_back(other * r);
        return answer;
    }
    // Transpose: ColumnVector to RowVector
    RowVector T() const;

    bool operator==(const ColumnVector& other) const{ return data == other.data;}
    bool operator!=(const ColumnVector& other) const{ return data != other.data;}
    bool operator<(const ColumnVector& other) const{ return data < other.data;}
    bool operator<=(const ColumnVector& other) const{ return data <= other.data;}
    bool operator>(const ColumnVector& other) const{ return data > other.data;}
    bool operator>=(const ColumnVector& other) const{ return data >= other.data;}

    explicit operator vr() const{ return data;}
    explicit operator bool() const{ return !empty();}

    vr::iterator begin(){ return data.begin();}
    vr::iterator end(){ return data.end();}
    vr::const_iterator begin() const{ return data.begin();}
    vr::const_iterator end() const{ return data.end();}

    friend ostream& operator<<(ostream& os, const ColumnVector& obj){
        os << "[";
        for(auto it=obj.begin(); it+1!=obj.end(); it++) os << *it << endl << " ";
        if(obj) os << obj[obj.size() - 1];
        os << "]";
        return os;
    }
    void print() const{ for(auto v: data) cout << v << endl;}
    ColumnVector& round_down(const whole& digits = 10){
        for(auto& r:*this) r.round_down(digits);
        return *this;
    }
};

// Define cross-class methods now
rational RowVector::operator*(const ColumnVector& col) const{
    try{
        if(size() != col.size()) throw "Row_vector::*() Size mismatch";
        rational dot = 0;
        for(whole i = 0; i < size(); ++i)
            dot += data[(ull)i] * col[(ull)i];
        return dot;
    } catch(const string& str){
        cout << str << ", col = " << col;
        cout << endl << "*this = " << *this;
    }
}
ColumnVector RowVector::T() const{ return ColumnVector(data);}
RowVector ColumnVector::T() const{ return RowVector(data);}

class Matrix{
public:
    vRV data;
    Matrix(){}
    Matrix(const whole& r, const rational& val = 0, const whole& c = 0):
    data(vRV((ull)r, RowVector(c ? c: r, val))){
        if(val) for(whole i=0; i<r; i++) data[(ull)i][i] = val;
    }
    Matrix(const vvr& mat){ 
        if(*this) cout << "Warning 1" << endl;
        clear();
        for(const auto& row: mat) data.emplace_back(row);
    }
    Matrix(const vRV& rows): data(rows){}
    // Copy constructor
    Matrix(const Matrix& other): data(other.data){}
    Matrix& operator=(const Matrix& other){
        if(this != &other) data = other.data;
        return *this;
    }
    bool empty() const{ return data.empty();}
    // Add new row
    void push_back(const RowVector& row){
        try{
            if(!data.empty() && row.size() != data[0].size())
                throw "Matrix::push_back() Row size mismatch";
            data.push_back(row);
        } catch(const string& str){
            cout << str << ", row = " << row;
            cout << endl << "*this = " << *this;
        }
    }
    // Add new row using emplace (from vector)
    void emplace_back(const vr& row){
        try{
            if(!data.empty() && (whole)row.size() != data[0].size())
                throw "Matrix::emplace_back() Row size mismatch";
            data.emplace_back(row);
        } catch(const string& str){
            cout << str;
            cout << endl << "*this = " << *this;
        }
    }
    // Remove last row
    void pop_back(){ data.pop_back();}
    whole rows() const{ return data.size();}
    whole cols() const{ return rows() ? data[0].size(): 0;}
    void clear(){ data.clear();}
    RowVector& operator[](const int2& i){
        try{
            if(i >= rows()) throw "Matrix::[]() index too high ";
            if(-i > rows()) throw "Matrix::[]() index too low ";
            return data[i>=0 ? (ull)i: (ull)(i + rows())];
        } catch(const string& str){
            cout << str << "i = " << i << endl;
            cout << "*this = " << *this;
        }
    }
    const RowVector& operator[](const int2& i) const{
        try{
            if(i >= rows()) throw "Matrix::[] const() index too high ";
            if(-i > rows()) throw "Matrix::[] const() index too low ";
            return data[i>=0 ? (ull)i: (ull)(i + rows())];
        } catch(const string& str){
            cout << str << "i = " << i << endl;
            cout << "*this = " << *this;
        }
    }
    // Addition
    Matrix operator+(const Matrix& other) const{
        try{
            if(rows() != other.rows() || cols() != other.cols())
                throw "Matrix::+() Size mismatch";
            Matrix res;
            for(whole i = 0; i < rows(); ++i) res.push_back(data[(ull)i] + other[i]);
            return res;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    Matrix& operator+=(const Matrix& other){
        try{
            if(rows() != other.rows() || cols() != other.cols())
                throw "Matrix::+=() Size mismatch";
            for(whole i = 0; i < rows(); ++i) data[(ull)i] += other[i];
            return *this;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    // Subtraction
    Matrix operator-(const Matrix& other) const{
        try{
            if(rows() != other.rows() || cols() != other.cols())
                throw "Matrix::-() Size mismatch";
            Matrix res;
            for(whole i = 0; i < rows(); ++i) res.push_back(data[(ull)i] - other[i]);
            return res;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    Matrix& operator-=(const Matrix& other){
        try{
            if(rows() != other.rows() || cols() != other.cols())
                throw "Matrix::-=() Size mismatch";
            for(whole i = 0; i < rows(); ++i) data[(ull)i] -= other[i];
            return *this;
        } catch(const string& str){
            cout << str << ", other = " << other;
            cout << endl << "*this = " << *this;
        }
    }
    // Scalar multiplication
    Matrix operator*(const rational& scalar) const{
        Matrix res;
        for(auto& vr1:*this) res.push_back(vr1 * scalar);
        return res;
    }
    Matrix& operator*=(const rational& scalar){
        for(auto& vr1:*this) vr1 *= scalar;
        return *this;
    }
    Matrix& operator/=(const rational& scalar){
        try{
            if(!scalar) throw "Matrix::/= () scalar = 0";
            return *this *= (rational)1/scalar;
        } catch(const string& str){
            cout << str << endl << "*this = " << *this;
        }
    }
    Matrix operator/(const rational& scalar){
        try{
            if(!scalar) throw "Matrix::/ () scalar = 0";
            return *this * (rational)1/scalar;
        } catch(const string& str){
            cout << str << endl << "*this = " << *this;
        }
    }
    // Matrix multiplication
    Matrix operator*(const Matrix& B) const{
        try{
            if(cols() != B.rows()) throw "Matrix::* const() Size mismatch";
            Matrix res(rows(), B.cols(), 0);
            for(whole i = 0; i < rows(); ++i)
                for(whole j = 0; j < B.cols(); ++j)
                    for(whole k = 0; k < cols(); ++k)
                        res[i][j] += data[(ull)i][k] * B[k][j];
            return res;
        } catch(const string& str){
            cout << str << endl << "B = " << B;
            cout << endl << "*this = " << *this;
        }
    }
    Matrix& operator*=(const Matrix& B){ return *this = *this * B;}
    // Matrix * ColumnVector
    ColumnVector operator*(const ColumnVector& col) const{
        try{
            if(cols() != col.size()) throw "Matrix::* const() Size mismatch";
            ColumnVector res;
            for(auto& vr1:*this) res.push_back(vr1 * col);
            return res;
        } catch(const string& str){
            cout << str << endl << "col = " << col;
            cout << endl << "*this = " << *this;
        }
    }
    // Transpose
    Matrix T() const{
        whole r = rows(), c = cols();
        Matrix res(c, r);
        for(whole i = 0; i < r; ++i)
            for(whole j = 0; j < c; ++j)
                res[j][i] = data[(ull)i][j];
        return res;
    }
    bool operator==(const Matrix& other) const{ return data == other.data;}
    bool operator!=(const Matrix& other) const{ return data != other.data;}
    bool operator<(const Matrix& other) const{ return data < other.data;}
    bool operator<=(const Matrix& other) const{ return data <= other.data;}
    bool operator>(const Matrix& other) const{ return data > other.data;}
    bool operator>=(const Matrix& other) const{ return data >= other.data;}
    // Conversion
    explicit operator bool() const{ return !empty();}
    explicit operator vRV() const{ return data;}
    vRV::iterator begin(){ return data.begin();}
    vRV::iterator end(){ return data.end();}
    vRV::const_iterator begin() const{ return data.begin();}
    vRV::const_iterator end() const{ return data.end();}
    friend ostream& operator<<(ostream& os, const Matrix& obj){
        os << "[";
        for(auto it=obj.begin(); it+1!=obj.end(); it++) os << *it << endl << " ";
        if(obj) os << obj[obj.rows() - 1];
        os << "]";
        return os;
    }
    Matrix& Gram_Schmidt(){
        for(whole i=1; i<rows(); i++){
            for(whole j=i; j<rows(); j++) data[(ull)j].perpendicular(data[(ull)i - 1]);
        }
        return *this;
    }
    Matrix& normalise(){
        for(auto& vr1:*this) vr1.normalise();
        return *this;
    }
    rational norm() const{
        rational answer = 0;
        for(auto& vr1:*this) for(auto& r:vr1) answer += r*r;
        return answer.under_root(2);
    }
    void gaussian_elimination(bool reduced = false){
        whole m = rows(), n = cols();
        whole row = 0, col = 0;
        while(row < m && col < n) {
            // Find pivot in current column
            whole pivot = row;
            for(whole i = row + 1; i < m; ++i)
                if(data[(ull)i][col].abs() > data[(ull)pivot][col].abs()) pivot = i;
            if(!data[(ull)pivot][col]) {
                ++col;
                continue;
            }
            swap(data[(ull)row], data[(ull)pivot]);
            // Normalize pivot row
            rational inv = data[(ull)row][col];
            for(whole j = col; j < n; ++j)
                data[(ull)row][j] /= inv;
            // Eliminate below and above(if reduced)
            for(whole i = 0; i < m; ++i) {
                if(i != row && (!reduced ? i > row : true)) {
                    rational factor = data[(ull)i][col];
                    for(whole j = col; j < n; ++j)
                        data[(ull)i][j] = data[(ull)i][j] - factor * data[(ull)row][j];
                }
            }
            ++row;
            ++col;
        }
    }
    rational determinant() const{
        try{
            if(rows() != cols()) 
                throw "Determinant is only defined for square matrices.";
            whole n = rows();
            Matrix temp(*this); // Copy the matrix
            rational det = 1.0;
            whole swapCount = 0;
            for(whole i = 0; i < n; ++i){
                // Partial pivoting
                whole pivot = i;
                for(whole j = i + 1; j < n; ++j){
                    if(temp[j][i].abs() > temp[pivot][i].abs()) pivot = j;
                }
                if(!temp[pivot][i]) return 0; // singular matrix
                if(pivot != i){
                    swap(temp[i], temp[pivot]);
                    ++swapCount;
                }
                det *= temp[i][i];
                // Eliminate below
                for(whole j = i + 1; j < n; ++j){
                    rational factor = temp[j][i] / temp[i][i];
                    for(whole k = i; k < n; ++k) temp[j][k] -= factor * temp[i][k];
                }
            }
            // Adjust sign for number of row swaps
            return (swapCount % 2 == 0 ? det : -det);
        } catch(const string& str){ cout << str << endl << "*this = " << *this;}
    }
    Matrix& round_down(const whole& digits = 10){
        for(auto& r:*this) r.round_down(digits);
        return *this;
    }
    pMvr eigenv(const rational& precision = 1e-10) const{
        try{
            if(rows() != cols()) 
                throw "Determinant is only defined for square matrices.";
            Matrix prev(rows(), 1);
            Matrix New = (prev * *this).Gram_Schmidt().normalise();
            bool counter = true;
            while((New - prev).norm() > precision){
                if(counter) New = (prev * *this).Gram_Schmidt().normalise().round_down();
                else prev = (New * *this).Gram_Schmidt().normalise().round_down();
                counter = !counter;
            }
            prev = New;
            New = prev * *this;
            vr eigenvalues;
            for(whole i=0; i<rows(); i++) eigenvalues.push_back(New[i][0] / prev[i][0]);
            return {prev, eigenvalues};

        } catch(const string& str){ cout << str << endl << "*this = " << *this;}
    }
    // // RowVector * Matrix
    // RowVector operator*(const RowVector& row) const{
    //     if(rows() != row.size()) throw runtime_error("Size mismatch");
    //     RowVector res(cols());
    //     for(whole j = 0; j < cols(); ++j)
    //         for(whole i = 0; i < rows(); ++i)
    //             res[j] += row[i] * data[(ull)i][j];
    //     return res;
    // }
    // // Iterators
    // class iterator{
    //     Matrix* mat;
    //     int row, col;
    // public:
    //     iterator(Matrix* m, int r, int c): mat(m), row(r), col(c) {}
    //     double& operator*() { return(*mat)[row][col]; }
    //     iterator& operator++() {
    //         if (++col >= mat->cols()) { col = 0; ++row; }
    //         return *this;
    //     }
    //     bool operator!=(const iterator& other) const {
    //         return row != other.row || col != other.col;
    //     }
    // };
    // class const_iterator {
    //     const Matrix* mat;
    //     int row, col;
    // public:
    //     const_iterator(const Matrix* m, int r, int c): mat(m), row(r), col(c) {}
    //     const double& operator*() const { return (*mat)[row][col]; }
    //     const_iterator& operator++() {
    //         if (++col >= mat->cols()) { col = 0; ++row; }
    //         return *this;
    //     }
    //     bool operator!=(const const_iterator& other) const {
    //         return row != other.row || col != other.col;
    //     }
    // };
    // iterator begin() { return iterator(this, 0, 0); }
    // iterator end()   { return iterator(this, rows(), 0); }
    // const_iterator begin() const { return const_iterator(this, 0, 0); }
    // const_iterator end()   const { return const_iterator(this, rows(), 0); }
    // void print() const {
    //     for (const auto& row: data) row.print();
    // }
};

// // ---------------- MATRIX CLASS ----------------
// class Matrix{
// public:
//     vvr data;
//     Matrix(){}
//     Matrix(whole r, whole c, rational val = 0): data((ull)r, vr((ull)c, val)){}
//     Matrix(const vector<vr>& mat): data(mat){}
//     whole rows() const{ return data.size(); }
//     whole cols() const{ return data.empty() ? 0: data[0].size(); }
//     vr& operator[](const int2& i){
//         try{
//             if(i >= rows()) throw "Matrix::[]() index too high ";
//             if(-i > rows()) throw "Matrix::[]() index too low ";
//             return data[i>=0 ? (ull)i: (ull)(i + rows())];
//         } catch(const string& str){
//             cout << str << "i = " << i << endl;
//             cout << "obj = " << *this;
//         }
//     }
//     const vr& operator[](const int2& i) const{
//         try{
//             if(i >= rows()) throw "Matrix::[] const() index too high ";
//             if(-i > rows()) throw "Matrix::[] const() index too low ";
//             return data[i>=0 ? (ull)i: (ull)(i + rows())];
//         } catch(const string& str){
//             cout << str << "i = " << i << endl;
//             cout << "obj = " << *this;
//         }
//     }
//     // Addition
//     Matrix operator+(const Matrix& other) const{
//         if (rows() != other.rows() || cols() != other.cols())
//             throw runtime_error("Size mismatch");
//         Matrix res((ull)rows(), cols());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[(ull)i][(ull)j] = data[(ull)i][(ull)j] + other[(ull)i][(ull)j];
//         return res;
//     }
//     // Subtraction
//     Matrix operator-(const Matrix& other) const{
//         if (rows() != other.rows() || cols() != other.cols())
//             throw runtime_error("Size mismatch");
//         Matrix res(rows(), cols());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[i][(ull)j] = data[(ull)i][(ull)j] - other[i][(ull)j];
//         return res;
//     }
//     // Scalar multiplication
//     Matrix operator*(rational scalar) const{
//         Matrix res(rows(), cols());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[i][(ull)j] = data[(ull)i][(ull)j] * scalar;
//         return res;
//     }
//     // Matrix multiplication
//     Matrix operator*(const Matrix& B) const{
//         whole m = rows(), n = cols(), p = B.cols();
//         if (n != B.rows()) throw runtime_error("Size mismatch");
//         Matrix res(m, p);
//         for (whole i = 0; i < m; ++i)
//             for (whole j = 0; j < p; ++j)
//                 for (whole k = 0; k < n; ++k)
//                     res[i][(ull)j] += data[(ull)i][(ull)k] * B[k][(ull)j];
//         return res;
//     }
//     // Matrix * ColumnVector
//     ColumnVector operator*(const ColumnVector& col) const{
//         if (cols() != col.size()) throw runtime_error("Size mismatch");
//         ColumnVector res(rows());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[i] += data[(ull)i][(ull)j] * col[j];
//         return res;
//     }
//     // RowVector * Matrix
//     RowVector operator*(const RowVector& row) const{
//         if (rows() != row.size()) throw runtime_error("Size mismatch");
//         RowVector res(cols());
//         for (whole j = 0; j < cols(); ++j)
//             for (whole i = 0; i < rows(); ++i)
//                 res[j] += row[i] * data[(ull)i][(ull)j];
//         return res;
//     }
//     // Transpose
//     Matrix T() const{
//         Matrix res(cols(), rows());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[j][(ull)i] = data[(ull)i][(ull)j];
//         return res;
//     }
//     explicit operator vvr() const{ return data;}
//     explicit operator bool() const{ return (bool)rows() && (bool)cols();}
//     void print() const{
//         for (const auto& row: data){
//             for (auto val: row) cout << val << " ";
//             cout << endl;
//         }
//     }
//     vvr::iterator begin(){ return data.begin();}
//     vvr::iterator end(){ return data.end();}
//     vvr::const_iterator begin() const{ return data.begin();}
//     vvr::const_iterator end() const{ return data.end();}
//     friend ostream& operator<<(ostream& os, const Matrix& obj){
//         os << "[";
//         for(auto it = obj.begin(); it != obj.end(); ++it) {
//             os << "[";
//             for (auto jt = it->begin(); jt != it->end(); ++jt) {
//                 os << *jt;
//                 if (jt + 1 != it->end()) os << " ";
//             }
//             os << "]";
//             if (it + 1 != obj.end()) os << endl;
//         }
//         os << "]";
//         return os;
//     }
// };

