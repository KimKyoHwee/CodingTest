#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int N,S, firstP=0, secondP=1, result=987654321;
int main(){
    cin>>N>>S;
    vector<int> inputs(N+1);
    inputs[0]=0;
    for(int i=1;i<=N;i++){
        int n; cin>>n;
        if(n>=S){
            result=1;
            cout<<result;
            return 0;
        }
        inputs[i]=inputs[i-1]+n;
    }
    for(int i=1;i<=N;i++){
        if(inputs[i]>=S){
            for(int j=max((i-result), firstP);j<i;j++){
                if((inputs[i]-inputs[j])>=S&&(i-j)<=result){
                    result=(i-j);
                    firstP=j;
                    continue;
                }
                else if((inputs[i]-inputs[j])<S) break;
            }
        }
    }
    if(result>=987654321) result=0;
    cout<<result;
    return 0;
}