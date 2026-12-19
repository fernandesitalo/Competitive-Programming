#include <bits/stdc++.h>
using namespace std;



int main(){

  cout<< setprecision(10) << fixed;

  double ans = 1e20;
  int x,y,n,xi,yi,vi;
  cin>>x>>y;


  cin>>n;
  for(int i = 0 ; i < n ; ++i){
    cin>>xi>>yi>>vi;

    double dist  = hypot(xi-x,yi-y);

    // v = d/t
    // .: t = d/v

    ans = min(ans,dist/(double)vi);

  }
  cout << ans << endl;

  return 0;
}
