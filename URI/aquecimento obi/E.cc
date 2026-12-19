#include <bits/stdc++.h>
using namespace std;

#define mod 1000000007ll
int main(){

  int t,q; cin>>t>>q;

  string s;cin>>s;

  string k = s;


  while(q--){
    int l,r;cin>>l>>r;
    l--;r--;
    if(k[l] ==  k[r] && k[l] == '*'){
      k[l] = k[r] = 'U';
    }else if(k[l] == '*'){
      k[l] = k[r];
    }else if(k[r] == '*'){
      k[r] = k[l];
    }
  }

    long long ans = 1;

    int ll = 0, rr = s.size()-1;
    while(rr >= ll){

      if(rr == ll){
        if(k[rr] == '*') ans = (ans*26)%mod;
      }
      else {
        if((k[ll] == '*' && k[rr] == '*' )||( k[ll] == 'U' && k[rr] == 'U')){
          ans = (ans*26)%mod;
        }
        else if(k[ll] != k[rr]){
            cout << 0  << '\n';return 0;
        }

      }
      ll++; rr--;
    }

    cout << ans  << '\n';

  return 0;
}
