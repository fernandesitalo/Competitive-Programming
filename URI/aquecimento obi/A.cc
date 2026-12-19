#include <bits/stdc++.h>
using namespace std;


int main(){
  freopen("in","r",stdin);

  int n;cin>>n;
  while(n--){
    int k;cin>>k;
    vector<int> v;
    for(int i = 0 ; i < k ; ++i){
      int x;cin>>x;
      if(x%2) v.push_back(x);
    }

    sort(v.begin(),v.end());
    int l = 0, r = v.size()-1;
    vector<int> a;
    while(r >= l){
      if(r == l)   a.push_back( v[r--] );
      else{
        a.push_back( v[r--] );
        a.push_back( v[l++] );
      }
    }
    for(int i = 0 ; i < (int)a.size() ; ++i){
      if(i) cout << ' ';
      cout << a[i];
    }cout << "\n";
  }

  return 0;
}
