#include <bits/stdc++.h>
using namespace std;
#define pww pair<whole, whole>
#define ll long long
#define ull unsigned ll
#define ui unsigned int
#define sc static_cast
#define pNN pair<Node*, Node*>
#define ERR {cerr << "Node is nullptr"; exit(1);}
char useless;

enum digit{ ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};
// --- Helper Functions for Enum/Int Conversion ---
short digit_to_short(digit d){ return static_cast<short>(d);}
digit short_to_digit(short i){
    if(i < 0 || i > 9){
        cerr << "Cannot convert short to digit";
        exit(1);
    }
    return static_cast<digit>(i);
}

class whole{// The core class definition
private:
    class Node{// Node for the singly linked list
        public:
        digit d;
        Node* next;
        Node(const digit& val): d(val), next(nullptr){}
        Node(const short& i): d(short_to_digit(i)), next(nullptr){}
        whole pos() const{
            const Node* curr = this;
            whole answer = 0;
            while(curr){
                curr = curr->next;
                ++answer;
            }
            return answer;
        }
        whole non_zero() const{
            const Node* curr = this;
            whole answer = 0;
            while(curr){
                if(curr->d != ZERO) ++answer;
                curr = curr->next;
            }
            return answer;
        }
    };
    Node* head;// Points to the Least Significant Digit(LSD = rightmost)

    void destroy(){// Deletes all nodes to prevent memory leaks
        Node* curr = head;
        while(curr){
            Node* to_delete = curr;
            curr = curr->next;
            delete to_delete;
        }
        head = nullptr;
    }
    // Removes leading zeros(which are trailing zeros in our LSD-first list)
    whole& cleanup(){// e.g., 00123 -> 123. A single '0' is preserved.
        if(!head) return *this;
        Node* curr = head;
        Node* last_non_zero = nullptr;
        
        while(curr){// Find the last non-zero node(which is the Most Significant Digit)
            if(curr->d != ZERO) last_non_zero = curr;
            curr = curr->next;
        }

        if(!last_non_zero){// Number is 0
            destroy();
            head = new Node(ZERO);
        }else{// Remove trailing zeros
            curr = last_non_zero->next;
            last_non_zero->next = nullptr;
            while(curr){
                Node* to_delete = curr;
                curr = curr->next;
                delete to_delete;
            }
        }
        return *this;
    }
    // Helper for division. Returns{quotient, remainder}
    static pww divide_and_remainder(const whole& dividend, const whole& divisor){
        if(divisor == whole(0)){
            cerr << "whole :: divide_and_remainder, dividend " << dividend << " divisor " << divisor;
            exit(1);
        }
        if(dividend < divisor) return{whole(0), dividend};
        if(dividend == divisor) return{whole(1), whole(0)};

        string dividend_str = dividend.to_string();
        whole quotient(0);
        whole curr_dividend(0);
        
        for(char d_char : dividend_str){
            // "Bring down" the next digit
            curr_dividend.append0();
            curr_dividend = curr_dividend + whole(d_char - '0');
            
            // Find how many times the divisor fits into the curr dividend part
            int count = 0;
            while(curr_dividend >= divisor){
                curr_dividend = curr_dividend - divisor;
                count++;
            }
            
            quotient.append0();
            quotient = quotient + whole(count);
        }

        quotient.cleanup();
        curr_dividend.cleanup();
        
        return{quotient, curr_dividend};
    }
    static pNN power_of_10(whole num = 1){
        if(!num) return {nullptr, nullptr};
        whole::Node* first = new whole::Node(ZERO);
        whole::Node* second = first; 
        while(num){
            --num;
            second->next = new whole::Node(ZERO);
            second = second->next;
        }
        return {first, second};
    }
    whole& append0(const whole& num = 1){
        if(!num) return *this;
        pNN temp = power_of_10(num);
        temp.second->next = head;
        head = temp.first;
        return *this;
    }
    whole pos() const{
        const Node* curr = head;
        whole answer = 0;
        while(curr){
            curr = curr->next;
            ++answer;
        }
        return answer;
    }
    whole non_zero() const{
        const Node* curr = head;
        whole answer = 0;
        while(curr){
            if(curr->d != ZERO) ++answer;
            curr = curr->next;
        }
        return answer;
    }
    friend whole operator*(const whole& lhs, const digit& d){
        // if(!lhs.head->next) return digit_to_short(d) * digit_to_short(lhs.head->d);
        if(d == ZERO) return 0;
        if(d == ONE) return lhs;
        whole result;
        result.destroy();

        whole::Node* curr = lhs.head;
        short temp =(short)curr->d *(short)d;
        whole::Node* start = new whole::Node(temp % 10);
        short carry = temp / 10;
        curr = curr->next;
        whole::Node* last = start;

        while(curr){
            temp =(short)curr->d *(short)d + carry;
            last->next = new whole::Node(temp % 10);
            last = last->next;
            carry = temp / 10;
            curr = curr->next;
        }
        if(carry) last->next = new whole::Node(carry);
        result.head = start;
        return result;
    }
    whole& push_front(const digit& d = ZERO){
        if(*this){
            Node* temp = new Node(d);
            temp->next = head;
            head = temp;
            return *this;
        }
        return *this = whole(d);
    }
    whole& push_front(const short& i = 0){ return push_front(short_to_digit(i));}
    whole& pop_back(){
        if(!head){
            cerr << "whole :: pop_back, head = nullptr";
            exit(1);
        }
        Node* temp = head->next;
        delete head;
        head = temp;
        return *this;
    }
    Node* last_non_zero() const{
        if(!head) ERR
        if(!head->next) ERR;
        Node* curr = head;
        while(curr->next->d == ZERO){
            curr = curr->next;
            if(!curr->next) ERR
        }
        return curr;
    }
    whole& multiply_helper(const whole& lhs, const whole& other){
        whole shift;
        Node* curr = other.head;
        while(curr){
            whole partial_sum = lhs * curr->d;
            partial_sum.append0(shift);
            *this += partial_sum;
            ++shift;
            curr = curr->next;
        }
        return *this;
    }

public:
    // --- Constructors and Destructor ---

