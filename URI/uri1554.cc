#include <bits/stdc++.h>
using namespace std;



int main(){
  freopen("in","r",stdin);
  int t;
  cin>>t;

  while(t--){
    int n;
    cin>>n;
    double x,y,xi,yi;
    cin>>x>>y;
    double dans = 1e18;
    int idx = 0;
    for(int i = 0 ; i < n ; ++i){
      cin>>xi>>yi;
      double d = hypot(xi-x,yi-y);
      if(d < dans){
        idx = i+1;
        dans = d;
      }
    }
    cout << idx << endl;

  }
  return 0;
}
