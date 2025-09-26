#include <iostream>
#include <stack>
#include <algorithm>
using namespace std;

int main(){
    string s, bomb; cin>>s>>bomb;
    char lastC=bomb[bomb.size()-1];
    stack<char> cs;
    for(int i=0;i<s.size();i++){
        if(s[i]==lastC){
            //string nowS=to_string(lastC);
            string nowS(1, lastC);
            for(int j=0;j<bomb.size()-1;j++){
                if(cs.empty()) break;
                char nowC=cs.top(); cs.pop();
                nowS+=nowC;
            }
            reverse(nowS.begin(), nowS.end());
            if(nowS==bomb) continue;
            else{
                //reverse(nowS.begin(), nowS.end());
                for(int j=0;j<nowS.size();j++) cs.push(nowS[j]);
            }
        }
        else cs.push(s[i]);
    }
    string answer="";
    while(!cs.empty()){
        char nowC=cs.top();
        cs.pop();
        answer+=nowC;
    }
    if(answer.size()==0) answer="FRULA";
    else reverse(answer.begin(), answer.end());
    cout<<answer;

    return 0;
}