class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<vector<int>>>adj(n);
        for(auto ele:roads)
        {
            adj[ele[0]].push_back({ele[1],ele[2]});
            adj[ele[1]].push_back({ele[0],ele[2]});
        }

        int mod=1e9 + 7;
        vector<long long>dis(n,LLONG_MAX);
        dis[0]=0;

        vector<long long>count(n,0);
        count[0]=1;

        using t=pair<long long,int>;
        priority_queue<t,vector<t>,greater<t>>pq;
        pq.push({0,0});

        while(pq.size())
        {
            long long dist=pq.top().first;
            int node=pq.top().second;

            pq.pop();
            if (dist > dis[node]) continue;
            for(auto ele:adj[node])
            {
                int adjNode=ele[0];
                int weight=ele[1];

                if(dist+weight==dis[adjNode])
                {
                    count[adjNode]=(count[adjNode] + count[node])%mod;
                }
                else if(dist+weight<dis[adjNode])
                {
                    pq.push({dist+weight,adjNode});
                    dis[adjNode]=dist+weight;
                    count[adjNode]=count[node];
                }
            }
        }

        return count[n-1];
    }
};