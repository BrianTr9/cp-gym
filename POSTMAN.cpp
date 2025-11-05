// POSTMAN - Package Delivery Problem
// Time limit per test: 1 second
// Memory limit per test: 256 megabytes
//
// Problem Description:
// Package delivery is an important job in e-commerce, a rapidly growing 
// field today. We consider the work of a delivery employee of Company XYZ 
// that specializes in online sales. The delivery employee needs to deliver 
// packages (packed in boxes of the same size) to customers whose addresses 
// are on an avenue in the form of a straight line.
//
// The delivery employee receives packages at the company headquarters at 
// position x = 0, and needs to deliver to n customers, numbered from 1 to n.
// Let xi and mi be the position of customer i and the number of packages 
// to be delivered to this customer. Since the packages are quite bulky, 
// each delivery trip the employee can only carry at most k packages.
//
// The delivery employee starts from headquarters, picks up a number (not 
// exceeding k) of packages and moves along the avenue to deliver to customers.
// When all carried packages are delivered, the employee returns to headquarters
// and repeats the above work until all packages are delivered to customers.
// After completing the delivery work, the employee must return to headquarters
// to submit all signed delivery invoices to the accounting department. 
// Assumption: the employee's moving speed is 1 distance unit per time unit.
// The time to receive goods at headquarters and the time to hand over goods 
// to customers are considered to be 0.
//
// Task: Assuming the time when the delivery employee starts work is 0,
// help the employee find a way to complete the work described above 
// at the earliest time.
//
// Input:
// First line contains two positive integers separated by space: n and k
// (n ≤ 1000; k ≤ 10^7).
//
// Line i among the next n lines contains two integers separated by space:
// xi (|xi| ≤ 10^7) and mi (1 ≤ mi ≤ 10^7)
//
// Output:
// Print one integer: the earliest time the delivery person can complete their task.
//
// Input
// 4 10
// -7 5
// -2 3
// 5 7
// 9 5
// Output
// 42

#include <bits/stdc++.h>
using namespace std;

int n,k,i,da,dd,kk;
int a[1001],ma[1001],md[1001],d[1001];
void qs(int o[1001],int p[1001],int l,int r)
{
    int t=o[(l+r) / 2];
    int j=l;
    int k=r;
    while (j<=k)
    {
        while (o[j]<t) j++;
        while (o[k]>t) k--;
        if (j<=k)
        {
            int tam=o[j];
            o[j]=o[k];
            o[k]=tam;
            tam=p[j];
            p[j]=p[k];
            p[k]=tam;
            j++;k--;
        }
    }
    if(l<k) qs(o,p,l,k);
    if(j<r) qs(o,p,j,r);
}
void nhap()
{
   cin >>n>>k;
   da=0;dd=0;
   for (i=1;i<=n;i++)
   {
       int x,y;
       cin >>x>>y;
       if (x>0)
       {
           dd++;
           d[dd]=x;
           md[dd]=y;
       } else
       {
           da++;
           a[da]=x;
           ma[da]=y;
       }
   }
   qs(a,ma,1,da);
   qs(d,md,1,dd);
}
void xuli()
{
    kk=k;
    long long res=0;
    while (dd)
    {
        res+=d[dd]*2;
        while (kk)
        {
            if (kk>=md[dd])
            {
                kk-=md[dd];
                dd--;
            } else
            {
                md[dd]-=kk;
                kk=0;
            }
            if (dd==0) break;
        }
        kk=k;
    }
    kk=k;
    int j=1;
    while (j<=da)
    {
        res+=abs(a[j]*2);
        while (kk)
        {
            if (kk>=ma[j])
            {
                kk-=ma[j];
                j++;
            } else
            {
                ma[j]-=kk;
                kk=0;
            }
            if (j>da) break;
        }
        kk=k;
    }
    cout <<res;
}
int main()
{
    nhap();
    xuli();
    return 0;
}
