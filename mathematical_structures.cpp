#include <bits/stdc++.h>
using namespace std;
#define vd vector <double>
// #define E_t element_temp*
// #define el element::elements
// #define op element::operations
// #define sE_t set <E_t>
// #define pE_tE_t pair <E_t, E_t>
// #define mpE_tE_tE_t map <pE_tE_t, E_t>
#define E element*
#define vE vector <E>
#define sE set <E>
#define sd set <double>
#define mpddd map <pair <double, double>, double>
#define pEE pair <E, E>
#define spEE set <pEE>
#define mpEEE map <pEE, E>
template <typename T, typename U>
bool belongs_to(U element, T container){
    for(auto i:container) if (i == element) return 1;
    return 0;
}
char useless;

// class element_temp{
//     public:
//     double v;
// };

class element;

class partial_magma_temp{
    public:
    sE elements;
    mpEEE operations;
};

class element : public partial_magma_temp{
    public:
    double v;
    element(){}
    element(double e1){
        this->v = e1;
    }

    E operator* (E& e2){
        for(auto &i:operations){
            if(i.first.first == this && i.first.second == e2) return i.second;
        }
        return nullptr;
    }
};

class partial_magma : public element{
    public:
    E insert_element(double e1){
        if(search(e1)) return nullptr;
        E e2 = new element(e1);
        elements.insert(e2);
        return e2;
    }

    void display_elements(){
        cout << "{";
        for(auto &i:elements) cout << i->v << " ";
        cout << "}" << endl;
    }

    void display_operations(){
        for(auto &i:operations){
            cout << i.first.first->v << " * " << i.first.second->v << " = " << i.second->v << endl;
        }
    }
    
    E search(double e1){
        for(auto &i:elements){
            if(i->v == e1) return i;
        } 
        return nullptr;
    }

    void insert_operation(E e1, E e2, E e3){
        operations[make_pair(e1, e2)] = e3;
        *e3 * e2;
    }
};

class magma : public partial_magma{ // magma follows closure property
    public:
    void magma_insert(E e2){
        for(auto i:elements){
            if(!(*e2*i)) operations[make_pair(e2, i)] = e2;
            if(!(*i*e2)) operations[make_pair(i, e2)] = i;
        }
    }

    E insert_element(double e1){
        E e2 = partial_magma::insert_element(e1);
        if(e2) magma_insert(e2);
        return e2;
    }
};

class left_identical : public partial_magma{ // has left identity
    public:
    E left_id = nullptr;
    left_identical() {
        left_id = new element(1);
    }
    void left_identical_insert(E e2){
        operations[make_pair(left_id, e2)] = e2;
    }

    E insert_element(double e1){
        E e2 = partial_magma::insert_element(e1);
        if(e2) left_identical_insert(e2);
        return e2;
    }
};

class right_identical : public partial_magma{ // has right identity
    public:
    E right_id = nullptr;
    right_identical(){
        right_id = new element(1);
    }
    void right_identical_insert(E e2){
        operations[make_pair(e2, right_id)] = e2;
    }

    E insert_element(double e1){
        E e2 = partial_magma::insert_element(e1);
        if(e2) right_identical_insert(e2);
        return e2;
    }
};

class identical : public left_identical, public right_identical{ // has identity
    public:
    E id = nullptr;
    identical(){
        id = right_id;
        delete left_id;
    }
    E insert_element(double e1){
        E e2 = right_identical::insert_element(e1);
        left_identical_insert(e2);
        return e2;
    }
};

