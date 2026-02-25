#include <iostream>
#include <map>
#include <algorithm>
#include <string>
using namespace std;
//#define int long long
typedef long double ld;
const ld eps=1e-6;
 
void solve(){
    long counter = 0;
    int length;
    cin>>length;
    string str;
    cin>>str;
	map <char, int> frequency;
    for(int i=0; i<length; i++){
        for(auto it=frequency.begin(); it!=frequency.end(); it++){
            if(str[i] == it->first) {
                (it->second)++;
                counter++;
                counter = counter % long(1e9 + 7);
                (it->second) = (it->second) % long(1e9 + 7);
            }
        }
        if(!counter) frequency[str[i]]=1;
        counter = 0;
    }
    counter = 1;
    for(auto it=frequency.begin(); it!=frequency.end(); it++){
        counter *= (1 + it->second);
        counter = counter % long(1e9 + 7);
//        cout<<counter<<endl;
    }
    counter--;
    cout<<counter<<endl;
}
 
int32_t main() {
	int t;
	cin>>t;
	while(t--)solve();	
}