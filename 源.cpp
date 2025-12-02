#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
struct Edge
{
    int to;
    int w;
    Edge(int t, int ww) :to(t), w(ww) {}
};
vector<vector<Edge>>key_edges;
vector<vector<int>>all_paths;
vector<int>current_path;
void dfs(int u)
{
    current_path.push_back(u);
    if (u == 1)
    {
        vector<int>path = current_path;
        reverse(path.begin(), path.end());
        all_paths.push_back(path);
        current_path.pop_back();
        return;
    }

    for (auto& e : key_edges[u])
    {
        dfs(e.to);
    }
    current_path.pop_back();
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<Edge>>adj(n + 1);
    vector<vector<Edge>>reverse_adj(n + 1);
    vector<int>in_degree(n + 1, 0);
    for (int i = 0;i < m;i++)
    {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        reverse_adj[b].emplace_back(a, c);
        in_degree[b]++;
    }
    vector<int>ve(n + 1, 0);
    vector<int>topo_order;
    queue<int>q;
    q.push(1);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        topo_order.push_back(u);
        for (auto& e : adj[u])
        {
            int v = e.to;
            int w = e.w;
            if (ve[v] < ve[u] + w)
            {
                ve[v] = ve[u] + w;
            }
            in_degree[v]--;
            if (in_degree[v] == 0)
            {
                q.push(v);
            }
        }
    }
    vector<int>vl(n + 1, ve[n]);
    reverse(topo_order.begin(), topo_order.end());
    for (int v : topo_order)
    {
        for (auto& e : reverse_adj[v])
        {
            int u = e.to;
            int w = e.w;
            if (vl[u] > vl[v] - w)
            {
                vl[u] = vl[v] - w;
            }
        }
    }
    key_edges.resize(n + 1);
    for (int u = 1;u <= n;u++)
    {
        for (auto& e : adj[u])
        {
            int v = e.to;
            int w = e.w;
            if (ve[u] == vl[u] && ve[v] == vl[v] && ve[u] + w == vl[v])
            {
                key_edges[v].emplace_back(u, w);
            }
        }
    }
    current_path.clear();
    all_paths.clear();
    dfs(n);
    for (auto& path : all_paths)
    {
        for (int i = 0;i < path.size();i++)
        {
            cout << path[i] << " ";
        }
        cout << endl;
    }
    return 0;
}