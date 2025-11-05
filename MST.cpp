// MST - Minimum Spanning Tree
// Time limit per test: 1 second
// Memory limit per test: 256 megabytes
//
// Problem Description:
// Given an undirected connected graph G=(V,E) where V={1,...,N}.
// Each edge (u,v) ∈ E has weight w(u,v).
// Compute the minimum spanning tree of G.
//
// Input:
// Line 1: N and M (1 ≤ N,M ≤ 10^5) where N is the number of nodes 
// and M is the number of edges.
// Line i+1 (i=1,...,M): contains 3 positive integers u, v, and w 
// where w is the weight of edge (u,v)
//
// Output:
// Write the weight of the minimum spanning tree found.
//
// Example
// Input
// 5 8
// 1 2 1
// 1 3 4
// 1 5 1
// 2 4 2
// 2 5 1
// 3 4 3
// 3 5 3
// 4 5 2
// Output
// 7


#include <bits/stdc++.h>
#define ll long long
using namespace std;

int n,m;
vector<pair<int,int>> a[100011];  // adjacency list: {weight, neighbor}
bool ok[100011];  // visited flag

void nhap()
{
    cin>>n>>m;
    for (int i=1;i<=m;i++)
    {
        int x,y,z;
        cin>>x>>y>>z;
        a[x].push_back(make_pair(z,y));
        a[y].push_back(make_pair(z,x));
    }
}

// Prim's Algorithm with Priority Queue
void xuli()
{
    memset(ok,1,sizeof(ok));
    // Min-heap: {weight, vertex}
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
    
    // Start from vertex 1
    for(pair<int,int> i:a[1]) q.push(i);
    ok[1]=0;
    
    ll res=0,dem=0;
    while(!q.empty())
    {
        pair<int,int> v=q.top();
        q.pop();
        
        // Skip if vertex already visited
        if (ok[v.second]==0) continue;
        
        // Add edge to MST
        dem++;
        res+=v.first;
        int u=v.second;
        ok[u]=0;
        
        // Early termination when MST complete
        if (dem==n-1) break;
        
        // Add edges from newly added vertex
        for(pair<int,int> i:a[u])
            if(ok[i.second]) q.push(i);
    }
    cout<<res;
}
int main()
{
    nhap();
    //cout<<"--------------"<<endl;
    xuli();
    return 0;
}