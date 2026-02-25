#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
//#include <string>
//#include <cctype>
using namespace std;
#define int long long
typedef long double ld;
const ld eps=1e-6;
 
void solve(){
	map<int, int> arr;
	int a, n;
	cin>>n;
	for(int i=0; i<n; i++){
		cin>>a;
		arr[a] = i;
	}
}

int32_t main() {
	int t;
	cin>>t;
	char useless = getchar();
	while(t--)solve();	
}

//     vector<int> org, sorted, copied;
// 	int n, a, score;
// 	cin>>n;
// 	for(int i=0; i<n; i++){
// 		cin>>a;
// 		org.push_back(a);
// 		sorted.push_back(a);
// 	}
// 	sort(sorted.begin(), sorted.end());
// 	for(int i=0; i<n; i++){
// 		copied.push_back(sorted[i]);
// 	}
// //	cout<<"OUTPUT:-"<<endl<<endl;
// 	/*
// 	cout<<"copied is ";
// 	for(int i=0; i<n; i++){
// 		cout<<copied[i]<<" ";
// 	}
// 	*/
// 	for(int i=0; i<n; i++){
// 		score = org[i];
// 		int j=0;
// 		while(score != sorted[j]) j++;
// 		sorted.erase(sorted.begin() + j);
// 	//    cout<<"j="<<j<<", sorted is ";
// 		j=0;
// 		/*
// 		for(int k=0; k<n; k++){
// 			cout<<sorted[k]<<" ";
// 		}
// 		cout<<endl;
// 		*/
// 		while ((score>=sorted[j])&&(j<n-1)){
// 	//		cout<<"score="<<score<<" and j="<<j<<endl;
// 			score += sorted[j];
// 			j++;
// 		}
// 		cout<<j<<" ";
// 		sorted.push_back(0);
// 		/*
// 		cout<<"size of sorted is "<<sorted.size()<<" copied is ";
// 		for(int i=0; i<n; i++){
// 			cout<<copied[i]<<" ";
// 		}
// 		*/
// 		for(int j=0; j<n; j++){
// 			sorted[j] = copied[j];
// 		}
// 		/*
// 		cout<<"sorted is ";
// 		for(int k=0; k<n; k++){
// 			cout<<sorted[k]<<" ";
// 		}
// 		*/
//	}
//	cout<<endl;


//  vector<int> org, copied, cumdif;
// 	int a, n;
// 	cin>>n;
// 	for(int i=0; i<n; i++){
// 		cin>>a;
// 		org.push_back(a);
// 		copied.push_back(a);
// 	}
// 	sort(copied.begin(), copied.end());
// 	cumdif.push_back(copied[0]);
// 	for(int i=1; i<n; i++){
// 		cumdif.push_back(copied[i] - copied[i-1]);
// 		copied[i] += copied[i - 1];
// 	}
// 	for(int i=n-1; i>0; i--){
// 		copied[i] -= copied[i-1];
// 	}
// 	/*
// 	cout<<"copied is";
// 	for(int i=0; i<n; i++){
// 		cout<<" "<<copied[i];
// 	}
// 	cout<<endl<<"cumdif is";
// 	for(int i=0; i<n; i++){
// 		cout<<" "<<cumdif[i];
// 	}
// 	cout << endl;
// 	*/
// 	for(int i=0; i<n; i++){
// //		int score = org[i];
// 		int j = 0;
// 		if(copied[0] == org[i]){
// 			if(j == n-1) {
// 				cout<<"0 ";
// 				break;
// 			}
// 			while(0 >= cumdif[j+1]){
// 				j++;
// 				if(j == n-1) break;
// 			}
// 			cout<<j<<" ";
// 			continue;
// 		}
// 		while(copied[j+1] != org[i]){
// 			if(org[i] >= cumdif[j+1]) j++;
// 			else break;
// 		}
// 		if(org[i] < cumdif[j+1]) {
// 			cout<<j<<" ";
// 			continue;
// 		}
// 		j++;
// 		while(j<n-1){
// 			if(0 >= cumdif[j+1]) j++;
// 			else break;
// 		}
// 		cout<<j<<" ";
// 	}
// 	cout<<endl;