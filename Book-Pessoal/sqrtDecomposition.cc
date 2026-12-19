/*
 *  sqrt simples - soma de um intervalo
 * 	consulta em sqrt(N)
 * 	complexidade Q*sqrt(N), N - entrada, Q - numero de consultas 
 * 
 */

#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;
int const sqmaxn = sqrt(1e5) + 10;

int arr[maxn];
int block[sqmaxn];

// this code is sum of interval

int main(){
	
	//~ freopen("in","r",stdin);
	cin.sync_with_stdio(0),cin.tie(0);
	
	int n;
	cin>>n; // size of input
	
	int sq = sqrt(n);
	
	for(int i = 0 ; i < n ; ++i){
		 cin>>arr[i];
		 block[i/sq] += arr[i];
	 }
	
	
	int nqry; // qnt of queries
	cin >> nqry;
	
	for(int i = 0 ; i < nqry ; ++i){
		
		int l,r,ans = 0;
		cin>>l>>r;
		
		if(l > r) swap(l,r);
		
		l--,r--;
		
		int bl = l/sq; // left block
		int br = r/sq; // right block
		
		if(bl == br){
			for(int i = l ; i <= r ; ++i) ans += arr[i];
			
		}else{
			for(int i = (bl+1)*sq - 1; i >= l ; --i){
				ans += arr[i];
			}	
			for(int i = bl+1 ; i < br ; ++i){
				ans += block[i];
			}
			for(int i = br*sq ; r >= i ; ++i){
				ans += arr[i];
			}
		}
		
		cout << ans << '\n';
	}
	
	return 0;
}
