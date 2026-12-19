#include <bits/stdc++.h>
using namespace std;
int b[10000];
int main(){
  int n,m;cin>>n>>m;
  for(int i = 0 ; i < m ; ++i){
    int x,y;cin>>x>>y;
    b[x] = b[y] = 1;
  }
  int i = 0;
  for(i = 1 ; i <= n && b[i] ; ++i);
  cout << n-1 << '\n';
  for(int j = 1 ; j <= n ; ++j){
    if(i!=j)cout << i << ' ' << j << '\n';
  }
  return 0;
}
