#include <bits/stdc++.h>
using namespace std;
#define vd vector<double>
#define pbd pair<bool, double>
#define vn_ vector<node*>
#define sn_ set<node*>
#define w_n weighted_node
#define w_n_ w_n*
#define vw_n_ vector<w_n_>
#define pw_n_d pair<w_n_, double>
#define vpw_n_d vector<pw_n_d>
#define spw_n_d set<pw_n_d>
#define vpcw_n_d vector<pair<const w_n_, double>>
#define u_mw_n_d unordered_map<w_n_, double>
#define w_t weighted_tree
#define m_mdw_n_ multimap<double, w_n_>
#define sw_n_ set<w_n_>
#define pTU pair<T, U>
#define vpTU vector<pTU>
#define t_n tree_node
#define t_n_ t_n*
#define w_t_n weighted_tree_node
#define w_t_n_ w_t_n*
#define pw_t_n_d pair<w_t_n_, double>
#define vw_t_n_ vector<w_t_n_>
#define sw_t_n_ set<w_t_n_>
#define u_mw_t_n_b unordered_map<w_t_n_, bool>
#define mw_t_n_b map<w_t_n_, bool>
#define u_mw_t_n_d unordered_map<w_t_n_, double>

#pragma region set
#define sT set<T>
#define ssT set<sT>
template <typename T, typename U>
bool belongs_to(const U& element, const T& container){
    for(auto i:container) if (i == element) return 1;
    return 0;
}
template <typename T, typename U>
bool subset_of(const U& s1, const T& s2){
    for(auto i:s1) if (!belongs_to(i, s2)) return 0;
    return 1;
}
template <typename T>
ssT power_set(const sT& container){
    ssT result;
    ulli n = container.size();
    n = pow(2, n);
    sT temp;
    result.insert(temp);
    for(ulli i=1; i<n; i++){
        temp.clear();
        ulli j = i;
        auto element = container.begin();
        while(j > 1){
            if(j % 2) temp.insert(*element);
            element++;
            j /= 2;
        }
        temp.insert(*element);
        result.insert(temp);
    }
    return result;
}
template <typename T>
sT set_difference(const sT& s1, const sT& s2){
    sT result = s1;
    for(auto &i:s2) result.erase(i);
    return result;
}
template <typename T>
sT set_union(const sT& s1, const sT& s2){
    sT result = s1;
    for(auto &i:s2) s1.insert(i);
    return result;
}
template <typename T>
ssT interlying_sets(const sT& s1, const sT& s2){
    ssT result = power_set(set_difference(s2, s1));
    for(auto &i:result) i = set_union(i, s1);
    return result;
}
template <typename T>
ssT maximal_proper_subsets(const sT& s1){
    ssT result;
    sT temp = s1;
    for(auto &i:s1){
        temp.erase(i);
        result.insert(temp);
        temp.insert(i);
    }
    return result;
}
#pragma endregion
// template <typename T, typename U>
// unsigned int binary_search_second(T element, vpTU container){
//     unsigned int middle, low = 0;
//     unsigned int high = container.size() - 1;
//     while(high - low > 1){
//         if(container[middle].first < element) low = middle;
//         else high = middle;
//     }
// }