    whole(): head(new Node(ZERO)){}// Default constructor(value 0)
    whole(ull n){// Constructor from unsigned long long
        head = nullptr;
        if(n == 0){
            head = new Node(ZERO);
            return;
        }
        Node* curr = nullptr;
        while(n > 0){
            Node* new_node = new Node(short_to_digit(n % 10));
            if(!head){
                head = new_node;
                curr = head;
            } else{
                curr->next = new_node;
                curr = new_node;
            }
            n /= 10;
        }
    }
    whole(const ll& n): whole((ull)n){
        if(n < 0){
            cerr << "whole, long long n " << n << " < 0";
            exit(1);
        }
    }
    whole(const string& s){// Constructor from string
        // cout << "s " << s << endl;
        head = nullptr;
        if(s.empty()){
            head = new Node(ZERO);
            return;
        }
        // cout << "s " << s << endl;
        if(!all_of(s.begin(), s.end(), ::isdigit)){
            cerr << "whole :: invalid string s " << s;
            exit(1);
        }
        
        // Build the list in reverse(LSD-first)
        Node* last = nullptr;
        for(int i = s.length() - 1; i >= 0; --i){
            Node* new_node = new Node(short_to_digit(s[i] - '0'));
            // cout << "new_node->d " << new_node->d << endl;
            if(!head){
                head = new_node;
                last = head;
            } else{
                last->next = new_node;
                last = new_node;
            }
        }
        // cout << "*this " << *this << endl;
        cleanup();
        // cout << "*this " << *this << endl;
    }
    whole(const whole& other){// Copy constructor
        head = nullptr;
        if(!other.head) return;

        Node* other_curr = other.head;
        Node* this_curr = nullptr;
        while(other_curr){
            Node* new_node = new Node(other_curr->d);
            if(!head){
                head = new_node;
                this_curr = head;
            } else{
                this_curr->next = new_node;
                this_curr = new_node;
            }
            other_curr = other_curr->next;
        }
    }
    whole(const double& n){
        if(n < 0){
            cerr << "whole :: constructor: Cannot create a whole number from negative double " << n << endl;
            exit(1);
        }
        
        // Convert the integer part of the double to a string
        ull integer_part = sc<ull>(n);
        string s = ::to_string(integer_part);
        
        // Reuse the string constructor's logic
        head = nullptr;
        if(s.empty()){ head = new Node(ZERO); return;}
        
        Node* last = nullptr;
        for(int i = s.length() - 1; i >= 0; --i){
            Node* new_node = new Node(short_to_digit(s[i] - '0'));
            if(!head){ head = new_node; last = head; }
            else{ last->next = new_node; last = new_node; }
        }
        cleanup();
    }
    whole(const int& n){
        if(n < 0){
            cerr << "whole :: constructor: Cannot create a whole number from negative integer " << n << endl;
            exit(1);
        }
        
        // Convert the integer part of the double to a string
        ull integer_part = sc<ull>(n);
        string s = ::to_string(integer_part);
        
        // Reuse the string constructor's logic
        head = nullptr;
        if(s.empty()){ head = new Node(ZERO); return;}
        
        Node* last = nullptr;
        for(int i = s.length() - 1; i >= 0; --i){
            Node* new_node = new Node(short_to_digit(s[i] - '0'));
            if(!head){ head = new_node; last = head; }
            else{ last->next = new_node; last = new_node; }
        }
        cleanup();
    }
    whole(const digit& d): head(new Node(d)){}
    ~whole(){ destroy();}// Destructor

