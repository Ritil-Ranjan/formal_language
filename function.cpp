#include "sq_matrix.cpp"
#include "pair.cpp"
#include "map.cpp"
#include "short_forms.cpp"
#include "set_operations.cpp"
#define sstr set <string>
sstr binary_operations;
sstr unary_operations;

class substr {
    public:
    substr* parent;
    substr* first;
    substr* second;
    string operation;
    string value;

    substr(){
        parent = nullptr;
        first = nullptr;
        second = nullptr;
        operation = "0";
        value = "";
    }    
};

substr* tokenise_string(substr* str1){
    // for(int i=0; i<str->length(); i++){
    //     char c = (*str)[i];
    //     if(c == '('){
    //         substr* f1 = new substr();
    //         continue;
    //     }
    //     if(c == ' ') continue;

    // }
    string str = str1->value;
}

class func{
    public:
    func* parent;
    func* first;
    func* second;
    string operation;
    double value;
    func(){
        parent = nullptr;
        first = nullptr;
        second = nullptr;
        operation = "0";
        value = 0;
    }
    func(func* f1){
        parent = f1->parent;
        first = f1->first;
        second = f1->second;
        operation = f1->operation;
        value = f1->value;
    }
    void initialise(func* s1 = nullptr, string o1 = "0", func* f1 = nullptr, func* p1 = nullptr, double v1 = 0){
        this->first = f1;
        this->operation = o1;
        this->value = v1;
        this->second = s1;
        this->parent = p1;
    }
    friend ostream& operator<<(ostream& os, const func& f1) {
        if(f1.operation == "0" || f1.operation == "x"){
            os << f1.value << " ";
            return os;
        }
        os << "(" << f1.first << f1.operation << " " << f1.second << ") ";
        return os;
    }

    double evaluate(double x){
        if(this->operation == "0") return this->value;
        if(this->operation == "x") return x;

        double r2 = this->second->evaluate(x);
        if(this->operation == "log") return log(this->value);
        if(this->operation == "sin") return sin(this->value);
        if(this->operation == "cos") return cos(this->value);
        if(this->operation == "tan") return tan(this->value);
        if(this->operation == "asin") return asin(this->value);
        if(this->operation == "acos") return acos(this->value);
        if(this->operation == "atan") return atan(this->value);
        if(this->operation == "sinh") return sinh(this->value);
        if(this->operation == "cosh") return cosh(this->value);
        if(this->operation == "tanh") return tanh(this->value);

        double r1 = this->first->evaluate(x);
        if(this->operation == "+") return r1 + r2;
        if(this->operation == "-") return r1 - r2;
        if(this->operation == "*") return r1 * r2;
        if(this->operation == "/") return r1 / r2;
        if(this->operation == "^") return pow(r1, r2);
    }

