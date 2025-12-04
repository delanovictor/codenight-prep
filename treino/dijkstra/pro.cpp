#include <stdio.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

#define MAX_G 1000000
#define INF 999

vector<vector<pair<int, int>>> g(MAX_G);
vector<int> dist(MAX_G, INF);
vector<int> parent(MAX_G, INF);
vector<bool> visited(MAX_G, false);

void dijkstra(int start, int graphSize){
    dist[start] = 0;
    parent[start] = -1;
    
    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    pq.push({0, start});

    while(!pq.empty()){
        auto [d, u] = pq.top();

        pq.pop();

        if(visited[u]) continue;

        visited[u] = true;

        for(auto &edge : g[u]) {
            int adj = edge.first;
            int distToAdj = edge.second;

            int newDist = dist[u] + distToAdj;

            if(newDist < dist[adj]){
                dist[adj] = newDist;
                parent[adj] = u;
                pq.push({newDist, adj});
            }

        }
    }
}

vector<int> reconstructPath(int start, int end) {
    vector<int> path;

    if (dist[end] == INF)
        return path;

    for (int v = end; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());
    return path;
}

int main(int argc, char** argv){
    int in, out, n;

    int maxNode = 0;

    cin >> in >> out >> n;
    
    cout << "in,out,n\n";
    cout << in << "," << out << "," << n << "," << '\n';

    for(int i = 0; i < n; i++){
        int a, b, c;
        cin >> a >> b >> c;
        cout << a << "=>" << b << "(" << c << ")" << '\n';

        g[a].push_back({b, c});

        maxNode = max(maxNode, max(a, b));
    }

    printf("Graph has %d nodes\n", maxNode);

    int graphSize = maxNode + 1;

    dijkstra(in, graphSize);

    for(int i = 0; i < graphSize; i++){
        printf("dist[%d] = %d\n", i, dist[i]);
    }

    vector<int> path = reconstructPath(in, out);

    cout << "Path from " << in << " to " << out << ": ";

    if (path.empty()) cout << "No path.\n";
    else {
        for (int v : path) cout << v << " ";
        cout << '\n';
    }

    // display(n); 

    return 0;
}