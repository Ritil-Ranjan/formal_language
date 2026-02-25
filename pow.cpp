#include <bits/stdc++.h>
using namespace std;
char useless;

template <typename T>
T pow2(T e1, double e2){
    T result;
    result.resize(e1.size());
    auto it1 = e1.begin();
    auto itr = result.begin();
    while(it1 != e1.end()){
        *itr = pow2(*it1, e2);
        itr++;
        it1++;
    }
    return result;
}

template <typename T>
T pow2(T e1, T e2){
    T result;
    result.resize(e1.size());
    auto it1 = e1.begin();
    auto it2 = e2.begin();
    auto itr = result.begin();
    while(it1 != e1.end()){
        *itr = pow2(*it1, *it2);
        itr++;
        it1++;
        it2++;
    }
    return result;
}
#define pow2 pow