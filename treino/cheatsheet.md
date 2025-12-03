### Vector
```cpp
vector<int> v;           // empty
vector<int> v(n);        // size n with default values (0)
vector<int> v(n, 5);     // size n with all values = 5
```

Operation |	Code |	Complexity
-|-|-
Push |	v.push_back(x); |	amortized O(1)
Pop |	v.pop_back(); |	O(1)
Access |	v[i] |	O(1)
Resize |	v.resize(n); |	O(n)
Sort| 	sort(v.begin(), v.end()); |	O(n log n)


Common patterns
```cpp
for (int x : v) cout << x;  // range loop
```
---
### pair<T1, T2>

#### When to use

Store 2 related values → coordinates, (value, index), (distance, node), etc.

Useful with sorting and priority queues.

```cpp
pair<int,int> p = {3, 4};
cout << p.first << " " << p.second;
```
---
### queue<T>

#### When to use

BFS

FIFO processing

Multi-source BFS

```cpp
queue<int> q;
q.push(x);
q.front();
q.pop();
q.empty();
```

Push/pop – O(1)
---
### priority_queue<T>

#### When to use

Dijkstra

Always extract the largest element by default.

Can be turned into a min-heap.

#### Max-Heap (default)
```cpp
priority_queue<int> pq;
pq.push(10);
pq.top();   // 10
pq.pop();
```

#### Min-Heap
```
priority_queue<int, vector<int>, greater<int>> pq;
```

#### With pairs (for Dijkstra)

```cpp
priority_queue<pair<int,int>,
               vector<pair<int,int>>,
               greater<pair<int,int>>> pq;
```
---
### Hash Maps

Use unordered_map<K,V>.

#### When to use

Fast average O(1) lookups.

Coordinate compression.

Frequency maps.

When keys are not small integers.

```cpp
unordered_map<int,int> mp;
mp[x]++;       // frequency
if (mp.count(x)) ...
```

Worst-case O(n), but rarely happens.

If heavy collisions → switch to map (balanced BST, O(log n)).

---

### Hash Sets

```cpp
unordered_set<int> st;
st.insert(x);
st.count(x);  // exists?
```

---

### How to Build a Graph in C++

In competitive programming, use adjacency lists with vectors:

#### Undirected Graph
```cpp
int n, m;
cin >> n >> m;
vector<vector<int>> g(n+1);

for(int i = 0; i < m; i++){
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
}
```

#### Directed Graph
```cpp
vector<vector<int>> g(n+1);
g[u].push_back(v);
```

#### Weighted Graph
```cpp
vector<vector<pair<int,int>>> g(n+1);

for(int i=0;i<m;i++){
    int u, v, w;
    cin >> u >> v >> w;
    g[u].push_back({v, w});
    g[v].push_back({u, w});   // omit if directed
}
```

--- 

### Common Graph Patterns

#### BFS
```cpp
queue<int> q;
vector<int> dist(n+1, -1);

q.push(start);
dist[start] = 0;

while(!q.empty()){
    int u = q.front(); q.pop();
    for(int v : g[u]){
        if(dist[v] == -1){
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
}
```

#### DFS
```cpp
vector<int> vis(n+1);

void dfs(int u){
    vis[u] = 1;
    for(int v : g[u])
        if(!vis[v])
            dfs(v);
}

Dijkstra (shortest path)
vector<int> dist(n+1, 1e9);
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

dist[start] = 0;
pq.push({0, start});

while(!pq.empty()){
    auto [d, u] = pq.top(); pq.pop();
    if(d != dist[u]) continue;

    for(auto [v, w] : g[u]){
        if(dist[v] > dist[u] + w){
            dist[v] = dist[u] + w;
            pq.push({dist[v], v});
        }
    }
}
```