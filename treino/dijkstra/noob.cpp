#include <stdio.h>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define MAX_G 1000000
#define INF 999

vector<vector<pair<int, int>>> g(MAX_G);
vector<int> dist(MAX_G, INF);
vector<int> parent(MAX_G, INF);
vector<bool> visited(MAX_G, false);

int getNearest(int graphSize){
    int minValue = INF;
    int minIndex = -1;

    printf("getNearest()\n");
    for(int i = 0; i < graphSize; i++){
        if(visited[i]) continue;

        printf("i = %d, dist[i] = %d, minValue = %d\n", i, dist[i], minValue);

        if(minValue > dist[i]){
            minValue = dist[i];
            minIndex = i;
        }
    }

    return minIndex;
}

void dijkstra(int start, int graphSize){
    dist[start] = 0;
    parent[start] = -1;
    
    for(int i = 0; i < graphSize; i++){
        int nearest = getNearest(graphSize);

        if(nearest == -1) break;

        visited[nearest] = true;

        printf("%d is the nearest\n",nearest);
        printf("===================\n");
        for(auto &edge : g[nearest]){
            int adj = edge.first;
            int weight = edge.second;

            int newDistance = dist[nearest] + weight;

            printf(
                "nearest = %d\n adj = %d\n weight = %d\n dist[nearest] = %d\n newDistance = %d\n  dist[adj] = %d\n\n",
                nearest, adj, weight,dist[nearest], newDistance,  dist[adj]
            );

            if(newDistance < dist[adj]){
                printf("atualizando distancia ate nodo %d = %d\n", adj, newDistance);
                dist[adj] = newDistance;
                parent[adj] = nearest;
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