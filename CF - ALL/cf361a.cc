#include<bits/stdc++.h>
using namespace std;

int main(){
  int n,k,a,b;cin>>n>>k;
  if(k >= n) a = 1, b = k-(n-1);
  else a = 0, b = k;
  for(int i = 0 ; i < n; ++i){
    for(int j = 0 ; j < n ; ++j){
      cout << (i==j?b:a) << ' ';
    }cout << '\n';
  }
  return 0;
}
