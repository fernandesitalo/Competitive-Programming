#include<bits/stdc++.h>
using namespace std;


int t[400];

int main(){

  int n,a; cin>>n>>a;

  for(int i = 1 ; i <= n ; ++i){
    cin>>t[i+100];
  }

  int ans = (t[100+a]);
  for(int i = 1 ; i <= 100 ; ++i){
    if(t[(100+a)+i] && t[(100+a)-i]){
      ans += 2;
    }else if((a+i <= n && a-i <= 0 && t[100+a+i] == 1) || (a+i > n && a-i > 0 && t[100+a-i] == 1)) ans++;
  }
  cout << ans << '\n';
  return 0;
}
