#include<vector>
#include <algorithm>
#include <queue>
#include <iostream>
using namespace std;
int moveY[4] = {0,0,1,-1};
int moveX[4] = {1,-1,0,0};
int lastY, lastX;
struct Point{
    int x,y,weight;
};
Point makePoint(int x, int y, int weight){
    Point point;
    point.x=x;
    point.y=y;
    point.weight=weight;
    return point;
}
struct cmp{
    bool operator()(Point a, Point b){
        return a.weight>b.weight;
    }
};

int solution(vector<vector<int> > maps)
{
    
    lastY=maps.size()-1;
    lastX=maps[0].size()-1;
    vector<vector<bool>> visited(maps.size(), vector<bool>(maps[0].size(), false));
    int startY=0, startX=0;
    priority_queue<Point, vector<Point>, cmp> pq;
    pq.push(makePoint(startX, startY, 1));
    visited[startY][startX]=true;
    if (lastY == 0 && lastX == 0) {
        return maps[0][0] == 1 ? 1 : -1;
    }
    while(!pq.empty()){
        Point nowPoint=pq.top(); pq.pop();
        int nowY=nowPoint.y; int nowX=nowPoint.x; int nowWeight=nowPoint.weight;
        //cout<<nowY<<", "<<nowX<<"\n";
        for(int i=0;i<4;i++){
            int nextY=nowY+moveY[i];
            int nextX=nowX+moveX[i];
            if(nextY<0||nextY>=maps.size()||nextX<0||nextX>=maps[0].size()) continue;
            if(visited[nextY][nextX]) continue;
            if(maps[nextY][nextX]==0) continue;
            if(nextY==lastY&&nextX==lastX) return nowWeight+1;
            pq.push(makePoint(nextX, nextY, nowWeight+1));
            visited[nextY][nextX]=true;
        }
    }
    return -1;
    
}