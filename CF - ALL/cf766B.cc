#include <bits/stdc++.h>
using namespace std;



int main(){

  int n;
  cin>>n;
  int v[n];
  for(int i = 0 ; i < n ; ++i) cin>>v[i];

  sort(v,v+n);

  for(int i = 0 ; i < n-2 ; ++i){
    if(v[i] <
     v[i+1]+v[i+2] && v[i+1] < v[i]+v[i+2] && v[i+2] < v[i]+v[i+1]){
      return cout << "YES",0;
    }
  }
  return cout << "NO",0;
}
