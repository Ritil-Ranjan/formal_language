#include <bits/stdc++.h>
using namespace std;
char useless;
#define RS useless = getchar();

class Solution {
  public:
    void New(char c, int index, vector<string>& old){
        vector<string> answer;
        auto it=old.begin();
        while(it!=old.end()){
            cout << "*it = " << *it << endl;
            if(it->size()<=index) it = old.erase(it);
            else if((*it)[index] != c) it = old.erase(it);
            else it++;
        }
        // cout << "New = {";
        // for(auto& str:old) cout << str << " ";
        // cout << "}"; RS
    }
    bool wordBreak(const string &s, vector<string> &dictionary) {
        // cout << "string s = " << s << endl << "dictionary = {";
        // for(auto& str:dictionary) cout << str << " ";
        // cout << "}"; RS
        if(s.empty()) return 1;
        for(auto& str:dictionary){
            bool counter = 1;
            for(int i=0; i<str.size(); i++){
                if(s.size() <= i || str[i] != s[i]){
                    counter = 0;
                    break;
                }
                if(counter && wordBreak(s.substr(i+1), dictionary)) return 1;
            }
        }
        return 0;
    }
};

int main(){
    string s = "abcd";
    vector<string> dict = {"ab", "bcd", "b", "a"};
    Solution sol;
    cout << endl << endl << sol.wordBreak(s, dict) << endl;
    return 0;
}