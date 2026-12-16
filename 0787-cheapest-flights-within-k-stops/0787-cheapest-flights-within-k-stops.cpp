class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adj(n);
        for (int i = 0; i < flights.size(); i++) {
            adj[flights[i][0]].push_back({flights[i][1], flights[i][2]});
        }

        // {steps, {cost, node}}
        queue<pair<int, pair<int, int>>> q;
        q.push({0, {0, src}});

        vector<int> dist(n, 1e9);
        dist[src] = 0;

        while (!q.empty()) {
            int steps = q.front().first;
            int cost = q.front().second.first;
            int node = q.front().second.second;
            q.pop();

            // At most k stops means at most k + 1 flights (steps)
            if (steps > k) continue;

            for (auto& ele : adj[node]) {
                int nextNode = ele.first;
                int price = ele.second;

                if (cost + price < dist[nextNode]) {
                    dist[nextNode] = cost + price;
                    q.push({steps + 1, {dist[nextNode], nextNode}});
                }
            }
        }

        return dist[dst] == 1e9 ? -1 : dist[dst];
    }
};