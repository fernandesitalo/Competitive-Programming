#include <bits/stdc++.h>
using namespace std;

int main(){

  long long n,m,k;
  int t;
  cin >> t;
  while(t--){
    cin >> n >> m >> k;
    if(n > m) swap(n,m);
    // m > n
    if(k > n && k > m) cout << "1/1\n";
    else{
      long long aux = max(0LL,k-n);
      long long target = k*k-aux*aux;
      long long tot = 2LL*n*m;
      long long c = __gcd(target,tot);
      target /= c;
      tot /= c;
      cout << target << "/" << tot << '\n';
    }
  }

  return 0;
}
