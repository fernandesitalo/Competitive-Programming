#include <bits/stdc++.h>
using namespace std;

long long v[500010];
map<long long, vector<int> > m;
int main(){

  int n; cin>>n;

  cin>>v[0];
  m[ v[0] ].push_back(0);

  for(int i = 1 ; i < n ; ++i){
    long long x; cin>>x;
    v[i] = v[i-1]+x;
    m[ v[i] ].push_back(i);
  }
  long long last = v[n-1];

  long long ans = 0;
  for(int i = 0 ; i < n-1 ; ++i){
    long long x = v[i];
    if(m.count(2*x)){
      if(last - 2*x == x){
        int k = lower_bound(m[2*x].begin(),m[2*x].end(),n-1) - upper_bound(m[2*x].begin(),m[2*x].end(),i);
        ans += k;
      }
    }
  }

  cout << ans << '\n';
  return 0;
}
