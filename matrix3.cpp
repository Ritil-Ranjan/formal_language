// LIST OF WARNINGS:-

// 1. (Matrix) constructor used when matrix was already filled 

// #include "unbounded.h"
#include <bits/stdc++.h>
#define rational double
#define whole unsigned int
#define int2 size_t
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

class RowVector: public vr{
public:
    using vr::vector;
    rational& operator[](const int2& i){
        try{
            if(i >= size()) throw invalid_argument("RowVec::[]() index too high ");
            if(-i > size()) throw invalid_argument("RowVec::[]() index too low ");
            return (*this)[i>=0 ? i: i + size()];
        } catch(const exception& e){
            cout << e.what() << "i = " << i << endl;
            cout << "*this = " << *this;
            abort();
        }
    }
    const rational& operator[](const int2& i) const{
        try{
            if(i >= size()) throw invalid_argument("RowVec::[] const() index too high ");
            if(-i > size()) throw invalid_argument("RowVec::[] const() index too low ");
            return (*this)[i>=0 ? i: (i + size())];
        } catch(const exception& e){
            cout << e.what() << "i = " << i << endl;
            cout << "*this = " << *this;
            abort();
        }
    }
    RowVector(const vr& vec): vr(vec){}
    RowVector(const ColumnVector& other): vr(static_cast<const vr&>(other)){}

