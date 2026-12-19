#include <bits/stdc++.h>
using namespace std;


#define inf 0x3f3f3f3f

#define endl '\n'

int const GAP = 50010; // soma maxima de cada lado/ cada antena
int memo[2][2*GAP];
int n,v[1011],MEIO;



int solve(){

  bool li = 1;

  memset(memo[!li],-inf,sizeof memo[!li]);

  memo[!li][MEIO] = 0; // caso base onde tenho antenas de tamanho zero

  for(int i = 1 ; i <= n ; ++i){ // linha da pd, começado dos casos bases

    for(int gap = 0  ; gap < 2*MEIO ; ++gap){
      // caso 1
      memo[li][gap] = memo[!li][gap];
      // caso 2
      if(gap-v[i] >= 0)       memo[li][gap] = max(memo[li][gap], memo[!li][gap-v[i]] + v[i]);
      // caso 3
      if(gap+v[i] < 2*MEIO)  memo[li][gap] = max(memo[li][gap], memo[!li][gap+v[i]] + v[i]);
    }
    li = !li; // mainha
  }

  return memo[!li][MEIO]/2;
}



int main(){
  // freopen("in","r",stdin);
  while(cin>>n && n){

    for(int i = 1 ; i <= n ; ++i) cin>>v[i];
    MEIO = n*100/2;
    cout << solve() << endl;
  }
  return 0;
}
