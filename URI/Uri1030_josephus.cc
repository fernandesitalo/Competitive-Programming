#include <bits/stdc++.h>
using namespace std;
#define pb push_back


int f(int n,int k){ // n qtd de pessoas, k e o salto...
	
	vector<int> r;
	for(int i = 1 ; i <= n ; ++i) r.pb(i);

	int at = 0;
	
	while(r.size() > 1){
		int kill = (at + k%(r.size()))%(r.size());
		//~ cerr << r[kill] <<endl;
		r.erase(r.begin() + kill);
		at = kill;
	}
	return r[0];
}





int main(){
	
	int t,n,k,ct=1;
	for(cin>>t;t--;){
		cin>>n>>k;
		cout << "Case "<<ct++<<": "<<f(n,k-1)<<endl;
	}
	return 0;
}
