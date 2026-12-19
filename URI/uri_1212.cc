#include <bits/stdc++.h>
using namespace std;


int main(){

  string s,r;

  while(cin>>s>>r, s != "0" || r != "0"){

    if(r.size() > s.size()) swap(s,r);

    vector<int> p,pp;

    for(int i = 0 ; s[i] ; ++i) p.push_back(s[i]-'0');

    while(p.size() > (r.size() + pp.size())) pp.push_back(0);
    for(int i = 0 ; r[i] ; ++i) pp.push_back(r[i]-'0');

    int ans = 0;
    int leva = 0;

    string resp("");

    for(int i = p.size()-1 ; i >= 0 ; --i){

      // cout << pp[i] << "    "<<  p[i] << endl;

      if(pp[i]+p[i]+leva > 9){
        if(i > 0) ans++;

        resp += ('0'+(pp[i]+p[i]+leva)%10);
        leva = (pp[i]+p[i]+leva)/10;
      }else{
        resp += ('0' + (pp[i]+p[i]+leva)%10);
        leva = 0;
      }
    }
    if(leva) ans++;

    resp += (leva+'0');

    reverse(resp.begin(),resp.end());
    // cout <<" >> " <<  resp << endl;

    if(!ans) cout << "No carry operation.\n";
    else if(ans == 1) cout << "1 carry operation.\n";
    else cout << ans << " carry operations.\n";


  }


  return 0;
}
