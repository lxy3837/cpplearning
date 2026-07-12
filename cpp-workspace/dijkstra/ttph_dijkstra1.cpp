#include<bits/stdc++.h>
using namespace std;

struct Edge {
    int to;   // 边的终点
    int w;    // 边的权重（道路长度）
    Edge(int t, int weight) : to(t), w(weight) {}
};

// 迪杰斯特拉算法：start为起点，需传入邻接表、距离、救援数、路径数、前驱节点、城市救援数数组
void dijkstra(int start, vector<vector<Edge>> &adj, vector<int> &dist, 
              vector<int> &rescue, vector<int> &cnt, vector<int> &pre, vector<int> &city_rescue) {
    int n = adj.size();
    // 优先队列：最小堆（存储<当前距离, 节点编号>），确保每次取距离最短的节点
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    // 初始化起点
    dist[start] = 0;
    rescue[start] = city_rescue[start];
    cnt[start] = 1;
    pq.push({0, start});
    
    while (!pq.empty()) {
        auto [cur_dist, u] = pq.top();
        pq.pop();
        
        // 若当前距离大于已知最短距离，跳过（已被更新过，无需处理）
        if (cur_dist > dist[u]) continue;
        
        // 遍历当前节点的所有邻接边
        for (auto &edge : adj[u]) {
            int v = edge.to;    // 邻接节点
            int w = edge.w;     // 边的权重
            int new_dist = cur_dist + w;  // 新路径距离
            
            // 情况1：新路径更短，更新所有信息
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                rescue[v] = rescue[u] + city_rescue[v];  // 累加救援数
                cnt[v] = cnt[u];  // 路径数继承自前驱
                pre[v] = u;       // 记录前驱节点
                pq.push({new_dist, v});  // 加入优先队列
            }
            // 情况2：新路径与当前最短距离相等
            else if (new_dist == dist[v]) {
                cnt[v] += cnt[u];  // 累加路径条数
                // 若新路径救援数更多，更新救援数和前驱
                if (rescue[u] + city_rescue[v] > rescue[v])
                {
                    rescue[v] = rescue[u] + city_rescue[v];
                    pre[v] = u;
                    pq.push({new_dist, v});
                }  
            }
        }
    }
}

int main() {
    int n, m, s, d;  // n城市数，m道路数，s起点，d终点
    cin >> n >> m >> s >> d;
    
    vector<int> city_rescue(n);  // 每个城市的救援队伍数量
    for (int i = 0; i < n; i++) {
        cin >> city_rescue[i];
    }
    
    vector<vector<Edge>> adj(n);  // 邻接表存储图
    for (int i = 0; i < m; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        adj[x].emplace_back(y, z);  // 无向图，双向加边
        adj[y].emplace_back(x, z);
    }
    
    // 初始化辅助数组
    vector<int> dist(n, 1e9);    // 距离数组（1e9替代INT_MAX避免溢出）
    vector<int> rescue(n, 0);    // 最多救援数数组
    vector<int> cnt(n, 0);       // 最短路径条数数组
    vector<int> pre(n, -1);      // 前驱节点数组（-1表示无前驱）
    
    // 执行迪杰斯特拉算法
    dijkstra(s, adj, dist, rescue, cnt, pre, city_rescue);
    
    // 回溯路径：从终点d反向找到起点s，再反转得到正序
    vector<int> path;
    int cur = d;
    while (cur != -1) {
        path.push_back(cur);
        cur = pre[cur];
    }
    reverse(path.begin(), path.end());
    
    // 输出结果
    cout << cnt[d] << " " << rescue[d] << endl;
    for (int i = 0; i < path.size(); i++) {
        if (i > 0) cout << " ";
        cout << path[i];
    }
    cout << endl;
    
    return 0;
}