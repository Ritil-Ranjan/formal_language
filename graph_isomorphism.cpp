#include <bits/stdc++.h>
#include "unbounded.h"
using namespace std;
#define vN vector<Node>
#define vN_ vector<Node*>
#define vcN vector<const Node>

class Node{
    int data;
    vN_ neighbour;
    whole nbd() const{ return neighbour.size();}
    bool less(const Node& other, vcN& visited1, vcN& visited2) const{
        if(!nbd() && !other.nbd()) return this < &other;
        if(nbd() < other.nbd()) return true;
        if(nbd() > other.nbd()) return false;
        visited1.push_back(*this);
        visited2.push_back(other);
        
        for(whole i=0; i<visited1.size(); i++){
            if(visited1[(ull)i].less(visited2[(ull)i], visited1, visited2)){
                visited1.pop_back();
                visited2.pop_back();
                return true;
            }
            if(visited2[(ull)i].less(visited1[(ull)i], visited2, visited1)){
                visited1.pop_back();
                visited2.pop_back();
                return false;
            }
        }
        return false;
    }
    bool operator<(const Node& other) const{
        vcN visited1 = {};
        vcN visited2 = {};
        return this->less(other, visited1, visited2);
    }

};

class directed_graph{
    vN vertices;
    
};

int main(){
    
    return 0;
}