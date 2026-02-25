#define mTU map <T, U>
#define sT set <T>

template <typename T, typename U>
class map2 : public mTU{
    public:
    using mTU::map;

    sT keys(){
        sT result;
        for(auto &i:(*this)) result.insert(i.first);
        return result;
    }

    void display(){
        for(auto &i:(*this)){
            cout << i.first->value << " -> " << i.second << endl;
        }
    }

    friend ostream& operator<<(ostream& os, const map2& obj) {
        for(auto &i:obj){
            os << i.first << " -> " << i.second << endl; 
        }
        return os;
    }

    map2 <U,T> invert(){
        map2 <U,T> result;
        for(auto &i:(*this)) result[i.second] = i.first;
        return result;
    }
};

#define map map2