    bool operator==(const RowVector& rhs) const{ return static_cast<const vr&>(*this) == static_cast<const vr&>(rhs);}
    bool operator!=(const RowVector& rhs) const{ return static_cast<const vr&>(*this) != static_cast<const vr&>(rhs);}
    bool operator<(const RowVector& rhs) const{ return static_cast<const vr&>(*this) < static_cast<const vr&>(rhs);}
    bool operator>(const RowVector& rhs) const{ return static_cast<const vr&>(*this) > static_cast<const vr&>(rhs);}
    bool operator<=(const RowVector& rhs) const{ return static_cast<const vr&>(*this) <= static_cast<const vr&>(rhs);}
    bool operator>=(const RowVector& rhs) const{ return static_cast<const vr&>(*this) >= static_cast<const vr&>(rhs);}
    // Addition
    RowVector operator+(const RowVector& other) const{
        try{
            if(size() != other.size()) throw invalid_argument("RowVec::+() Size mismatch");
            RowVector answer;
            auto it_this = begin();
            auto it_other = other.begin();
            while(it_this != end()){
                answer.emplace_back(*it_this + *it_other);
                ++it_this;
                ++it_other;
            }
            return answer;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    RowVector& operator+=(const RowVector& other){
        try{
            if(size() != other.size()) throw invalid_argument("RowVec::+=() Size mismatch");
            auto it_this = begin();
            auto it_other = other.begin();
            while(it_this != end()){
                *it_this += *it_other;
                ++it_this;
                ++it_other;
            }
            return *this;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    // Subtraction
    RowVector operator-(const RowVector& other) const{
        try{
            if(size() != other.size()) throw invalid_argument("RowVec::-() Size mismatch");
            RowVector answer;
            auto it_this = begin();
            auto it_other = other.begin();
            while(it_this != end()){
                answer.emplace_back(*it_this - *it_other);
                ++it_this;
                ++it_other;
            }
            return answer;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    RowVector& operator-=(const RowVector& other){
        try{
            if(size() != other.size()) throw invalid_argument("RowVec::-=() Size mismatch");
            auto it_this = begin();
            auto it_other = other.begin();
            while(it_this != end()){
                *it_this -= *it_other;
                ++it_this;
                ++it_other;
            }
            return *this;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    // Scalar multiplication
    RowVector& operator*=(const rational& scalar){
        for(auto& element:*this) element *= scalar;
        return *this;
    }
    RowVector operator*(const rational& scalar) const{
        RowVector res;
        for(auto it_this=begin(); it_this!=end(); ++it_this) res.emplace_back(*it_this * scalar);
        return res;
    }
    RowVector& operator/=(const rational& scalar){
        try{
            if(!scalar) throw invalid_argument("RowVector::/= () scalar = 0");
            return *this *= 1/scalar;
        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    RowVector operator/(const rational& scalar) const{
        try{
            if(!scalar) throw invalid_argument("RowVector::/ () scalar = 0");
            return *this * 1/scalar;
        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    // Dot product with ColumnVector
    rational operator*(const ColumnVector& col) const;
    rational dot(const RowVector& other) const{
        try{
            if(size() != other.size()) throw invalid_argument("Row_vector::dot() Size mismatch");
            rational answer = 0;
            auto it_other = other.begin();
            for(auto it_this=begin(); it_this!=end(); ++it_this){
                answer += *it_this * *it_other;
                ++it_other;
            }
            return answer;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    // Transpose: RowVector to ColumnVector
    ColumnVector T() const{ return *this;}
    RowVector operator*(const Matrix& other) const{// TBD
        try{
            if(size() != other.size()) throw invalid_argument("RowVector::* const() size mismatch");
            RowVector answer(size());
            for(whole i=0; i<size(); i++){
                for(auto& col1:other) answer[i] += *this * other.col(i);
            }
            return answer;
        } catch(const exception& e){
            cout << e.what() << "*this = " << *this;
            cout << endl << "other = " << other;
            abort();
        }
    }
    RowVector& operator*=(const Matrix& other){ return *this = *this * other;}
    explicit operator vr() const{ return static_cast<const vr&>(*this);}
    explicit operator ColumnVector() const{ return ColumnVector(*this);}
    explicit operator bool() const{ return !empty();}
    friend ostream& operator<<(ostream& os, const RowVector& obj){
        os << "[";
        if(obj){
            for(auto it=obj.begin(); it!=obj.end()-1; ++it) os << *it << " ";
            os << obj.back();
        }
        os << "]";
        return os;
    }
    void print() const{
        for(auto v: *this) cout << v << " ";
        cout << endl;
    }

    rational norm() const{
        rational answer = 0;
        for(auto& r:*this) answer += r * r;
        return pow(answer, 0.5);
    }
    void normalise(){ *this /= norm();}
    RowVector unit() const{ return *this / norm();}
    rational project(const RowVector& other) const{ return dot(other) / (norm() * other.norm());}
    RowVector component(const RowVector& other) const{ return other * project(other);}
    RowVector perpendicular(const RowVector& other) const{ return *this - component(other);}
    RowVector& perpendicular(const RowVector& other){ return *this -= component(other);}
    // whole max_den() const{
    //     whole answer = 0;
    //     for(auto& r:*this) answer = max(answer, r.denominator);
    //     return answer;
    // }
    // RowVector& round_down(const whole& digits = 10){
    //     for(auto& r:*this) r.round_down(digits);
    //     return *this;
    // }
};

class ColumnVector: public RowVector{
public:
    using RowVector::RowVector;
    // ColumnVector(const vr& vec): RowVector(vec){}// Do I need this line
    ColumnVector(const RowVector& rv): RowVector(rv){}
    // Copy constructor
    bool operator==(const RowVector& rhs) const{ return static_cast<const vr&>(*this) == rhs;}
    bool operator!=(const RowVector& rhs) const{ return static_cast<const vr&>(*this) != rhs;}
    bool operator<(const RowVector& rhs) const{ return static_cast<const vr&>(*this) < rhs;}
    bool operator>(const RowVector& rhs) const{ return static_cast<const vr&>(*this) > rhs;}
    bool operator<=(const RowVector& rhs) const{ return static_cast<const vr&>(*this) <= rhs;}
    bool operator>=(const RowVector& rhs) const{ return static_cast<const vr&>(*this) >= rhs;}

    // Addition
    ColumnVector operator+(const ColumnVector& other) const{ 
        return static_cast<const RowVector&>(*this) + static_cast<const RowVector&>(other);
    }
    ColumnVector& operator+=(const ColumnVector& other){
        static_cast<RowVector&>(*this) += static_cast<const RowVector&>(other);
        return *this;
    }

    // Subtraction
    ColumnVector operator-(const ColumnVector& other) const{ 
        return static_cast<const RowVector&>(*this) - static_cast<const RowVector&>(other);
    }
    ColumnVector& operator-=(const ColumnVector& other){
        static_cast<RowVector&>(*this) -= static_cast<const RowVector&>(other);
        return *this;
    }
    // ColumnVector operator-(const ColumnVector& other) const{
    //     try{
    //         if(size() != other.size()) throw invalid_argument("ColVec::-() Size mismatch");
    //         ColumnVector res(size());
    //         for(whole i = 0; i < size(); ++i)
    //             res[i] = data[i] - other[i];
    //         return res;
    //     } catch(const exception& e){
    //         cout << e.what() << ", other = " << other;
    //         cout << endl << "*this = " << *this;
    //         abort();
    //     }
    // }
    // ColumnVector& operator-=(const ColumnVector& other){
    //     try{
    //         if(size() != other.size()) throw invalid_argument("ColVec::-=() Size mismatch");
    //         for(whole i = 0; i < size(); ++i)
    //             data[i] -= other[i];
    //         return *this;
    //     } catch(const exception& e){
    //         cout << e.what() << ", other = " << other;
    //         cout << endl << "*this = " << *this;
    //         abort();
    //     }
    // }

    // Scalar multiplication
    ColumnVector operator*(const rational& scalar) const{
        ColumnVector res(size());
        for(whole i = 0; i < size(); ++i) res[i] = (*this)[i] * scalar;
        return res;
    }
    ColumnVector& operator*=(const rational& scalar){
        for(auto& element:*this) element *= scalar;
        return *this;
    }
    ColumnVector& operator/=(const rational& scalar){
        try{
            if(!scalar) throw invalid_argument("ColumnVector::/= () scalar = 0");
            return *this *= (rational)1/scalar;
        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    ColumnVector operator/(const rational& scalar){
        try{
            if(!scalar) throw invalid_argument("ColumnVector::/ () scalar = 0");
            return *this * (rational)1/scalar;
        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    rational dot(const ColumnVector& other) const{
        try{
            if(size() != other.size()) throw invalid_argument("Row_vector::dot() Size mismatch");
            rational dot = 0;
            for(whole i = 0; i < size(); ++i) dot += (*this)[i] * other[i];
            return dot;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    Matrix operator*(const RowVector& other) const{
        Matrix answer;
        for(auto& r:*this) answer.emplace_back(other * r);
        return answer;
    }
    // Transpose: ColumnVector to RowVector
    RowVector T() const{ return *this;}

    explicit operator vr() const{ return static_cast<const vr&>(*this);}
    explicit operator bool() const{ return !empty();}
    explicit operator RowVector() const{ return static_cast<const RowVector&>(*this);}

    friend ostream& operator<<(ostream& os, const ColumnVector& obj){
        os << "[";
        if(obj){
            for(auto it=obj.begin(); it+1!=obj.end(); ++it) os << *it << endl << " ";
            os << obj.back();
        }
        os << "]";
        return os;
    }
    void print() const{ for(auto& v:*this) cout << v << endl;}
    // ColumnVector& round_down(const whole& digits = 10){
    //     for(auto& r:*this) r.round_down(digits);
    //     return *this;
    // }
};

// Define cross-class methods now
rational RowVector::operator*(const ColumnVector& col) const{
    try{
        if(size() != col.size()) throw invalid_argument("Row_vector::*() Size mismatch");
        rational dot = 0;
        for(whole i = 0; i < size(); ++i) dot += (*this)[i] * col[i];
        return dot;
    } catch(const exception& e){
        cout << e.what() << ", col = " << col;
        cout << endl << "*this = " << *this;
        abort();
    }
}
// ColumnVector RowVector::T() const{ return ColumnVector(data);}
// RowVector ColumnVector::T() const{ return RowVector(data);}

class Matrix: public vRV{
public:
    using vRV::vector;
    Matrix(const whole& r, const whole& c, const rational& val): vRV(r, RowVector(c, val))
    { if(val) for(whole i=0; i<r && i<c; i++) (*this)[i][i] = val;}
    Matrix(const vvr& mat){ for(const auto& row: mat) emplace_back(row);}
    Matrix(const vRV& rows): vRV(rows){}
    size_t size2() const{ return empty() ? 0 : (*this)[0].size();}
    // Add new row
    void push_back(const RowVector& row){
        try{
            if(!empty() && size2() != row.size())
                throw invalid_argument("Matrix::push_back() Row size mismatch");
            push_back(row);
        } catch(const exception& e){
            cout << e.what() << ", row = " << row;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    // Add new row using emplace (from vector)
    void emplace_back(const vr& row){
        try{
            if(!empty() && row.size() != size2())
                throw invalid_argument("Matrix::emplace_back() Row size mismatch");
            emplace_back(row);
        } catch(const exception& e){
            cout << e.what();
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    
    // Addition
    Matrix operator+(const Matrix& other) const{
        try{
            if(size() != other.size() || size2() != other.size2())
                throw invalid_argument("Matrix::+() Size mismatch");
            Matrix res(size(), size2(), 0);
            for(whole i=0; i<size(); ++i) res[i] = (*this)[i] + other[i];
            return res;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    Matrix& operator+=(const Matrix& other){
        try{
            if(size() != other.size() || size2() != other.size2())
                throw invalid_argument("Matrix::+=() Size mismatch");
            for(whole i = 0; i < size(); ++i) (*this)[i] += other[i];
            return *this;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    // Subtraction
    Matrix operator-(const Matrix& other) const{
        try{
            if(size() != other.size() || size2() != other.size2())
                throw invalid_argument("Matrix::-() Size mismatch");
            Matrix res(size(), size2(), 0);
            for(whole i=0; i<size(); ++i) res[i] = (*this)[i] - other[i];
            return res;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    Matrix& operator-=(const Matrix& other){
        try{
            if(size() != other.size() || size2() != other.size2())
                throw invalid_argument("Matrix::-=() Size mismatch");
            for(whole i = 0; i < size(); ++i) (*this)[i] -= other[i];
            return *this;
        } catch(const exception& e){
            cout << e.what() << ", other = " << other;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    // Scalar multiplication
    Matrix operator*(const rational& scalar) const{
        Matrix res;
        for(auto& vr1:*this) res.emplace_back(vr1 * scalar);
        return res;
    }
    Matrix& operator*=(const rational& scalar){
        for(auto& vr1:*this) vr1 *= scalar;
        return *this;
    }
    Matrix& operator/=(const rational& scalar){
        try{
            if(!scalar) throw invalid_argument("Matrix::/= () scalar = 0");
            return *this *= (rational)1/scalar;
        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    Matrix operator/(const rational& scalar){
        try{
            if(!scalar) throw invalid_argument("Matrix::/ () scalar = 0");
            return *this * (rational)1/scalar;
        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    // Matrix multiplication
    Matrix operator*(const Matrix& B) const{
        try{
            if(size2() != B.size()) throw invalid_argument("Matrix::* const() Size mismatch");
            Matrix res(size(), B.size2(), 0);
            for(whole i = 0; i < size(); ++i)
                for(whole j = 0; j < B.size2(); ++j)
                    for(whole k = 0; k < size2(); ++k)
                        res[i][j] += (*this)[i][k] * B[k][j];
            return res;
        } catch(const exception& e){
            cout << e.what() << endl << "B = " << B;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    Matrix& operator*=(const Matrix& B){ return *this = *this * B;}
    // Matrix * ColumnVector
    ColumnVector operator*(const ColumnVector& col) const{
        try{
            if(size2() != col.size()) throw invalid_argument("Matrix::* const() Size mismatch");
            ColumnVector res;
            for(auto& vr1:*this) res.emplace_back(vr1 * col);
            return res;
        } catch(const exception& e){
            cout << e.what() << endl << "col = " << col;
            cout << endl << "*this = " << *this;
            abort();
        }
    }
    // Transpose
    Matrix T() const{
        whole r = size(), c = size2();
        Matrix res(c, r, 0);
        for(whole i = 0; i < r; ++i)
            for(whole j = 0; j < c; ++j)
                res[j][i] = (*this)[i][j];
        return res;
    }
    bool operator==(const Matrix& other) const{ return static_cast<const vRV&>(*this) == other;}
    bool operator!=(const Matrix& other) const{ return static_cast<const vRV&>(*this) != other;}
    bool operator<(const Matrix& other) const{ return static_cast<const vRV&>(*this) < other;}
    bool operator<=(const Matrix& other) const{ return static_cast<const vRV&>(*this) <= other;}
    bool operator>(const Matrix& other) const{ return static_cast<const vRV&>(*this) > other;}
    bool operator>=(const Matrix& other) const{ return static_cast<const vRV&>(*this) >= other;}
    // Conversion
    explicit operator bool() const{ return !empty();}
    explicit operator vRV() const{ return static_cast<const vRV&>(*this);}
    
    friend ostream& operator<<(ostream& os, const Matrix& obj){
        os << "[";
        if(obj){ 
            for(auto it=obj.begin(); it+1!=obj.end(); it++) os << *it << endl << " ";
            os << obj.back();
        }
        os << "]";
        return os;
    }
    ColumnVector col(const size_t& j) const{
        whole n = size();
        ColumnVector answer;
        for(whole i=0; i<n; ++i) answer.push_back((*this)[i][j]);
        return answer;
    }
    
    Matrix& Gram_Schmidt(){
        for(whole i=1; i<rows(); i++){
            for(whole j=i; j<rows(); j++) data[j].perpendicular(data[i - 1]);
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
                if(data[i][col].abs() > data[pivot][col].abs()) pivot = i;
            if(!data[pivot][col]) {
                ++col;
                continue;
            }
            swap(data[row], data[pivot]);
            // Normalize pivot row
            rational inv = data[row][col];
            for(whole j = col; j < n; ++j)
                data[row][j] /= inv;
            // Eliminate below and above(if reduced)
            for(whole i = 0; i < m; ++i) {
                if(i != row && (!reduced ? i > row : true)) {
                    rational factor = data[i][col];
                    for(whole j = col; j < n; ++j)
                        data[i][j] = data[i][j] - factor * data[row][j];
                }
            }
            ++row;
            ++col;
        }
    }
    rational determinant() const{
        try{
            if(rows() != cols()) 
                throw invalid_argument("Determinant is only defined for square matrices.");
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
        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    Matrix& round_down(const whole& digits = 10){
        for(auto& r:*this) r.round_down(digits);
        return *this;
    }
    pMvr eigenv(const rational& precision = 1e-10) const{
        try{
            if(rows() != cols()) 
                throw invalid_argument("Determinant is only defined for square matrices.");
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

        } catch(const exception& e){
            cout << e.what() << endl << "*this = " << *this;
            abort();
        }
    }
    // // RowVector * Matrix
    // RowVector operator*(const RowVector& row) const{
    //     if(rows() != row.size()) throw runtime_error("Size mismatch");
    //     RowVector res(cols());
    //     for(whole j = 0; j < cols(); ++j)
    //         for(whole i = 0; i < rows(); ++i)
    //             res[j] += row[i] * data[i][j];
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
//     Matrix(whole r, whole c, rational val = 0): data(r, vr(c, val)){}
//     Matrix(const vector<vr>& mat): data(mat){}
//     whole rows() const{ return data.size(); }
//     whole cols() const{ return data.empty() ? 0: data[0].size(); }
//     vr& operator[](const int2& i){
//         try{
//             if(i >= rows()) throw invalid_argument("Matrix::[]() index too high ");
//             if(-i > rows()) throw invalid_argument("Matrix::[]() index too low ");
//             return data[i>=0 ? i: (i + rows())];
//         } catch(const exception& e){
//             cout << e.what() << "i = " << i << endl;
//             cout << "obj = " << *this;
//         }
//     }
//     const vr& operator[](const int2& i) const{
//         try{
//             if(i >= rows()) throw invalid_argument("Matrix::[] const() index too high ");
//             if(-i > rows()) throw invalid_argument("Matrix::[] const() index too low ");
//             return data[i>=0 ? i: (i + rows())];
//         } catch(const exception& e){
//             cout << e.what() << "i = " << i << endl;
//             cout << "obj = " << *this;
//         }
//     }
//     // Addition
//     Matrix operator+(const Matrix& other) const{
//         if (rows() != other.rows() || cols() != other.cols())
//             throw runtime_error("Size mismatch");
//         Matrix res(rows(), cols());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[i][j] = data[i][j] + other[i][j];
//         return res;
//     }
//     // Subtraction
//     Matrix operator-(const Matrix& other) const{
//         if (rows() != other.rows() || cols() != other.cols())
//             throw runtime_error("Size mismatch");
//         Matrix res(rows(), cols());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[i][j] = data[i][j] - other[i][j];
//         return res;
//     }
//     // Scalar multiplication
//     Matrix operator*(rational scalar) const{
//         Matrix res(rows(), cols());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[i][j] = data[i][j] * scalar;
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
//                     res[i][j] += data[i][k] * B[k][j];
//         return res;
//     }
//     // Matrix * ColumnVector
//     ColumnVector operator*(const ColumnVector& col) const{
//         if (cols() != col.size()) throw runtime_error("Size mismatch");
//         ColumnVector res(rows());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[i] += data[i][j] * col[j];
//         return res;
//     }
//     // RowVector * Matrix
//     RowVector operator*(const RowVector& row) const{
//         if (rows() != row.size()) throw runtime_error("Size mismatch");
//         RowVector res(cols());
//         for (whole j = 0; j < cols(); ++j)
//             for (whole i = 0; i < rows(); ++i)
//                 res[j] += row[i] * data[i][j];
//         return res;
//     }
//     // Transpose
//     Matrix T() const{
//         Matrix res(cols(), rows());
//         for (whole i = 0; i < rows(); ++i)
//             for (whole j = 0; j < cols(); ++j)
//                 res[j][i] = data[i][j];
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

