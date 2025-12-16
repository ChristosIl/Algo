#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

int main(){

    int N, Q, num;
    cin >> N >> Q;
    vector<int>  numbers(N);

    // touple of Q routes
    vector<tuple<int, int, int>> route;  

    for(int i = 0; i < N; i++){
        cin >> numbers[i];
    }
    // for Q times create triades
    for(int i = 0; i < Q; i++){
        int a, b, c;
        cin >> a >> b >> c;
        
        route.push_back(make_tuple(a,b,c));
    }

    for(int qi = 0; qi < Q; qi++){


        int t, a, b;
        t = get<0>(route[qi]);
        a = get<1>(route[qi]);
        b = get<2>(route[qi]);


        int s_min = max(1, t - b + 1);
        int s_max = t - a + 1;

        long long best = LLONG_MIN;

        for(int s = s_min; s <= s_max; s++){
            long long sum = 0;

            for(int i = s; i <= t; i++){
                sum = sum + numbers[i - 1];
            }

            if (sum > best) 
                best = sum;
        }

        cout << best << endl;
    }
}