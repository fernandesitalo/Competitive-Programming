#include <bits/stdc++.h>
using namespace std;

#define abre freopen("in","r",stdin);

int main(){

  // abre;
  int n,v;

  while(cin>>n>>v,n||v){

    bool ok = false;

    for(int i = 1 ; i <= v && !ok ; ++i){

      int b = 0;

      for(int c = i ; c >= 1 && !ok ; --c){

        for(int k = 1  ; k <= c && !ok ; k++){
          b += c;
          if(b == n){
            ok = true;
          }

        }
      }
    }
    if(ok) cout << "possivel\n";
    else cout << "impossivel\n";
  }

  return 0;
}
