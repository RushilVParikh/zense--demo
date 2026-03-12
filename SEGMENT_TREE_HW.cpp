#include<bits/stdc++.h>
using namespace std;
vector<int> construct_ST(vector<int> &A,int n)
{
    vector<int> ST(2*n - 1);
    for(int i=n-1;i<2*n-1;i++)
    {
        ST[i]=i-n+1;
    }
    for(int i=n-2;i>=0;i--)
    {
        ST[i]=A[ST[2*i+1]]>A[ST[2*i+2]] ? ST[2*i+2] : ST[2*i+1];
    }
    return ST;
}
int FS(vector<int> &ST,vector<int> &A,int n,int ss,int se,int i,int l,int r,int X)
{
    if(ss==se) return ST[i];
    if(se<l || ss>r) return n;
    int m=(ss+se)/2;
    int m1=FS(ST,A,n,ss,m,2*i+1,l,r,X);
    if(A[ST[2*i+1]]<=X && m1<n) return m1; 
    return FS(ST,A,n,m+1,se,2*i+2,l,r,X);
}
int LS(vector<int> &ST,vector<int> &A,int n,int ss,int se,int i,int l,int r,int X)
{
    if(ss==se) return ST[i];
    if(se<l || ss>r) return n;
    int m=(ss+se)/2;
    int m1=n;
    if(A[ST[2*i+2]]<=X) m1=LS(ST,A,n,m+1,se,2*i+2,l,r,X);
    if(m1<n) return m1;
    return LS(ST,A,n,ss,m,2*i+1,l,r,X);
}
int update(vector<int> &ST,vector<int> &A,int n,int i,int X)
{
    i=i+n-1;
    ST[i]=X;
    int p=(i-1)/2;
    while(p>-1)
    {
        ST[p]=A[ST[2*p+1]]>A[ST[2*p+2]] ? ST[2*p+2] : ST[2*p+1];
        if(p) p=(p-1)/2;
        else p=-1;
    }
}
int FB(vector<vector<int>> &ST,vector<int> &A,vector<int> &B,int n,int l,int r,int X)
{
    return FS(ST[1],B,n,0,n-1,0,l,r,-X);
}
int LB(vector<vector<int>> &ST,vector<int> &A,vector<int> &B,int n,int l,int r,int X)
{
    return LS(ST[1],B,n,0,n-1,0,l,r,-X);
}
int main()
{
    int n,l,r,k,j,X;
    k=1;
    cin>>n;
    while(k<n) k=k*2;
    vector<int> A(k+1);
    vector<int> B(k+1);
    int i=0;
    for(;i<n;i++)
    {
        cin>>A[i];
        B[i]=-A[i];
    }
    while(i<=k)
    {
        A[i]=INT_MAX;
        B[i]=INT_MIN;
        i++;
    }
    n=k;
    vector<vector<int>> ST(2,vector<int> (2*n-1,0));
    ST[0]=construct_ST(A,k);
    ST[1]=construct_ST(B,k);

}

