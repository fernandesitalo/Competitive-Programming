#include <bits/stdc++.h>
using namespace std;

typedef long long ll;


int main(){

  ll n,t;

  while(cin>>n>>t,n||t){
    ll x,g = 1;

    int v[112345];
    memset(v,0,sizeof v);

    for(int i = 0 ; i < n ; ++i){
      cin>>x;
      v[x] = 1;
      g = g*x/__gcd(g,x);
    }

    // cout << " >> " << g << endl;
    ll ans = 0;

    for(int i = 2 ; i <= t && !ans ; ++i){
      if(t%i == 0 && !v[i]){
        if(g*i/__gcd((ll)i,g) == t){
          ans = i;
        }
      }
    }

    if(!ans){
      cout << "impossivel\n";
    }else{
      cout << ans << endl;
    }

  }



  return 0;
}
