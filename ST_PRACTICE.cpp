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
void update(vector<int> &ST,vector<int> &A,int n,int i,int X)
{
    i=i+n-1; // A[i]=X;
    A[ST[i]]=X;
    int p=(i-1)/2;
    while(p>-1)
    {
        if(A[ST[2*p+1]]>A[ST[2*p+2]]) ST[p]=ST[2*p+2];
        else ST[p]=ST[2*p+1];
        if(p) p=(p-1)/2;
        else p=-1;
    }
}
int RMQ1(vector<int> &ST,vector<int> &A,int n,int i,int ss,int se,int l,int r)
{
    if(l<=ss && se<=r)
    {
        return ST[i];
    }
    else if(l>se || r<ss)
    {
        return n;
    }
    else
    {
        int mid=(ss+se)/2;
        int a=RMQ1(ST,A,n,2*i+1,ss,mid,l,r);
        int b=RMQ1(ST,A,n,2*i+2,mid+1,se,l,r);
        return A[a]<A[b] ? a : b;
    }
}
int RMQ(vector<int> &ST,vector<int> &A,int n,int l,int r)
{
    if(l<0 || r>n-1 || l>r)
    {
        cout<<"Invalid Input"<<endl;
        return -1;
    }
    else return(RMQ1(ST,A,n,0,0,n-1,l,r));

}





int main()
{
    int n,l,r,k,j,X;
    k=1;
    cin>>n;
    while(k<n) k=k*2;
    vector<int> A(k+1);
    int i=0;
    for(;i<n;i++)
    {
        cin>>A[i];
    }
    while(i<=k)
    {
        A[i]=INT_MAX;
        i++;
    }
    n=k;
    vector<int> ST = construct_ST(A,k);
    cin>>j>>X;
    update(ST,A,k,j,X);
    cin>>l>>r;
    int ans=RMQ(ST,A,n,l,r);
    return 0;
}