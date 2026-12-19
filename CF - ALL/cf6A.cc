#include <bits/stdc++.h>
using namespace std;

int v[5];

int main(){

  for(int i = 0 ; i < 4 ; ++i) cin>>v[i];
  sort(v,v+4);


  if(v[2] < v[0] + v[1] || v[3] < v[1] + v[2]){
    cout << "TRIANGLE\n";
  }
  else if(v[2] == v[0] + v[1] || v[3] == v[1]+v[2] || v[3] == v[2]+v[0] ){
    cout << "SEGMENT\n";
  }else {
    cout << "IMPOSSIBLE\n";
  }

  return 0;
}