class semi_groupoid: public partial_magma{ // follows associative law
    public:
    void insert_operation(E e1, E e2, E e3){ 
        if(!(*e1*e2)) return;
        if(*e1*e2 == e3) return;
        operations[make_pair(e1, e2)] = e3;
        for(auto e4:elements){ 
            if(!(*e3*e4)) continue;
            E e5 = operations[make_pair(e3, e4)];
            if(!(*e2*e4)) continue;
            E e6 = operations[make_pair(e2, e4)];
            insert_operation(e1, e6, e5);
        }  
        for(auto e4:elements){
            if(!(*e4*e3)) continue;
            E e5 = operations[make_pair(e4, e3)];
            if(!(*e4*e1)) continue;
            E e6 = operations[make_pair(e4, e1)];
            insert_operation(e6, e2, e5);
        }

        for(auto e4:elements){
            for(auto e5:elements){
                if(!(*e4*e5)) continue;
                if(*e4*e5 != e1) continue;
                if(!(*e5*e2)) continue;
                operations[make_pair(e1, operations[make_pair(e5, e2)])] = e3;
            }
        }
        for(auto e4:elements){
            for(auto e5:elements){
                if(!(*e4*e5)) continue;
                if(*e4*e5 != e2) continue;
                if(!(*e1*e4)) continue;
                operations[make_pair(operations[make_pair(e1, e4)], e5)] = e3;
            }
        }
    } 
};

class commutative_partial_magma : public partial_magma{ // follows commutative law
    public:
    void insert_operation(E e1, E e2, E e3){
        operations[make_pair(e1, e2)] = e3;
        operations[make_pair(e2, e1)] = e3;
    }
};

class left_cancellable : public partial_magma{ // follows left cancellation law
    public:
    void left_cancellable_insert(E e1, E e2, E e3){
        for(auto i:elements){
            if(*e1*i == e3){
                if(i != e2){
                    elements.erase(i);
                    spEE to_delete;
                    for(auto j:operations){
                        if(j.first.first == i) to_delete.insert(j.first);
                    }
                    for(auto j:to_delete) operations.erase(j);
                    delete(i);
                }
            }
        }
    }
    void insert_operation(E e1, E e2, E e3){
        operations[make_pair(e1, e2)] = e3;
        left_cancellable_insert(e1, e2, e3);
    }
};

class right_cancellable : public partial_magma{ // follows right cancellation law
    public:
    void right_cancellable_insert(E e1, E e2, E e3){
        for(auto i:elements){
            if(*i*e2 == e3){
                if(i != e1){
                    elements.erase(i);
                    spEE to_delete;
                    for(auto j:operations){
                        if(j.first.first == i) to_delete.insert(j.first);
                    }
                    for(auto j:to_delete) operations.erase(j);
                    delete(i);
                }
            }
        }
    }
    void insert_operation(E e1, E e2, E e3){
        operations[make_pair(e1, e2)] = e3;
        right_cancellable_insert(e1, e2, e3);
    }
};

class cancellable : public left_cancellable, public right_cancellable{ // follows cancellation law
    public:
    void cancellable_insert(E e1, E e2, E e3){
        left_cancellable_insert(e1, e2, e3);
        right_cancellable_insert(e1, e2, e3);
    }

    void insert_operation(E e1, E e2, E e3){
        left_cancellable::insert_operation(e1, e2, e3);
        right_cancellable_insert(e1, e2, e3);
    }
};

class semi_group : public magma, public semi_groupoid{
    public:
    void insert_element(double e1){
        E e2 = semi_groupoid::insert_element(e1);
        // for(auto i:semi_groupoid::elements){
        //     if(!(*e2*i)) magmaoperations[make_pair(e2, i)] = e2;
        //     if(!(*i*e2)) operations[make_pair(i, e2)] = i;
        // }
        // insert_operation()
        // insert_operation()
    }
};

int main(){
    partial_magma M;
    vE n;
    for(int i=0; i<10; i++){
        n.push_back(M.insert_element(i));
    }
    for(int i=0; i<8; i++){
        M.insert_operation(n[i], n[i+1], n[i+2]);
    }
    // M.insert_operation(n[0], n[1], n[2]);
    // M.insert_operation(n[2], n[3], n[4]);
    // M.insert_operation(n[1], n[3], n[5]);
    // M.insert_operation(n[0], n[5], n[6]);
    M.display_elements();
    M.display_operations();
}