    func* derivative(){
        func* result = new func();
        if(this->operation == "0") return result;
        if(this->operation == "x"){
            result->value = 0;
            return result;
        }

        func* f1 = new func(this->second); // y
        func* f2 = f1->derivative(); // y'
        if(this->operation == "log"){
            f2->parent = result; // result = f2 / f1 = y' / y
            f1->parent = result;
            result->initialise(f1, "/", f2);
            return result;
        }
        if(this->operation == "sin"){
            func* f3 = new func(); // f3 = cos(f1) = cos(y)
            f1->parent = f3;
            f3->initialise(f1, "cos", nullptr, result);
            f2->parent = result;
            result->initialise(f2, "*", f3);
            return result; // result = f3 * f2 = cos(y) * y'
        }
        if(this->operation == "cos"){
            func* f3 = new func(); // f3 = sin(f1) = sin(y)
            func* f4 = new func(); // f4 = -1
            func* f5 = new func(); // f5 = f4 * f3 = -sin(y)
            f3->initialise(f1, "sin", nullptr, f5);
            f1->parent = f3;
            f4->initialise(nullptr, "0", nullptr, f5, -1);
            f5->initialise(f3, "*", f4, result);
            result->initialise(f2, "*", f5);
            f2->parent = result;
            return result; // result = f5 * f2 = -sin(y) * y'
        }
        if(this->operation == "tan"){
            func* f3 = new func(); // f3 = sec(f1) = sec(y)
            func* f5 = new func(); // f5 = 2
            func* f4 = new func(); // f4 = f3 ^ f5 = sec(y)^2
            f1->parent = f3;
            f2->parent = result;
            f3->initialise(f2, "sec", nullptr, f4);
            f5->initialise(nullptr, "0", nullptr, f4, 2);
            f4->initialise(f5, "^", f3, result);
            result->initialise(f2, "*", f4);
            return result; // result = f4 * f2 = sec(y)^2 * y'
        }
        if(this->operation == "asin"){
            func* f3 = new func(); // f3 = 2
            func* f4 = new func(); // f4 = f1 ^ f3 = y^2
            func* f5 = new func(); // f5 = 1
            func* f6 = new func(); // f6 = f5 - f4 = 1 - y^2
            func* f7 = new func(); // f7 = -1
            func* f8 = new func(); // f8 = f7 / f2 = -1/2
            func* f9 = new func(); // f9 = f6 ^ f8 = (1 - y^2)^(-1/2)
            f1->parent = f4;
            f3->initialise(nullptr, "0", nullptr, f4, 2);
            f4->initialise(f3, "^", f1, f6);
            f5->initialise(nullptr, "0", nullptr, f6, 1);
            f6->initialise(f4, "-", f5, f9);
            f7->initialise(nullptr, "0", nullptr, f8);
            f8->initialise(f2, "/", f7, f9);
            f9->initialise(f8, "^", f6, result);
            f2->parent = result;
            result->initialise(f9, "*", f2);
            return result; // result = f2 * f9 = y' * (1 - y^2)^(-1/2)
        }
        if(this->operation == "acos"){
            func* f3 = new func(); // f3 = 2
            func* f4 = new func(); // f4 = f1 ^ f3 = y^2
            func* f5 = new func(); // f5 = 1
            func* f6 = new func(); // f6 = f5 - f4 = 1 - y^2
            func* f7 = new func(); // f7 = -1
            func* f8 = new func(); // f8 = f7 / f2 = -1/2
            func* f9 = new func(); // f9 = f6 ^ f8 = (1 - y^2)^(-1/2)
            func* f10 = new func(); // f10 = f7 * f9 = -(1 - y^2)^(-1/2)
            f1->parent = f4;
            f3->initialise(nullptr, "0", nullptr, f4, 2);
            f4->initialise(f3, "^", f1, f6);
            f5->initialise(nullptr, "0", nullptr, f6, 1);
            f6->initialise(f4, "-", f5, f9);
            f7->initialise(nullptr, "0", nullptr, f8);
            f8->initialise(f2, "/", f7, f9);
            f9->initialise(f8, "^", f6, f10);
            f10->initialise(f9, "*", f7, result);
            f2->parent = result;
            result->initialise(f10, "*", f2);
            return result; // result = f2 * f10 = y' * -(1 - y^2)^(-1/2)
        }
        if(this->operation == "atan"){
            func* f3 = new func(); // f3 = 2
            func* f4 = new func(); // f4 = f1 ^ f3 = y^2
            func* f5 = new func(); // f5 = 1
            func* f6 = new func(); // f6 = f5 + f4 = 1 + y^2
            // func* f7 = new func(); // f7 = -1
            // func* f8 = new func(); // f8 = f7 / f2 = -1/2
            func* f9 = new func(); // f9 = f5 / f6 = 1/(1 + y^2)
            f1->parent = f4;
            f3->initialise(nullptr, "0", nullptr, f4, 2);
            f4->initialise(f3, "^", f1, f6);
            f5->initialise(nullptr, "0", nullptr, f6, 1);
            f6->initialise(f4, "-", f5, f9);
            // f7->initialise(nullptr, "0", nullptr, f8);
            // f8->initialise(f2, "/", f7, f9);
            f9->initialise(f6, "/", f5, result);
            f2->parent = result;
            result->initialise(f9, "*", f2);
            return result; // result = f2 * f9 = y' * 1/(1 + y^2)
        }
        if(this->operation == "sinh"){
            func* f3 = new func(); // f3 = cosh(f1)
            f1->parent = f3;
            f3->initialise(f1, "cosh", nullptr, result);
            f2->parent = result;
            result->initialise(f2, "*", f3);
            return result; // result = f3 * f2 = cosh(y) * y'
        }
        if(this->operation == "cosh"){
            func* f3 = new func(); // f3 = sinh(f1)
            f1->parent = f3;
            f3->initialise(f1, "sinh", nullptr, result);
            f2->parent = result;
            result->initialise(f2, "*", f3);
            return result; // result = f3 * f2 = sinh(y) * y'
        }
        if(this->operation == "tanh"){
            func* f3 = new func(); // f3 = sech(f1) = sech(y)
            func* f5 = new func(); // f5 = 2
            func* f4 = new func(); // f4 = f3 ^ f5 = sech(y)^2
            f1->parent = f3;
            f2->parent = result;
            f3->initialise(f2, "sech", nullptr, f4);
            f5->initialise(nullptr, "0", nullptr, f4, 2);
            f4->initialise(f5, "^", f3, result);
            result->initialise(f2, "*", f4);
            return result; // result = f4 * f2 = sech(y)^2 * y'
        }

        delete f1; // y2'
        func* f1 = this->first->derivative(); // y1'
        if(this->operation == "+"){
            f1->parent = result;
            f2->parent = result;
            result->initialise(f2, "+", f1);
            return result; // result = y1' + y2'
        }
        if(this->operation == "-"){
            f1->parent = result;
            f2->parent = result;
            result->initialise(f2, "-", f1);
            return result; // result = y1' = y2'
        }
        func* f3 = new func(this->first); // y1
        func* f4 = new func(this->second); // y2
        if(this->operation == "*"){
            func* f5 = new func(); // f5 = f3 * f2 = y1 * y2'
            func* f6 = new func(); // f6 = f4 * f1 = y2 * y1'
            f3->parent = f5;
            f3->parent = f5;
            f1->parent = f6;
            f4->parent = f6;
            f5->initialise(f2, "*", f3, result);
            f6->initialise(f1, "*", f4, result);
            result->initialise(f6, "+", f5);
            return result; // result = f5 + f6 = (y1 * y2') + (y2 * y1')
        }
        if(this->operation == "/"){
            func* f5 = new func(); // f5 = f2 * f3 = y2' * y1
            func* f6 = new func(); // f6 = f4 * f1 = y2 * y1'
            func* f7 = new func(); // f7 = f5 - f6 = (y2' * y1) - (y2 * y1')
            func* f8 = new func(); // f8 = f4 * f4 = (y2 * y2)
            f3->parent = f5;
            f3->parent = f5;
            f1->parent = f6;
            f4->parent = f6;
            f5->initialise(f2, "*", f3, f7);
            f6->initialise(f1, "*", f4, f7);
            f7->initialise(f6, "-", f5, result);
            f8->initialise(f4, "*", f4, result);
            result->initialise(f8, "/", f7);
            return result; // result = f7 / f8 = ((y2' * y1) - (y2 * y1')) / (y2 * y2)
        }
        if(this->operation == "^"){
            func* f5 = new func(); // f5 = log(f3) = log(y1)
            func* f6 = new func(); // f6 = f2 * f5 = y2' * log(y1)
            func* f7 = new func(); // f7 = f1 * f4 = y1' * y2
            func* f8 = new func(); // f8 = f7 / f3 = y1' * y2 / y1
            func* f9 = new func(); // f9 = f6 + f8 = (y2' * log(y1)) + (y1' * y2 / y1)
            func* f10 = new func(this); // f10 = y1 ^ y2
            f3->parent = f5;
            f2->parent = f6;
            f1->parent = f7;
            f4->parent = f7;
            f10->parent = result;
            f5->initialise(f3, "log", nullptr, f6);
            f6->initialise(f5, "*", f2, f9);
            f7->initialise(f4, "*", f1, f8);
            f8->initialise(f3, "/", f7, f9);
            f9->initialise(f8, "+", f6, result);
            result->initialise(f9, "*", f10);
            return result; // result = f10 * f9 = (y1 ^ y2) * ((y2' * log(y1)) + (y1' * y2 / y1))
        }
    }
};

int main(){
    binary_operations.insert("+");
    binary_operations.insert("*");
    binary_operations.insert("/");
    binary_operations.insert("-");
    binary_operations.insert("^");

    unary_operations.insert("log");
    unary_operations.insert("sin");
    unary_operations.insert("cos");
    unary_operations.insert("tan");
    unary_operations.insert("asin");
    unary_operations.insert("acos");
    unary_operations.insert("atan");
    unary_operations.insert("sinh");
    unary_operations.insert("cosh");
    unary_operations.insert("tanh");
    // unary_operations.insert("floor");
    // unary_operations.insert("ceiling");
}