#include<bits/stdc++.h>
using namespace std;
int const maxn = 1e5+100;
int main(){
	int a[maxn],n;
	cin>>n;
	set < int > LIS;
	set < int > :: iterator it;
	for(int i = 0; i < n ; ++i){
		LIS.insert(a[i]);
		it = LIS.upper_bound(a[i]);
		if(it != LIS.end())
			LIS.erase(it);
	}
	cout << LIS.size() << endl; 
	// size lis
}
