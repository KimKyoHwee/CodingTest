#include <string>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

struct Node {
    string end;
    bool visited;

    bool operator<(const Node& other) const {
        return end < other.end;
    }
};

int N;
map<string, vector<Node>> route;

bool dfs(vector<string>& currentRoute, const string& current, int usedCount) {
    // 모든 항공권을 사용한 경우
    if (usedCount == N) {
        return true;
    }

    // 현재 공항에서 출발하는 항공권이 없는 경우
    auto routeIter = route.find(current);

    if (routeIter == route.end()) {
        return false;
    }

    vector<Node>& nextNodes = routeIter->second;

    for (int i = 0; i < static_cast<int>(nextNodes.size()); ++i) {
        if (nextNodes[i].visited) {
            continue;
        }

        // 재귀 호출 중 참조가 영향을 받을 수 있으므로 목적지를 미리 복사
        string nextAirport = nextNodes[i].end;

        nextNodes[i].visited = true;
        currentRoute.push_back(nextAirport);

        if (dfs(currentRoute, nextAirport, usedCount + 1)) {
            return true;
        }

        // 해당 경로로 모든 항공권을 사용할 수 없으면 복구
        currentRoute.pop_back();
        nextNodes[i].visited = false;
    }

    return false;
}

vector<string> solution(vector<vector<string>> tickets) {
    // 전역 변수 초기화
    route.clear();
    N = static_cast<int>(tickets.size());

    // 항공권 저장
    for (const vector<string>& ticket : tickets) {
        const string& start = ticket[0];
        const string& end = ticket[1];

        route[start].push_back({end, false});
    }

    // 목적지를 알파벳순으로 정렬
    for (auto& entry : route) {
        vector<Node>& destinations = entry.second;

        sort(destinations.begin(), destinations.end());
    }

    vector<string> answer;
    answer.push_back("ICN");

    if (!dfs(answer, "ICN", 0)) {
        return {};
    }

    return answer;
}