// GOLD_MINING - Maximum Gold Collection with Distance Constraints
// Time limit per test: 1 second
// Memory limit per test: 256 megabytes
//
// Problem Description:
// The Kingdom ALPHA has n warehouses of gold located on a straight line 
// and numbered 1,2,...,n. Warehouse i has amount ai (ai is non-negative 
// integer) and is located at coordinate i (i=1,...,n). The King of ALPHA 
// opens a competition for hunters who are responsible to find a subset of 
// gold warehouses having largest total amount of gold with respect to the 
// condition that the distance between two selected warehouses must be 
// greater than or equal to L1 and less than or equal to L2.
//
// Input:
// Line 1 contains n, L1, and L2 (1 ≤ n ≤ 100000, 1 ≤ L1 ≤ L2 ≤ n)
// Line 2 contains n integers a1,a2,...,an
//
// Output:
// Contains only one single integer denoting the total amount of gold 
// of selected warehouses.
//
// Example
// Input
// 6 2 3
// 3 5 9 6 7 4
// Output
// 19

#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int maxx=100002;
int n,l1,l2;
ll a[maxx],f[maxx],ans,res,m1[maxx],m2[maxx];

// Fenwick Tree (Binary Indexed Tree) for range maximum queries
// update1: update from index to right
void update1(int u, ll v)
{
    int idx=u;
    while (idx<=n)
    {
        m1[idx]=max(m1[idx],v);
        idx+=idx & (-idx);  // Move to parent in Fenwick tree
    }
    m1[n+1]=max(m1[n+1],v);
}

// update2: update from index to left
void update2(int u, ll v)
{
    int idx=u;
    while (idx>=1)
    {
        m2[idx]=max(m2[idx],v);
        idx-=idx & (-idx);  // Move to parent in Fenwick tree
    }
     m2[0]=max(m2[0],v);
}
// Get parent node in Fenwick tree
int cha(int o,int p)
{
    if (p==2) {if (o-(o&(-o))<1) {return 0;} else  return o-(o & (-o));}
    if (p==1) {if (o+(o&(-o))>n) {return n+1;} else  return o+(o & (-o));}
}

// Query maximum in range [u, v]
void query(int u,int v)
{
    res=LONG_MIN;
    int j=u;
    // Query from left using m2
    while (cha(j,1)<=v)
    {
        res=max(res,m2[j]);
        j=cha(j,1);
    }
    j=v;
    // Query from right using m1
    while (cha(j,2)>=u)
    {
        res=max(res,m1[j]);
        j=cha(j,2);
    }
    res=max(res,f[j]);
}
void nhap()
{
    cin >>n>>l1>>l2;
    ans=LONG_MIN;
    
    // Initialize Fenwick trees with negative infinity
    for (int i=0;i<=maxx;i++)
    {
        m1[i]=LONG_MIN;
        m2[i]=LONG_MIN;
    }
    
    // Read input and initialize Fenwick trees
    for (int i=1;i<=n;i++)
    {
        cin >>a[i];
        update1(i,a[i]);
    }
    for (int i=n;i>=1;i--) update2(i,a[i]);

    // Dynamic Programming: f[i] = max gold collecting up to warehouse i
    for (int i=1;i<=n;i++)
    {
        f[i]=a[i];  // Start with just taking warehouse i
        if (i>l1)
        {
            // Query max f[j] where j in range [i-L2, i-L1]
            if (i-l2>0) {query(i-l2,i-l1);} else query(1,i-l1);
            f[i]=max(f[i],a[i]+res);  // Take warehouse i + best previous
            update1(i,f[i]);
            update2(i,f[i]);
        }
         ans=max(ans,f[i]);
    }
    cout <<ans<<endl;
}

int main()
{
    //freopen("test.inp","r",stdin);
    nhap();
    return 0;
}
