#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll limite;
vector<ll>primes;
bitset<20000011> bs;
#define pb push_back

void sieve(ll LIM){
	limite = LIM+1;
	bs.set();
	bs[0] = bs[1] = 0;
	for(ll i = 2 ; i <= limite ; ++i){
		if(bs[i]){
			primes.pb(i);for(ll j = i*i ; j <= limite ; j+=i) bs[j] = 0;
		}
	}	
}

bool isPrime(ll N){
	if(limite >= N) return bs[N];
	
	ll raiz = sqrt(N);
	for(ll i = 0 ; primes[i] <= raiz ; ++i) if(N%primes[i] == 0) return false;
	return true;
}

ll numdiv(ll N){
	
	ll idx = 1,FP = primes[0],ans = 1;
	
	while(FP*FP<=N){
		ll power = 0;
		while(N%FP == 0){N /= FP;power++;}
		ans *= (power+1);
		FP = primes[idx++];
	}
	if(N!=1) ans *= 2;
	return ans;
}


int f(int n){
	int x = sqrt(n);
	return (x*x == n);
}


int main(){
	sieve(2000002);
	
	int memo[2000001];
	
	memo[0] = 0;
	memo[1] = 0;
	memo[2] = 1;
	
	for(int i = 2 ; i < 2000001 ; ++i){
		memo[i] = memo[i-1];
		if(isPrime(i)) memo[i]++;
		else if(f(i) && isPrime(numdiv(i))) memo[i]++; 
	}
	
	int n;
	
	while(scanf(" %d",&n) == 1){
		printf("%d\n",memo[n]);
	}
	
	return 0;
}


