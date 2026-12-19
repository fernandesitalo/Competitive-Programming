#include<bits/stdc++.h>
using namespace std;


int main(){

  int d = 0;

  for(int i = 0 ; i < 5 ; ++i){
    for(int j = 0 ; j < 5 ; ++j){
      int x;
      cin>>x;
      if(x){
        d = abs(i-2) + abs(j-2);
        cout << d << endl;
        return 0;
      }
    }
  }



  return 0;
}
