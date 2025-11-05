// TSP - Traveling Salesman Problem
// Time limit per test: 1 second
// Memory limit per test: 256 megabytes
//
// Problem Description:
// A traveler starts from city 1 and wants to visit all other n-1 cities,
// visiting each city exactly once, then return to the starting city.
//
// Task: Given the travel costs between cities, help the traveler find 
// the tour with minimum total cost.
//
// Input:
// First line contains two positive integers n, m separated by space
// (n ≤ 20, m < 400)
//
// Next m lines, each contains three positive integers i, j, c
// (i,j ≤ n, c ≤ 10^6) representing the cost of traveling directly
// from city i to city j is c.
//
// Note: If the cost between city i and city j is not described,
// it means there is no direct route from i to j.
//
// Output:
// Print a single integer: the minimum tour cost found.
//
// Example
// InputCopy
// 2 2
// 1 2 3
// 2 1 2
// OutputCopy
// 5



#include <bits/stdc++.h>
#define ll long long
using namespace std;

int a[21][21],n,m,minn=INT_MAX,r;
ll luu[21][1<<20],res,t;

void nhap()
{
    cin >>n>>m;
    for (int i=1;i<=m;i++)
    {
        int x,y;
        cin >>x>>y>>a[x][y];
        minn=min(minn,a[x][y]);  // Track minimum edge for pruning
    }
}

// Backtracking with Branch and Bound optimization
// i: current city, s: bitmask of visited cities
void xuli(int i,int s)
{
    // Base case: all cities visited
    if (s==((1<<n)-1))
    {
        if (a[i][1]!=0) res=min(t+a[i][1],res);  // Return to start
        return;
    }
    
    // Try visiting each unvisited city
    for (int j=1;j<=n;j++)
        if (((s & (1<<(j-1)))==0) && a[i][j]!=0) {  // If city j not visited and reachable
            t+=a[i][j];
            r--;
            // Branch and Bound: prune if lower bound exceeds current best
            if (t+r*minn<res) xuli(j,s+ (1<<(j-1)));
            r++;
            t-=a[i][j];
        }
}
int main()
{
    memset(a,0,sizeof(a));
    nhap();
    memset(luu,-1,sizeof(luu));
    res=LONG_MAX;
    t=0;
    r=n-1;
    xuli(1,1);
    cout <<res<<endl;
    return 0;
}
