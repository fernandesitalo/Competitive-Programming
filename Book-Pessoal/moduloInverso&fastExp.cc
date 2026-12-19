#include <bits/stdc++.h>
using namespace std;

int const mod = 1e9+9;

long long fast_exp1(long long b,long long e){
	if(e == 0) return 1;
	if(e == 1) return b;
	
	long long temp = fast_exp1(b,e/2)%mod;
	
	if(e&1){
		return ( ((temp*temp)%mod) * b) % mod;
	}
	
	return ( temp * temp ) % mod;
}

long long fast_exp2(long long b,long long e){
	long long res = 1;
	
	// e = 6 .: 0b110 -> (b^4) * (b^2) * (b^0) = b^6
	
	while(e){
		if(e&1){
			res = (res*b)%mod; 
		}
		e >>= 1; // descola para direita
		b = (b*b)%mod;
	}
	
	return res;
}

int mov_inv(int value){
	return fast_exp2(value,mod-2);
}


int main(){
	//~ cout << fast_exp2(2,10) << endl;
	//~ return 0;
	int n = 100000000;
	while(n--){
		int x = rand()%100;
		int y = rand()%100;
		cout << (fast_exp1(x,y) ==  fast_exp2(x,y) ) << endl;
		
	}
	return 0;
}
