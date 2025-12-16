#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>

using namespace std;

// Based on the Sparse Table & RMQ (Range Minimum Query) video of Errichto Algorithms
// How to find the minimum range inside a subtable
long long minimum_range_in_sparse(int Left, int Right, const vector<vector<long long>> &ST) {
    int length = Right - Left + 1;
    int k = 0;
    while ((1 << (k + 1)) <= length) {
        k++;
    }
    return min(ST[k][Left], ST[k][Right - (1 << k) + 1]);
}

int main(){

    int N, Q, num;
    cin >> N >> Q;
    vector<int>  numbers(N);

    // touple of Q routes
    vector<tuple<int, int, int>> route;    
    //prefix definition
    vector<long long> prefix(N+1);
    prefix[0] = 0;


    // read vector of N integer numbers
    for(int i = 0; i < N; i++){
        cin >> numbers[i];
    }
    // for Q times create triades
    for(int i = 0; i < Q; i++){
        int a, b, c;
        cin >> a >> b >> c;
        
        route.push_back(make_tuple(a,b,c));
    }

    // for (int x : numbers) {
    //     cout << x << " ";
    // }
    // cout << endl;
    // for(auto &it : route){
    //     cout << get<0>(it) << get<1>(it) << get<2>(it) << endl;
    // }

    // calculate the prefix sum for all positions
    for(int i = 1; i < N + 1; i++){
        prefix[i] = prefix[i-1] + numbers[i-1];
    }
    
    // ------- Create sparse table ------- //

    int size = N + 1;
    int LOG = 0;
    //find max power of 2 that fulfills the size
    while ((1 << LOG) <= size) LOG++;

    
    // ST[i][k] = min in the area [i, i + 2^k - 1] of prefix[]
    vector<vector<long long>> ST(LOG, vector<long long>(size));

    for (int i = 0; i < size; i++) {
        ST[0][i] = prefix[i];
    }

    for (int k = 1; k < LOG; k++) {
        int len = 1 << k;   
        for (int i = 0; i + len <= size; i++) {
            ST[k][i] = min(ST[k-1][i], ST[k-1][i + (len >> 1)]);
        }
    }


    // FINAL answer for Q queries
    for (int qi = 0; qi < Q; qi++) {

        int t, a, b;
        t = get<0>(route[qi]);
        a = get<1>(route[qi]);
        b = get<2>(route[qi]);

        // x = s-1 belongs to [t-b, t-a]
        int L = t - b ;
        int R = t - a ;

        // conditions
        if (L < 0) L = 0;
        if (R < 0) R = 0;
      

        long long minimum = minimum_range_in_sparse(L, R, ST);
        long long max_score = prefix[t] - minimum;

        cout << max_score << endl;
    }
}