void insertion_sort(vd& v1){
    unsigned int i, n = v1.size();
    for(unsigned int j=1; j<n; j++){
        i = j-1;
        double key = v1[j];
        while(i >= 0 && v1[i] > key){
            v1[i+1] = v1[i];
            i--;
        }
        v1[i+1] = key;
    }
}
class BST{
    BST* left;
    BST* right;
    public:
    double data;
    BST(double x=0): data(x){}
    void insert(double x){
        if(x > data){
            if(right) right->insert(x);
            else right = new BST(x);
        }
        else{
            if(left) left->insert(x);
            else left = new BST(x);
        }
    }
    BST(const vd& v1){
        if(v1.empty()) throw "building BST from empty array";
        data = v1[0];
        for(int i=1; i<v1.size(); i++){ insert(v1[i]);}
    }
    friend ostream& operator<<(ostream& os, const BST& obj){// Inorder tree walk
        if(obj.left) os << *(obj.left);
        os << obj.data << " ";
        if(obj.right) os << *(obj.right);
    }
    void print(unsigned int space = 0) const{
        for(unsigned int i=0; i<space; i++) cout << " ";
        cout << data << endl;
        if(left) left->print(space + 1);
        else cout << endl;
        if(right) right->print(space + 1);
        else cout << endl;
    }
};
class RBT: public BST{
    // double data;
    RBT* left;
    RBT* right;
    public:
    enum colour{black, red};
    colour col;// (false,0) for black; (true,1) for red
    void right_rotate(){
        if(!left) throw "right rotation on node with left=nullptr";
        swap(data, left->data);
        swap(left, right);
        swap(right->left, right->right);
        swap(left, right->right);
    }
    void left_rotate(){
        if(!right) throw "left rotation on node with right=nullptr";
        swap(data, right->data);
        swap(left, right);
        swap(left->right, left->left);
        swap(right, left->left);
    }
    unsigned int black_height() const{
        if(!left) return 1;
        return left->black_height() + 1 - left->col;// POTENTIAL ERROR
    }
    bool valid() const{
        if(left){
            if(left->col==1 && col==1) return false;
            if(!left->valid()) return false;
        }
        if(right){
            if(right->col==1 && col==1) return false;
            if(!right->valid()) return false;
            if(black_height() != right->black_height() + 1 - right->col) return false;
        }
        else if(black_height() != 1) return false;
        return true;
    }
    RBT(double x=0, colour col=black): BST(x), col(col){}
    bool insert(double x, RBT* p=nullptr){
        if(x > data){
            if(right){ if(right->insert(x, this)) return 1;}
            else right = new RBT(x, red);
        }
        else{
            if(left){ if(left->insert(x, this)) return 1;}
            else left = new RBT(x, red);
        }
        if(col == black) return 1;
        if(!p){
            col = black;
            return 0;
        }
        if(p->left!=this && p->right!=this) throw "p is not parent of THIS";
        RBT* sibling = (this==p->left)?(p->right):(p->left);
        if(sibling->col == red){
            col = sibling->col = black;
            p->col = red;
            return 0;
        }
        if(right && right->col == red){ left_rotate();}
        else if(!left || left->col==black)
            throw "both children have black colour but last RBT_insert returned 0";
        right_rotate();
        if(!p) throw "p=nullptr but col=red";
        if(this == p->left) p->right_rotate();
        else if(this == p->right) p->left_rotate();
        else throw "p is not parent of THIS";
        return 1;
    }
    RBT(const vd& v1){
        if(v1.empty()) throw "building RBT from empty array";
        data = v1[0];
        for(int i=1; i<v1.size(); i++){ insert(v1[i]);}
    }
    void print(unsigned int space = 0) const{
        for(unsigned int i=0; i<space; i++) cout << " ";
        cout << data << " " << col << endl;
        if(left) left->print(space + 1);
        else cout << endl;
        if(right) right->print(space + 1);
        else cout << endl;
    }
};
class OST: public RBT{
    OST* left;
    OST* right;
    public:
    unsigned int size;
    void right_rotate(){
        RBT::right_rotate();
        right->size == 1;
        if(right->left) right->size += right->left->size;
        if(right->right) right->size += right->right->size;
        size = 1 + right->size;
        if(left) size += left->size;
    }
    void left_rotate(){
        RBT::left_rotate();
        left->size == 1;
        if(left->left) left->size += left->left->size;
        if(left->right) left->size += left->right->size;
        size = 1 + left->size;
        if(right) size += right->size;
    }
    OST(double x=0, colour col=black): RBT(x, col), size(1){}
    const OST* select(unsigned int i) const{
        unsigned int k = left->size + 1;
        if(i == k) return this;
        if(i < k) return left->select(i);
        return right->select(i-k);
    }
    bool insert(double x, OST* p=nullptr){
        if(x > data){
            if(right){ 
                if(right->insert(x, this)){
                    size++;
                    return 1;
                }
            }
            else right = new OST(x, red);
        }
        else{
            if(left){
                if(left->insert(x, this)){
                    size++;
                    return 1;
                }
            }
            else left = new OST(x, red);
        }
        if(col == black){
            size++;
            return 1;
        }
        if(!p){
            size++;
            col = black;
            return 0;
        }
        if(p->left!=this && p->right!=this) throw "p is not parent of THIS";
        OST* sibling = (this==p->left)?(p->right):(p->left);
        if(sibling->col == red){
            size++;
            col = sibling->col = black;
            p->col = red;
            return 0;
        }
        if(right && right->col == red){ left_rotate();}
        else if(!left || left->col==black)
            throw "both children have black colour but last OST_insert returned 0";
        right_rotate();
        if(!p) throw "p=nullptr but col=red";
        if(this == p->left) p->right_rotate();
        else if(this == p->right) p->left_rotate();
        else throw "p is not parent of THIS";
        size++;
        return 1;
    }
    OST(const vd& v1){
        if(v1.empty()) throw "building OST from empty array";
        data = v1[0];
        for(int i=1; i<v1.size(); i++){ insert(v1[i]);}
    }
    void print(unsigned int space = 0) const{
        for(unsigned int i=0; i<space; i++) cout << " ";
        cout << data << " " << col << " " << size << endl;
        if(left) left->print(space + 1);
        else cout << endl;
        if(right) right->print(space + 1);
        else cout << endl;
    }
    bool valid() const{
        if(left && !left->valid()) return false;
        if(right && !right->valid()) return false;
        unsigned int temp = 1;
        if(left) temp += left->size;
        if(right) temp += right->size;
        if(temp != size) return false;
        if(left && left->col==1 && col==1) return false;
        if(right && right->col==1 && col==1) return false;
        if(right && black_height() != right->black_height() + 1 - right->col) return false;
        if(!right && black_height() != 1) return false;
        return true;
    }
};
class IT: public RBT{
    #define low data
    IT* left;
    IT* right;
    public:
    double high, m;// m is the max of high endpoints of all nodes of subtree rooted from there
    IT(double low=0, colour col=black, double high=0): RBT(low, col), high(high), m(high){}
    const IT* search(double l, double h) const{// POTENTIAL ERROR ABOVE
        if(l > high || h < low){
            if(left && l < left->m) return left->search(l, h);
            else if(right) return right->search(l, h);
            else return nullptr;
        }
        return this;
    }
    void left_rotate(){
        RBT::left_rotate();
        left->m = left->high;
        if(left->left) left->high = max(left->high, left->left->m);
        if(left->right) left->high = max(left->high, left->right->m);
        m = max(high, left->m);
        if(right) m = max(m, right->m);
    }
    void right_rotate(){
        RBT::right_rotate();
        right->m = right->high;
        if(right->right) right->high = max(right->high, right->right->m);
        if(right->left) right->high = max(right->high, right->left->m);
        m = max(high, right->m);
        if(left) m = max(m, left->m);
    }
    bool valid() const{
        if(left){
            if(left->col==1 && col==1) return false;
            if(!left->valid()) return false;
        }
        if(right){
            if(right->col==1 && col==1) return false;
            if(!right->valid()) return false;
            if(black_height() != right->black_height() + 1 - right->col) return false;
        }
        else if(black_height() != 1) return false;
        if(left){
            if(right){ if(m != max(high, left->m, right->m)) return false;}
            else if(m != max(high, left->m)) return false;
        } else{
            if(right){ if(m != max(high, right->m)) return false;}
            else if(m != high) return false;
        }
        return true;
    }
    bool insert(double l, double h, IT* p=nullptr){
        if(l > low){
            if(right){ 
                if(right->insert(l, h, this)){
                    m = max(m, right->m);
                    return 1;
                }
            }
            else right = new IT(l, red, h);
        }
        else{
            if(left){
                if(left->insert(l, h, this)){
                    m = max(m, left->m);
                    return 1;
                }
            }
            else left = new IT(l, red, h);
        }
        if(col == black){
            if(left) m = max(m, left->m);
            if(right) m = max(m, right->m);
            return 1;
        }
        if(!p){
            if(left) m = max(m, left->m);
            if(right) m = max(m, right->m);
            col = black;
            return 0;
        }
        if(p->left!=this && p->right!=this) throw "p is not parent of THIS";
        IT* sibling = (this==p->left)?(p->right):(p->left);
        if(sibling->col == red){
            if(left) m = max(m, left->m);
            if(right) m = max(m, right->m);
            col = sibling->col = black;
            p->col = red;
            return 0;
        }
        if(right && right->col == red){ left_rotate();}
        else if(!left || left->col==black)
            throw "both children have black colour but last OST_insert returned 0";
        right_rotate();
        if(!p) throw "p=nullptr but col=red";
        if(this == p->left) p->right_rotate();
        else if(this == p->right) p->left_rotate();
        else throw "p is not parent of THIS";
        return 1;
    }
    #undef low
};
class node{
    public:
    double data;
    sn_ neighbours;
};
class w_n{
    public:
    double data;
    vpw_n_d neighbours;
    w_n(){}
    w_n(const w_n& n1): data(n1.data), neighbours({}){}
    w_n_ connected(w_n_ n1, sw_n_ visited = {}){
        visited.insert(this);
        if(belongs_to(n1, neighbours)) return this;
        for(auto& vertex:neighbours){
            if(belongs_to(vertex, visited)) continue;
            w_n_ answer = vertex.first->connected(n1);
            if(answer) return answer;
        }
        return nullptr;
    }
};
class t_n{
    public:
    t_n_ parent;
    t_n(t_n_ n2 = nullptr): parent(n2){}
};
class w_t_n{
    public:
    pw_t_n_d parent;
    w_t_n(w_t_n_ n2 = nullptr, double weight = 0): parent({n2, weight}){} 
};
class w_t{
    public:
    sw_t_n_ vertices;
    // w_t(w_t_n_ n1 = nullptr): root(n1){}
    void insert(w_t_n_ n1, double weight){
        if(!n1) throw "weighted_tree::insert() has n1 = nullptr";
        if(!belongs_to(n1, vertices)) throw "weighted_tree::insert() has n1 not belonging to vertices";
        w_t_n_ n2 = new w_t_n(n1, weight);
        vertices.insert(n2);
    }
    bool remove(w_t_n_ n1){
        mw_t_n_b visited;
        for(auto& vertex: vertices) visited[vertex] = 0;
        for(auto& vertex: vertices){
            if(!vertex) throw "weighted_tree has nullptr as a vertex";
            if(visited[vertex]) continue;
            else visited[vertex] = 1;
            w_t_n_ n2 = vertex;
            while(n2->parent.first && n2->parent.first != n1){
                n2 = n2->parent.first;
                if(visited.find(n2) == visited.end()) throw "weighted_tree's vertex parent is not in vertices";
                else if(visited[n2]) break;
                else visited[n2] = 1;
            }
            if(n2->parent.first == n1){
                n2->parent = n1->parent;
                delete n1;// Warning! visited map has a dangling pointer
                return 1;
            }
        }
        return 0;
    }
    w_t_n_ find(pw_t_n_d p){
        for(auto& vertex: vertices) if(vertex->parent == p) return vertex;
        return nullptr;
    }
};
class weighted_graph{
    public:
    vw_n_ vertices;
    w_t Prim_array() const{
        double max_weight = 0;
        for(auto& vertex:vertices){
            for(auto& edge:vertex->neighbours) max_weight = max(max_weight, edge.second);
        }// max_weight set to infinity equivalent
        u_mw_n_d key;
        for(auto& vertex:vertices) key[vertex] = max_weight;// key map set
        key.begin()->second == 0;
        auto min_vertex = key.begin();
        // w_n_ tree_prev = new w_n(*(min_vertex->first));
        w_t answer;
        // bool counter = 0;
        while(!key.empty()){
            for(auto it=key.begin(); it!=key.end(); it++)
                if(it->second < min_vertex->second) min_vertex = it;
            weighted_node* curr = min_vertex->first;// min vertex found
            key.erase(min_vertex);
            w_n_ tree_prev = new w_t_n(*curr);// except for first iteration, new tree node created
            // else counter = 1;
            for(auto& vertex:curr->neighbours){
                for(auto& pwnd:key){
                    if(pwnd.first == vertex.first && vertex.second < pwnd.second){
                        pwnd.second = vertex.second;
                        w_n_ tree_curr = new w_n(*(vertex.first));
                        answer.insert(tree_curr, vertex.second, tree_prev);
                    }
                }
            }
        }
        return answer;
    }
    w_t Prim_heap() const{
        double max_weight = 0;
        for(auto& vertex:vertices){
            for(auto& edge:vertex->neighbours) max_weight = max(max_weight, edge.second);
        }// max_weight set to infinity equivalent
        m_mdw_n_ key;
        for(auto& vertex:vertices) key.insert({max_weight, vertex});// key map set
        key.begin()->first == 0;
        auto min_vertex = key.begin();
        w_n_ tree_prev = new w_n(*(min_vertex->second));
        w_t answer(tree_prev);
        bool counter = 0;
        while(!key.empty()){
            for(auto it=key.begin(); it!=key.end(); it++)
                if(it->first < min_vertex->first) min_vertex = it;
            weighted_node* curr = min_vertex->second;// min vertex found
            key.erase(min_vertex);
            if(counter) tree_prev = new w_n(*curr);// except for first iteration, new tree node created
            else counter = 1;
            for(auto& vertex:curr->neighbours){
                auto it=key.begin();
                while(it!=key.end()){
                    if(it->second == vertex.first && vertex.second < it->first){
                        key.insert({vertex.second, it->second});
                        it = key.erase(it);
                        w_n_ tree_curr = new w_n(*(vertex.first));
                        answer.insert(tree_curr, vertex.second, tree_prev);
                    } else it++;
                }
            }
        }
        return answer;
    }
    w_t Djikstra_array() const{
        long double max_weight = 0;
        for(auto& vertex:vertices){
            for(auto& edge:vertex->neighbours) max_weight += edge.second;
        }// max_weight set to infinity equivalent
        u_mw_n_d dist;
        for(auto& vertex:vertices) dist[vertex] = max_weight;// dist map set
        dist.begin()->second == 0;
        auto min_vertex = dist.begin();
        w_n_ tree_prev = new w_n(*(min_vertex->first));
        w_t answer(tree_prev);
        bool counter = 0;
        while(!dist.empty()){
            for(auto it=dist.begin(); it!=dist.end(); it++)
                if(it->second < min_vertex->second) min_vertex = it;
            weighted_node* curr = min_vertex->first;// min vertex found
            double curr_dist = min_vertex->second;// d[u]
            dist.erase(min_vertex);
            if(counter) tree_prev = new w_n(*curr);// except for first iteration, new tree node created
            else counter = 1;
            for(auto& vertex:curr->neighbours){
                for(auto& pwnd:dist){
                    if(pwnd.first == vertex.first && vertex.second + curr_dist < pwnd.second){
                        if(vertex.second < 0) throw "negative edge weight detected in Djikstra";
                        pwnd.second = vertex.second + curr_dist;
                        w_n_ tree_curr = new w_n(*(vertex.first));
                        answer.insert(tree_curr, vertex.second, tree_prev);
                    }
                }
            }
        }
        return answer;
    }
};

int main(){
    
    return 0;
}

// class tnode{
//     public:
//     double data;
//     tnode* left;
//     tnode* right;
//     tnode(double x): data(x){}
// };