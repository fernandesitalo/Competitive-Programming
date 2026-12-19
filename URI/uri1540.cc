#include <bits/stdc++.h>
using namespace std;

// #define abre freopen("in","r",stdin);

int main(){

  // abre;

  int t;
  cin>>t;
  while(t--){
    int a1,a2,c1,c2;
    cin>>a1>>c1>>a2>>c2;

    a2 -= (a1);
    c2 -= c1;

    cout << (int)c2/a2 << "," << (int) ((c2/(double)a2  - (int)c2/a2)*100);

    if((int) ((c2/(double)a2  - (int)c2/a2)*100) < 10) cout << "0\n";
    else cout << "\n";

  }

  return 0;
}
