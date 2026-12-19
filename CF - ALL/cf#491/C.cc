#include "bits/stdc++.h"
using namespace std;

#define open freopen("in","r",stdin);
#define pb push_back
#define EPS 1e-10


typedef long long ll;



bool check(ll n,ll k){
  ll v = 0,p = 0,N = n;

  for(; n >= k ;  v += k , p+=(n-k)/10 , n -= (k + (n-k)/10));
  v+= n;

  if(2LL*v >= N) return true; //  PELO MENOS METADE (O CARA NAO SABE LER)
  return false;
}


int main(){

  ll n; cin>>n;

  ll m = 0,l = 1, r = n, ans = 1;

  while(r > l){
    m = (l+r)/2;
    if( check(n,m) ) r = m , ans = m;
    else l = m+1;
  }

  cout << ans << endl;

}
