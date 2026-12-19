#include <bits/stdc++.h>
using namespace std;

int v[3100],n,q;

// double F(int troca){
  // if(troca == 1) return 1.0;
  // if(troca <= 0) return 0.0;
  // return F(troca-1)*0.5 + F(troca+1)*0.5 + 1 + 1  ;
// }

int main(){

  cin>>n;
  for(int i = 0 ; i <n ; ++i) cin>>v[i];
  q = 0;
  for(int i = 0 ; i < n ; ++i){
    bool o = true;
    for(int j = 1  ; j < n ; ++j){
      if(v[j] < v[j-1]){
        swap(v[j-1],v[j]);
        q++;
        o = false;
      }
    }
    if(o) break;
  }

  cout <<setprecision(15) << fixed << (q*2 - q%2)*1. << endl;

  return 0;
}
