#include <bits/stdc++.h>
using namespace std;

typedef long long ll;


// n elementos combinados p a p
ll Comb(ll n, ll p){ 
	ll c = 1;
	// n! / (n-p)!p! --> vamos iterando ate o maior (n-p,p)
	ll ma = max(p,n-p);
	for(ll i = n ; i > ma ; --i){
		c =  (c * i) / (n-i+1);
	}
	return c;
}


int const maxn = 1000;
ll memo[maxn][maxn];

ll C(int n, int p){
	// casos bases da combinacao n!/(n-p)!p!

	if(n == p || p == 0) return 1; 
	if(p == 1 || p == n-1) return n;
	
	ll &r = memo[n][p];
	if(r != -1) return r;
	return r = C(n-1,p-1) + C(n-1,p); // pega linha de cima
}


int main(){
	return 0;
}