    // --- Public Methods ---

    // Converts the number to a string for printing or inspection
    string to_string() const{
        if(!head) return "0";
        string s = "";
        Node* curr = head;
        while(curr){
            // cout << "curr->d " << curr->d;
            // cout << " s " << s << endl;
            s.push_back((int)digit_to_short(curr->d) + '0');
            curr = curr->next;
            // useless = getchar();
        }
        reverse(s.begin(), s.end());
        return s;
    }
    // --- Overloaded Operators ---
    whole& operator=(const whole& other){// Assignment operator
        if(this == &other) return *this;
        destroy();
        Node* other_curr = other.head;
        Node* this_curr = nullptr;
        while(other_curr){
            Node* new_node = new Node(other_curr->d);
            if(!head){
                head = new_node;
                this_curr = head;
            } else{
                this_curr->next = new_node;
                this_curr = new_node;
            }
            other_curr = other_curr->next;
        }
        return *this;
    }
    friend ostream& operator<<(ostream& os, const whole& w){// Stream insertion operator
        os << w.to_string();
        return os;
    }
    friend istream& operator>>(istream& is, whole& w){
        string s;
        is >> s; // Reads a whitespace-separated token from the input stream

        // Validate that the string is a valid non-negative integer
        if(s.empty()){
            // If an empty string is read(e.g., from an empty line), treat it as 0
            w = whole(0); 
            return is;
        }

        for(char c: s){
            if(!isdigit(c)){
                // Use the preferred error handling mechanism
                cerr << "whole :: operator>>: Invalid character '" << c << "' in input string \"" << s << "\"." << endl;
                exit(1);
            }
        }
        // Reuse the efficient string constructor and assignment operator
        w = whole(s);

        return is; // Return the stream to allow chaining(e.g., cin >> a >> b)
    }

    whole& operator++(){
        if(!head) ERR
        Node* curr = head;
        while(curr->d == NINE){
            curr->d = ZERO;
            if(curr->next) curr = curr->next;
            else break;
        }
        if(curr->d == ZERO){
            curr->next = new Node(ONE);
            return *this;
        }
        curr->d = short_to_digit(1 + digit_to_short(curr->d));
        return *this;
    }
    whole operator++(int){ return *this + 1;}
    whole& operator--(){
        if(!head) ERR
        if(!*this){
            cerr << "whole :: --, *this " << *this;
            exit(1);
        }
        Node* curr = head;
        while(curr->d == ZERO){
            curr->d = NINE;
            if(curr->next) curr = curr->next;
            else break;
        }
        if(curr->d == NINE){
            cerr << "whole :: --, *this " << *this;
            exit(1);
        }
        curr->d = short_to_digit(digit_to_short(curr->d) - 1);
        return *this;
    }
    whole operator--(int){ return *this - 1;}

    // Comparison Operators
    friend bool operator==(const whole& lhs, const whole& other){
        whole::Node* p1 = lhs.head;
        whole::Node* p2 = other.head;
        while(p1 && p2){
            if(p1->d != p2->d) return false;
            p1 = p1->next;
            p2 = p2->next;
        }
        // Both must be null for lists to be of equal length
        return p1 == nullptr && p2 == nullptr;
    }
    friend bool operator!=(const whole& lhs, const whole& other){ return !(lhs == other); }
    friend bool operator<(const whole& lhs, const whole& other){
        whole::Node* p1 = lhs.head;
        whole::Node* p2 = other.head;
        while(p1 && p2){
            if(p1->d < p2->d) return true;
            if(p1->d > p2->d) return false;
            p1 = p1->next;
            p2 = p2->next;
        }
        return p2;
    }
    friend bool operator>(const whole& lhs, const whole& other){ return other < lhs; }
    friend bool operator<=(const whole& lhs, const whole& other){ return !(lhs > other); }
    friend bool operator>=(const whole& lhs, const whole& other){ return !(lhs < other); }

