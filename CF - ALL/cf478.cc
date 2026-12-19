#include <bits/stdc++.h>
using namespace std;
int main(){
  long long n,m;
  while(cin>>n>>m){
    long long k = n/m;
    long long k2 = n%m;
    cout << k2*(k+1)*k/2 + (m-k2)*k*(k-1)/2 << ' ' << (n-m+1)*(n-m)/2 << '\n';
  }
  return 0;
}
