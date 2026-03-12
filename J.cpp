#include<bits/stdc++.h>
using namespace std;
int main()
{
    
        long long n;
        cin>>n;
        long long a;
        long long sum=0;
        
        while(n!=1)
        {
            sum+=n;
            long long b=1;
            for(long long j=2;j*j<=n;j++)
            {
                if(n%j==0)
                {
                    b=n/j;
                    a=j;
                    break;
                }
            }
            n=b;
        }
        sum+=1;
        cout<<sum<<endl;
    return 0;
}