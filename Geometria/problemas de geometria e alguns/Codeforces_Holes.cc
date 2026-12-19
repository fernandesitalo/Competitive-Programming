#include <bits/stdc++.h>
using namespace std;

const int mod = 1e9+7;
const int maxn = 2e5+100;
 
int power[maxn],Count[maxn],Next[maxn];
 
int main(){
  //~ FAST;
  //~ OPEN;
  int n,q;
  cin >> n >> q;
  
  int k = ceil(sqrt(n));
  
  for(int i = 0 ; i < n ; ++i){
    cin >> power[i];
    Next[i+n] = maxn;
  }
    
  // initial process
  for(int i = n-1 ; i >= 0 ; --i){
    
    if(i/k == (i+power[i])/k){ // is same block
      Next[i] = Next[i+power[i]];
      Count[i] = 1 + Count[i+power[i]];
    }else{
      Next[i] = i+power[i];
      Count[i] = 1;
    }
 
  }
  
  int op,pos,value;
  
  while(q--){
    
    cin >> op;
    
    if(op == 1){
      cin >> pos;
      pos--;
      
      int lastPos = pos;
      int qtdJump = 0;
      
      while(n > pos){
        qtdJump += Count[pos];
        lastPos =  (Next[pos] >= n? lastPos : Next[pos]);
        pos = Next[pos];
      }
      
      while(n > lastPos+power[lastPos]) lastPos +=power[lastPos];
      
      cout << lastPos+1 << " " << qtdJump << '\n';  
    }else{
      cin >> pos >> value;
      pos--;
      power[pos] = value;
      
      int block = pos/k;
      for(int i = pos ; i >= block*k ; --i){
        if(i/k == (i+power[i]) / k ){ // belongs to the same block
          Next[i] = Next[i + power[i] ];
          Count[i] = 1 + Count[ i + power[i] ];
        }
        else{ 
          Next[i] = i+power[i];
          Count[i] = 1;
        }
      }
    }
  }
  
  return 0;
}
