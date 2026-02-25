#include <bits/stdc++.h>
using namespace std;

#define mis map<int, string>
#define msi map<string, int>

string LCP(const string& str1, const string& str2){
    auto it1 = str1.begin();
    auto it2 = str2.begin();
    string answer;
    while(it1 != str1.end() & it2 != str2.end()){
        if(*it1 == *it2){
            answer.push_back(*it1);
            ++it1;
            ++it2;
        }else break;
    }
    return answer;
}

int LowestCommonAncestor(int N, int Root, string pos[], int val[], int A, int B){
    mis m1;
    msi m2;
    int temp1;
    string temp2;
    m2[""] = Root;
    m1[Root] = "";
    for(int i=0; i<N-1; ++i){
        m1[val[i]] = pos[i];
        m2[pos[i]] = val[i];
    }

    string str1 = m1[A];
    string str2 = m1[B];
    return m2[LCP(str1, str2)];
}
// works templat eke dformqt mai de
int main(){
    
    return 0;
}