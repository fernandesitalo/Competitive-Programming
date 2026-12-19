#include <bits/stdc++.h>
using namespace std;

int main(){

  // freopen("in","r",stdin);

  int t;
  cin>>t;
  while(t--){
    int a,aa,b,bb;
    scanf(" %d %*c %d",&a,&b);
    scanf(" %d %*c %d",&bb,&aa);

    // cout << a << "   " <<  b << " -- " <<  aa << "   " << bb << endl;

    int ta = a+aa;
    int tb = b + bb;

    if(ta == tb){
      if(b > aa ) cout << "Time 2\n";
      else if(aa > b)cout << "Time 1\n";
      else cout << "Penaltis\n";
      continue;
    }
    if(ta > tb) cout << "Time 1\n";
    else cout << "Time 2\n";
  }



  return 0;
}
