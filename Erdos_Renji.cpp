#include <bits/stdc++.h>
using namespace std;
#define sim 500
#define ulli unsigned long long int
char useless;

void printmatrix(int row, int col, const vector<vector<bool>>& a) {
    for(int i=0; i<row; i++){
        for(int j=0; j<col; j++){
            printf("%d ", static_cast<int>(a[i][j]));
        }
        printf("\n");
    }
}

int main() {
    random_device rd;
    mt19937 gen(rd());
    ulli n, k;
    double p;
    unsigned int num_cycle[sim];
    cout << "n = ";
    cin >> n;
    cout << "k = ";
    cin >> k;
    cout << "p = ";
    cin >> p;
    bernoulli_distribution dist(p); // p = 0.7 (70% chance of success)
    
    for(ulli i=0; i<sim; i++){
        ulli v[k];
        for(ulli j=0; j<k; j++) v[j] = j;

        vector<vector<bool>> adjacency(n, vector<bool>(n));
        for(ulli j=0; j<n; j++){
            for(ulli k=j+1; k<n; k++){
                adjacency[j][k] = dist(gen);
            }
        }
        for(ulli j=0; j<n; j++){
            for(ulli k=0; k<j; k++){
                adjacency[j][k] = adjacency[k][j];
            }
            adjacency[j][j] = 1;
        }
        // printmatrix(n, n, adjacency);

        num_cycle[i] = 0;
        while(v[0] != n){
            // for(ulli j=0; j<k; j++){
            //     cout << "v[" << j << "] = " << v[j] << ", ";
            // }
            bool counter = 0;
            if(adjacency[v[0]][v[k-1]])
                counter = 1;
                for(ulli j=1; j<k; j++){
                    if(!adjacency[v[j-1]][v[j]]){
                        counter = 0;
                        break;
                    }
                }
            if(counter) num_cycle[i]++;
            // cout << endl << "num_cycle[" << i << "] = " << num_cycle[i];
            // useless = getchar();
            ulli j = k-1;
            // for(ulli j=0; j<k; j++){
            //     cout << "v[" << j << "] = " << v[j] << ", ";
            // }
            // useless = getchar();
            if(j) while(v[j] == n-k+j) j--;
            v[j]++;
            while(j != (k-1)){
                v[j+1] = v[j] + 1;
                j++;
            }
            if(v[k-1] > n-1) break;
        }
        // for(ulli j=0; j<n; j++){
        //     for(ulli k=0; k<j; k++){
        //         cout << "adjacency[" << j << "][" << k << "] = " << adjacency[j][k] << ", ";
        //     }
        // }
        // cout << endl << "final num_cycle[" << i << "] = " << num_cycle[i] << endl;
        // useless = getchar();
    }

    long double mean = 0;
    for(ulli i=0; i<sim; i++) mean += (double)num_cycle[i]/sim;
    cout << endl << "mean = " << mean << endl;
    double variance = 0;
    for(ulli i=0; i<sim; i++) variance += (mean - num_cycle[i]) * (mean - num_cycle[i]) /sim;
    cout << endl << "variance = " << variance << endl;
}