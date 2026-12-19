#include <bits/stdc++.h>
using namespace std;

char m[100][100];

int main(){
  int n;cin>>n;
  while(n--){
    int k,j; cin>>k>>j;

    int xj,yj,xf,yf;

    for(int i = 0 ; i < j ; ++i){
      string s;cin>>s;
      for(int k = 0 ; s[k] ; ++k){
        m[i][k] = s[k];

        if(s[k] == 'J'){
          xj = k;
          yj = i;
        }
        if(s[k] == 'F'){
          xf = k;
          yf = i;
        }
      }
    }

    int ex = hypot((xf-xj)*10,(yf-yj)*10);

    int ans = k/pow(0.99,ex);

    cout << ans << " dBs\n";
  }

}