    // Arithmetic Operators
    friend whole operator+(const whole& lhs, const whole& other){
        whole result;
        result.destroy(); // Start with an empty list
        whole::Node* p1 = lhs.head;
        whole::Node* p2 = other.head;
        whole::Node* res_curr = nullptr;
        bool carry = false;

        while(p1 || p2 || carry){
            int val1 = p1 ? digit_to_short(p1->d) : 0;
            int val2 = p2 ? digit_to_short(p2->d) : 0;
            int sum = val1 + val2 +(int)carry;
            
            carry = sum / 10;
            whole::Node* new_node = new whole::Node(short_to_digit(sum % 10));
            
            if(!result.head){
                result.head = new_node;
                res_curr = result.head;
            }else{
                res_curr->next = new_node;
                res_curr = new_node;
            }

            if(p1) p1 = p1->next;
            if(p2) p2 = p2->next;
        }
        return result;
    }
    friend whole operator-(const whole& lhs, const whole& other){
        if(lhs < other){
            cerr << "whole :: -, lhs " << lhs << " other " << other;
            exit(1);
        }

        whole result;
        result.destroy();
        whole::Node* p1 = lhs.head; // Larger number
        whole::Node* p2 = other.head; // Smaller number
        whole::Node* res_curr = nullptr;
        bool borrow = false;

        while(p1){
            int val1 = digit_to_short(p1->d);
            int val2 = p2 ? digit_to_short(p2->d) : 0;
            
            int diff = val1 - val2 -(int)borrow;

            if(diff < 0){
                diff += 10;
                borrow = true;
            }else borrow = false;

            whole::Node* new_node = new whole::Node(short_to_digit(diff));
            if(!result.head){
                result.head = new_node;
                res_curr = result.head;
            }else{
                res_curr->next = new_node;
                res_curr = new_node;
            }

            p1 = p1->next;
            if(p2) p2 = p2->next;
        }
        
        result.cleanup();
        return result;
    }
    friend whole operator*(const whole& lhs, const whole& other){
        if(!lhs.head || !other.head) ERR
        if(!other.head->next) return lhs * other.head->d;// base case
        if(!lhs.head->next) return other * lhs.head->d;// base case
        whole num1 = lhs;
        whole num2 = other;
        whole::Node* n1 = num1.last_non_zero();
        whole::Node* n2 = num2.last_non_zero();
        whole::Node* final1 = num1.head;// will be added in the end
        whole::Node* final2 = num2.head;// will be added in the end
        num1.head = n1->next;
        num2.head = n2->next;
        n1->next = nullptr;
        n2->next = nullptr;
        
        whole result;
        if(num1.pos() * num2.non_zero() < num1.non_zero() * num2.pos())
            result.multiply_helper(num1, num2);
        else result.multiply_helper(num2, num1);
        n1->next = final2;
        n2->next = result.head;
        result.head = final1;
        num1.head = nullptr;
        num2.head = nullptr;
        return result.cleanup();
    }
    friend whole operator/(const whole& lhs, const whole& other){
        return whole::divide_and_remainder(lhs, other).first;
    }
    friend whole operator%(const whole& lhs, const whole& other){
        return whole::divide_and_remainder(lhs, other).second;
    }
    friend whole operator^(const whole& base, const whole& exp){
        if(base == 0 && exp == 0){
            cerr << "whole :: ^, base " << base << " exp " << exp;
            exit(1);
        }
        if(exp == 0) return 1;// Any number to the power of 0 is 1.
        if(base == 0) return 0;// Base 0 to any power is 0.
        if(base == 1) return 1;// Base 1 to any power is 1.

        whole result(1);
        whole base_copy = base;   // A mutable copy of the base to be squared
        whole exp_copy = exp;     // A mutable copy of the exponent to be halved

        while(exp_copy > whole(0)){
            // If the current exponent is odd, multiply the result by the curae if(exp_copoe != w){ result *= bay
            if(exp_copy % 2) result *= base_copy;
            // Square the base and halve the exponent for the next iteration.
            if(exp_copy > 1) base_copy *= base_copy;
            exp_copy /= whole(2);
        }    
        return result;
    }
    // --- Compound Assignment Operators ---
    whole& operator+=(const whole& other){
        Node* p1 = head;
        Node* p2 = other.head;
        Node* tail = nullptr; // To track the end of our list for appending
        short carry = 0;

        // Iterate while there are digits in either number or a carry remains
        while(p1 || p2 || carry){
            short val1 = p1 ? digit_to_short(p1->d) : 0;
            short val2 = p2 ? digit_to_short(p2->d) : 0;
            short sum = val1 + val2 + carry;
            carry = sum / 10;

            if(p1){
                // If a node exists in our number, just update its value
                if(!p2 && !carry) return *this;
                p1->d = short_to_digit(sum % 10);
                tail = p1;
                p1 = p1->next;
            } else{
                // If our number is shorter, create and append a new node
                Node* new_node = new Node(short_to_digit(sum % 10));
                if(!head){// Should not happen if we add to a non-empty number
                    head = new_node;
                    tail = head;
                }else{
                    tail->next = new_node;
                    tail = new_node;
                }
            }   
            if(p2) p2 = p2->next;
        }
        return *this;
    }
    whole& operator-=(const whole& other){
        Node* p1 = head;
        Node* p2 = other.head;
        short borrow = 0;

        // We only need to loop as long as p1 exists, since *this is the larger number.
        while(p1){
            short val1 = digit_to_short(p1->d);
            short val2 = p2 ? digit_to_short(p2->d) : 0;
            
            short diff = val1 - val2 - borrow;

            if(diff < 0){
                diff += 10;
                borrow = 1;
            } else{
                borrow = 0;
            }

            p1->d = short_to_digit(diff);

            p1 = p1->next;
            if(p2) p2 = p2->next;
            
            // If other is exhausted and there's no more borrow, we can stop early.
            if(!p2 && borrow == 0){
                break;
            }
        }
        if(p2){
            cerr << "whole :: -=, *this " << *this << " < other " << other;
            exit(1);
        }
        // CRITICAL: Remove any leading zeros that may have been created.
        cleanup();

        return *this;
    }
    whole& operator*=(const whole& other){
        Node* temp = last_non_zero();
        Node* final = head;
        head = temp->next;
        temp->next = nullptr;

        *this = *this * other;
        temp->next = head;
        head = final;
        return *this;
    }
    whole& operator/=(const whole& other){
        return *this = divide_and_remainder(*this, other).first;
    }
    whole& operator%=(const whole& other){
        return *this = divide_and_remainder(*this, other).second;
    }

