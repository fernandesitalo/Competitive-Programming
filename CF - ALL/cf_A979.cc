#include<bits/stdc++.h>
using namespace std;

int main(){

  long long n;
  while(cin>>n){
    n++;
    if(n == 1) cout << 0 << endl;
    else if(!(n%2)){
      cout << n/2 << endl;
    }else{
      cout << n << endl;
    }
  }


  return 0;
}
