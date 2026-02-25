#include <bits/stdc++.h>
using namespace std;
#define rational double
#define whole unsigned int
#define vr vector<rational>
#define vvr vector<vr>
#define mrw map<rational, whole>
#define vs vector<string>
#define vb vector<bool>
#define vvb vector<vb>

mrw value_counts(const vr& v1){
    mrw answer;
    for(auto& r:v1){
        if(answer.find(r) == answer.end()) answer[r] = 1;
        else answer[r]++;
    }
    return answer;
}
vb one_hot_helper(const whole& size, const whole& index = 0){
    if(index >= size) throw invalid_argument("one_hot_helper(size = "
        + to_string(size) + " index = " + to_string(index));
    vb answer(size);
    answer[index] = true;
    return answer;
}
vvb one_hot(const vs& v1){
    vvb answer;
    return answer;
}


int main(){
    
    return 0;
}