    // --- Explicit Typecasting Operators ---
    explicit operator bool() const{
        if(head->d == ZERO && !head->next) return false;
        return true;
    }
    explicit operator long long() const{
        try{
            return stoll(this->to_string());
        } catch(const out_of_range&){
            cerr << "Warning: 'whole' value " << *this << " is out of range for a long long." << endl;
            exit(1);
            return LLONG_MAX; // Return the maximum possible value
        }
    }
    explicit operator unsigned long long() const{
        try{
            return stoull(this->to_string());
        } catch(const out_of_range&){
            cerr << "Warning: 'whole' value " << *this << " is out of range for an unsigned long long." << endl;
            return ULLONG_MAX; // Return the maximum possible value
        }
    }
    explicit operator double() const{
        try{
            return stod(this->to_string());
        } catch(const out_of_range&){
            cerr << "Warning: 'whole' value " << *this << " is out of range for a double." << endl;
            return HUGE_VAL; // A macro for the largest possible double value
        }
    }
    explicit operator int() const{
        try{
            // Use stoll to parse into a wider type to safely check for overflow.
            long long val = stoll(this->to_string());

            // Since 'whole' is non-negative, we only need to check against INT_MAX.
            if(val > INT_MAX){
                cerr << "Warning: 'whole' value " << *this << " is out of range for an int." << endl;
                return INT_MAX;
            }
            return sc<int>(val);

        }catch(const out_of_range&){
            // If the number is too big for a long long, it's definitely too big for an int.
            cerr << "Warning: 'whole' value " << *this << " is out of range for an int." << endl;
            exit(1);
            return INT_MAX;
        }
    }
    
    // The compiler can implicitly handle conversions to smaller types(int, short, float)
    // from the operators above, though it may issue warnings about data loss.
};

