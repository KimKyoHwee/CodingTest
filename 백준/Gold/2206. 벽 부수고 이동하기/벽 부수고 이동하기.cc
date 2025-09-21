#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
int N,M, result=987654321;
int moveY[4]={-1,1,0,0}, moveX[4]={0,0,-1,1};

struct Point{
    int y,x,wall,turn;
    bool operator<(const Point& other) const {
        if(turn==other.turn) return wall>other.wall;
        else return turn>other.turn;
    }
};
Point makePoint(int y, int x, int wall, int turn){
    Point point;
    point.y=y; point.x=x; point.wall=wall, point.turn=turn;
    return point;
}
int main(){
    cin>>N>>M;
    vector<vector<int>> board(N,vector<int>(M));
    vector<vector<vector<bool>>> visited(
        N, vector<vector<bool>>(M, vector<bool>(2, false))
    );
    for(int i=0;i<N;i++){
        string s; cin>>s;
        for(int j=0;j<M;j++) board[i][j]=s[j]-'0';
    }
    priority_queue<Point> pq;
    pq.push(makePoint(0,0,0,1));
    visited[0][0][0]=true;
    while(!pq.empty()){
        Point nowPoint=pq.top(); pq.pop();
        if(nowPoint.y==(N-1)&&nowPoint.x==(M-1)){
            result=nowPoint.turn;
            break;
        }
        for(int i=0;i<4;i++){
            int nextY=nowPoint.y+moveY[i];
            int nextX=nowPoint.x+moveX[i];
            if(nextY<0||nextY>=N||nextX<0||nextX>=M) continue;
            if(board[nextY][nextX]==0) {
                if(visited[nextY][nextX][nowPoint.wall]) continue;
                pq.push(makePoint(nextY,nextX, nowPoint.wall, nowPoint.turn+1));
                visited[nextY][nextX][nowPoint.wall]=true;
            }
            else if(nowPoint.wall==0) {
                if(visited[nextY][nextX][1]) continue;
                pq.push(makePoint(nextY, nextX, nowPoint.wall+1, nowPoint.turn+1));
                visited[nextY][nextX][1]=true;
            }
        }
    }
    if(result>900000000) result=-1;
    cout<<result;
    return 0;
}