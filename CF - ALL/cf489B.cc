#include <bits/stdc++.h>
using namespace  std;

int b[110],g[110],ans,n,m;


int main(){
  freopen("in","r",stdin);

  cin>>n;
  for(int i = 0 ; i < n ; ++i) cin>>b[i];
  cin>>m;
  for(int i = 0 ; i < m ; ++i) cin>>g[i];

  sort(b,b+n),sort(g,g+m);
  ans = 0;
  for(int i = 0 ; i < n ; ++i){
    for(int j = 0 ; j < m ; ++j){

      if(abs(b[i]-g[j]) <= 1){
        g[j] = INT_MAX;
        ans++;
        j = m;
      }
    }
  }

  cout << ans << endl;
  return 0;
}