/* whole operator*(const whole& lhs, const whole& other){
    if(lhs == whole(0) || other == whole(0)) return whole(0);
    
    whole total_result(0);
    whole::Node* p2 = other.head;
    int shift = 0;

    while(p2){
        whole partial_result;
        partial_result.destroy();
        whole::Node* pr_curr = nullptr;

        // Add leading zeros for this partial product
        for(int i = 0; i < shift; ++i){
            whole::Node* zero_node = new whole::Node(ZERO);
             if(!partial_result.head){
                partial_result.head = zero_node;
                pr_curr = partial_result.head;
            } else{
                pr_curr->next = zero_node;
                pr_curr = zero_node;
            }
        }

        whole::Node* p1 = lhs.head;
        int carry = 0;
        int val2 = digit_to_short(p2->d);

        while(p1 || carry){
            int val1 = p1 ? digit_to_short(p1->d) : 0;
            int prod = val1 * val2 + carry;
            carry = prod / 10;
            whole::Node* new_node = new whole::Node(short_to_digit(prod % 10));

            if(!partial_result.head){
                partial_result.head = new_node;
                pr_curr = partial_result.head;
            } else{
                pr_curr->next = new_node;
                pr_curr = new_node;
            }

            if(p1) p1 = p1->next;
        }
        total_result = total_result + partial_result;
        shift++;
        p2 = p2->next;
    }

    return total_result;
}
whole operator*(const whole& lhs, const whole& other){
    // O(1) check for multiplication by the number 0
    if(lhs == whole(0) || other == whole(0)){
        return whole(0);
    }
    if(other == 1) return lhs;// base case to avoid infinite recursion

    // --- DYNAMIC OPTIMIZATION ---
    // Decide which number has fewer non-zero digits and should be the multiplier.
    const whole* multiplicand = &lhs;   // The number we multiply repeatedly
    const whole* multiplier = &other;   // The number whose digits we iterate through

    // If 'lhs' is sparser than 'other', swap their roles.
    if(lhs.pos() * other.non_zero() < other.pos() * lhs.non_zero()){
        multiplicand = &other;
        multiplier = &lhs;
    }
    // By the end of this block, 'multiplier' is guaranteed to be the sparser number.

    whole total_result(0);
    whole::Node* p_multiplier = multiplier->head; // Iterator for the sparser number
    int shift = 0;

    while(p_multiplier){
        // Skip zero digits in the multiplier
        if(p_multiplier->d == ZERO){
            shift++;
            p_multiplier = p_multiplier->next;
            continue;
        }

        // --- Standard logic for non-zero digits ---
        whole partial_result;
        partial_result.destroy();
        whole::Node* pr_curr = nullptr;

        // Add 'shift' leading zeros to align the partial result
        for(int i = 0; i < shift; ++i){
            whole::Node* zero_node = new whole::Node(ZERO);
             if(!partial_result.head){
                partial_result.head = zero_node;
                pr_curr = partial_result.head;
            } else{
                pr_curr->next = zero_node;
                pr_curr = zero_node;
            }
        }

        whole::Node* p_multiplicand = multiplicand->head;
        int carry = 0;
        int val_multiplier = digit_to_short(p_multiplier->d);

        // Calculate the partial product(multiplicand * current digit of multiplier)
        while(p_multiplicand || carry){
            int val_multiplicand = p_multiplicand ? digit_to_short(p_multiplicand->d) : 0;
            int prod = val_multiplicand * val_multiplier + carry;
            carry = prod / 10;
            whole::Node* new_node = new whole::Node(short_to_digit(prod % 10));

            if(!partial_result.head){
                partial_result.head = new_node;
                pr_curr = partial_result.head;
            }else{
                pr_curr->next = new_node;
                pr_curr = new_node;
            }
            if(p_multiplicand) p_multiplicand = p_multiplicand->next;
        }
        
        total_result = total_result + partial_result;
        
        shift++;
        p_multiplier = p_multiplier->next;
    }

    return total_result;
}*/

