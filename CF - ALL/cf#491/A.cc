#include <bits/stdc++.h>
using namespace std;

int main(){
  int n,a,c,b; cin>>a>>b>>c>>n;
  int ans =  n - (a+b-c);
  if(ans > 0 && a >= c && b >= c) cout << ans <<'\n';
  else cout << -1 << '\n';
  return 0;
}
