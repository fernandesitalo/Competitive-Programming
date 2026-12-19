#include <bits/stdc++.h>
using namespace std;

int pd[40];

int f(int x){
	
	if(x <= 1) return 1;
	
	if(pd[x] != -1) return pd[x];
	
	return pd[x] = f(x-1) + f(x-2) + 1;
}


int main(){
	int n,t;
	
	int fib[40];
	fib[1] = 0; fib[0] = 1;
	for(int i = 2; i <= 40 ; ++i) fib[i] = fib[i-1] + fib[i-2];  
	
	memset(pd,-1,sizeof pd);
	cin >> t;
	while(t--)cin>>n,printf("fib(%d) = %d calls = %d\n",n,f(n)-1,fib[n+1]);
	return 0;
}