// --- The int2 Class Definition ---
#define pi2i2 pair<int2, int2>
class int2{
private:
    whole magnitude;
    bool sign; // false: positive or zero, TRUE: NEGATIVE
    void normalize(){ if(!magnitude) sign = false;}// Helper to normalize -0 to +0
    static pi2i2 euclidean_division(const int2& dividend, const int2& divisor){
        if(divisor.magnitude == whole(0)){
            cerr << "int2 :: euclidean_division, dividend " << dividend << " divisor " << divisor << endl;
            exit(1);
        }

        // 1. Perform standard truncating division first
        int2 q_trunc;
        q_trunc.magnitude = dividend.magnitude / divisor.magnitude;
        q_trunc.sign = dividend.sign ^ divisor.sign;
        q_trunc.normalize();

        int2 r_trunc;
        r_trunc.magnitude = dividend.magnitude % divisor.magnitude;
        r_trunc.sign = dividend.sign;
        r_trunc.normalize();

        // 2. Check if the remainder satisfies the Euclidean condition(r >= 0)
        if(r_trunc.sign == false) return{q_trunc, r_trunc};
        else{
            // 3. Adjust if the remainder is negative
            if(divisor.sign == false){ // Divisor is positive
                q_trunc -= 1;
                r_trunc += divisor;
            } else{ // Divisor is negative
                q_trunc += 1;
                r_trunc -= divisor;
            }
            
            return {q_trunc, r_trunc};
        }
    }
public:
    // --- Constructors ---
    int2(): magnitude(0), sign(false){}// Default constructor(+0)
    int2(const whole& w): magnitude(w), sign(false){}// From whole(always positive)
    int2(const ll& n){// From long long
        if(n < 0){
            sign = true;
            magnitude = whole(-n);
        }else{
            sign = false;
            magnitude = whole(n);
        }
    }
    int2(const int& n){// From int
        if(n < 0){
            sign = true;
            magnitude = whole(-n);
        }else{
            sign = false;
            magnitude = whole(n);
        }
    }
    int2(const ull& n): magnitude(n), sign(false){}// From unsigned long long(always positive)
    int2(const string& s){
        if(s.empty()){
            magnitude = 0;
            sign = false;
            return;
        }
        size_t start = 0;
        if(s[0] == '-'){
            sign = true;
            start = 1;
        } else if(s[0] == '+'){
            sign = false;
            start = 1;
        } else{
            sign = false;
        }
        
        magnitude = whole(s.substr(start));
        normalize();
    }
    int2(const double& d){// From double
        if(d < 0){
            sign = true;
            magnitude = whole(floor(-d));
        }else{
            sign = false;
            magnitude = whole(floor(d));
        }
        normalize();// important when the string is -0000 kind of
    }
    int2(const digit& d): magnitude(digit_to_short(d)), sign(false){}
    int2(const bool& b): magnitude(b ? 1 : 0), sign(false){}

    // --- Helper Methods ---
    string to_string() const{
        if(magnitude == whole(0)) return "0";
        return(sign ? "-" : "") + magnitude.to_string();
    }

    int2 operator-() const{// Unary minus operator
        if(!magnitude) return *this;
        int2 result = *this;
        result.sign = !result.sign;
        return result;
    }

    friend ostream& operator<<(ostream& os, const int2& i){
        os << i.to_string();
        return os;
    }
    friend istream& operator>>(istream& is, int2& i){
        string s;
        is >> s;
        i = int2(s);
        return is;
    }

    // --- Comparison Operators ---
    bool operator==(const int2& other) const{
        // if(magnitude == 0 && other.magnitude == 0) return true;
        return sign == other.sign && magnitude == other.magnitude;
    }
    bool operator!=(const int2& other) const{ return !(*this == other); }
    bool operator<(const int2& other) const{
        if(sign != other.sign) return sign;
        if(!sign) return magnitude < other.magnitude;
        return other.magnitude < magnitude;
    }
    bool operator>(const int2& other) const{ return other < *this; }
    bool operator<=(const int2& other) const{ return !(*this > other); }
    bool operator>=(const int2& other) const{ return !(*this < other); }

    // --- Arithmetic Operators ---
    friend int2 operator+(const int2& lhs, const int2& other){
        int2 result;
        if(lhs.sign == other.sign){ // Both positive or both negative
            result.magnitude = lhs.magnitude + other.magnitude;
            result.sign = lhs.sign;
        }else{ // Mixed signs, perform subtraction
            if(lhs.magnitude >= other.magnitude){
                result.magnitude = lhs.magnitude - other.magnitude;
                result.sign = lhs.sign;
            } else{
                result.magnitude = other.magnitude - lhs.magnitude;
                result.sign = other.sign;
            }
        }
        result.normalize();
        return result;
    }
    friend int2 operator-(const int2& lhs, const int2& other){ return -other + lhs;}
    friend int2 operator*(const int2& lhs, const int2& other){
        int2 result;
        result.magnitude = lhs.magnitude * other.magnitude;
        result.sign = lhs.sign ^ other.sign; // XOR determines the sign
        result.normalize();
        return result;
    }
    friend int2 operator/(const int2& lhs, const int2& other){
        return euclidean_division(lhs, other).first;
    }
    friend int2 operator%(const int2& lhs, const int2& other){
        return euclidean_division(lhs, other).second;
    }

