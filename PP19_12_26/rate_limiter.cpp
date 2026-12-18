/*
- Build: Sliding-Window API Rate Limiter in C++ / Java / Python
- Input: Stream of (timestamp_sec, user_id)
- Rule: Allow max K requests per user in any rolling  . Output ALLOW or BLOCK for each request.
- Output: Share your GitHub repo / Gist link with at least 5 test cases (check exact boundary t=60 vs t=0 and multiple requests in the same second).

5 2
0 101
10 101
20 101
30 101
40 101

4 2
0 101
1 101
59 101
60 101

6 2
10 101
10 101
10 101
10 102
10 102
10 102

8 2
0 101
0 102
0 101
0 102
1 101
1 102
2 101
2 102

6 2
0 101
5 101
60 101
65 101
120 101
125 101

*/

#include<iostream>
#include<vector>
#include<unordered_map>
using namespace std;

int main(){
    int no_of_request;
    int k;

    cin>>no_of_request>>k;

    vector<pair<int,string>> stream;
    for(int i=0;i<no_of_request;i++){
        int sec;
        string user_id;
        cin>>sec>>user_id;
        stream.push_back({sec,user_id});
    }

    unordered_map<string,int> reqCount;
    int left=stream[0].first;
    int index=0;

    for(int i=0;i<no_of_request;i++){
        reqCount[stream[i].second]++;

        int t=stream[i].first;
        int currLeft=t-59;
        if(currLeft>0){
            while(index<no_of_request &&  left<currLeft){
                reqCount[stream[index].second]--;
                index++;
                left=stream[index].first;
            }
        }

        if(reqCount[stream[i].second]<=k){
            cout<<stream[i].first<<"  :  ACCEPTED"<<endl;
        }
        else{
            cout<<stream[i].first<<"  :  REJECTED"<<endl;
            reqCount[stream[i].second]--;
        }
    }
}