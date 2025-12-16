#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;



int main(){

    int N, M;
    vector<pair<int, int>> segments;
    int s_i, f_i;

    int min_s = 2000000000;
    int max_f = 0;

    // Read the N and M
    cin >> N >> M ;

    for (int i = 0; i < M; i++){
        cin >> s_i >> f_i ;
        segments.push_back({s_i, f_i});   

        if (s_i < min_s) min_s = s_i;
        if (f_i > max_f) max_f = f_i;
    }   

    
    // We sort segments here
    sort(segments.begin(), segments.end());

//------ READING AND PRINTING
    // for(int i = 0; i<M; i++){
    // cout << segments[i].first << " " << segments[i].second << endl ;
    
    // }
    // cout << min_s << max_f << endl;
//-------

    if (N <= 1) {
        cout << 0 << endl;
        return 0;
    }


    //binary search
    long long lower_limit = 1; 
    long long  higher_limit = max_f - min_s;
    int answer = 0;

    while (lower_limit <= higher_limit){

        long long mid = (lower_limit + higher_limit) / 2; 

        //total stores
        long long count = 0;
        //place of the last store
        long long last = -2000000000;
        
        //iterate through the segments and change position of store greedy
        for (auto &it : segments){
            long long s = it.first;
            long long f = it.second;
            long long pos = 0;

            if (count == 0) pos = s;
            else pos = max(s, last + mid);

            if (pos > f) continue;

            long long can_here = 1 + (f-pos)/mid;
            count += can_here;
            last = pos + (can_here - 1) * mid;

            //No  point to continue. We break and change the min distance of placement
            if (count >= N) break;

        }

        //binary search mid limit changing
        if(count >= N){
            answer = mid;
            lower_limit = mid + 1;
        } else {
            higher_limit = mid - 1;
        }

    }
   
    cout << answer << endl;
    

    
}