    // --- Compound Assignment ---
    int2& operator+=(const int2& other){
        if(sign == other.sign) magnitude += other.magnitude;
        else{ // Mixed signs, perform subtraction
            if(magnitude >= other.magnitude) magnitude -= other.magnitude;
            else{
                magnitude = other.magnitude - magnitude;
                sign = !sign;
            }
        }
        normalize();
        return *this;
    }
    int2& operator-=(const int2& other){
        if(sign != other.sign) magnitude += other.magnitude;
        else{ // Mixed signs, perform subtraction
            if(magnitude >= other.magnitude) magnitude -= other.magnitude;
            else{
                magnitude = other.magnitude - magnitude;
                sign = !sign;
            }
        }
        normalize();
        return *this;
    }
    int2& operator*=(const int2& other){
        magnitude *= other.magnitude;
        sign ^= other.sign;
        normalize();
        return *this;
    }
    int2& operator/=(const int2& other){ return *this = *this / other;}
    int2& operator%=(const int2& other){ return *this = *this % other;}

    // --- Increment/Decrement ---
    int2& operator++(){ return *this += 1;} // Pre-increment
    int2 operator++(int){ // Post-increment
        int2 temp = *this;
        ++(*this);
        return temp;
    }
    int2& operator--(){ return *this -= 1;} // Pre-decrement
    int2 operator--(int){ // Post-decrement
        int2 temp = *this;
        --(*this);
        return temp;
    }

    // --- Explicit Typecasting ---
    explicit operator bool() const{ return magnitude != whole(0);}
    explicit operator whole() const{
        if(sign){
            cerr << "int2 :: cast to whole: Cannot cast negative number to whole." << endl;
            exit(1);
        }
        return magnitude;
    }
    explicit operator string() const{ return to_string();}
    explicit operator ll() const{
        ll val = sc<ll>(magnitude);
        if(val > LLONG_MAX){ // Overflow check from whole's cast
            return sign ? LLONG_MIN : LLONG_MAX;
        }
        return sign ? -val : val;
    }
    explicit operator int() const{ return sc<int>(sc<ll>(*this));}
    explicit operator short() const{ return sc<short>(sc<ll>(*this));}
    explicit operator double() const{ return stod(to_string());}
    explicit operator ull() const{
        if(sign){
            cerr << "int2 :: ull, Cannot cast negative number to unsigned type" << endl;
            exit(1);
        }
        return sc<ull>(magnitude);
    }
};

int main(){
    int2 a("-123456789012345678901234567890");
    whole b("98765432109876543210");

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "--------------------------------\n";

    cout << "## Comparison Operators ##" << endl;
    cout << "a == b: " <<(a == b) << endl;
    cout << "a != b: " <<(a != b) << endl;
    cout << "a < b:  " <<(a < b) << endl;
    cout << "a > b:  " <<(a > b) << endl;
    cout << "--------------------------------\n";

    cout << "## Arithmetic Operators ##" << endl;
    cout << "a + b = " << a + b << endl;
    
    try{
        cout << "a - b = " << a - b << endl;
    } catch(const runtime_error& e){
        cerr << "Error: " << e.what() << endl;
    }

    int2 c("100");
    int2 d("99");
    cout << c << " - " << d << " = " << c - d << endl;
    cout << "--------------------------------\n";
    
    int2 e("12345");
    int2 f("54321");
    cout << "e = " << e << endl;
    cout << "f = " << f << endl;
    cout << "e * f = " << e * f << endl;
    cout << "--------------------------------\n";

    cout << "## Division and Modulo ##" << endl;
    whole g("12345678901234567890");
    whole h("12345");
    cout << "g = " << g << endl;
    cout << "h = " << h << endl;
    cout << "g / h = " << g / h << endl;
    cout << "g % h = " << g % h << endl;

    cout << "a / b = " << a / b << endl;
    cout << "a % b = " << a % b << endl;

    try{
        cout << "g / 0: " <<(g / whole(0)) << endl;
    } catch(const runtime_error& e){
        cerr << "Caught expected exception: " << e.what() << endl;
    }

    return 0;
}