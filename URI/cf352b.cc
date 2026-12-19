#include<bits/stdc++.h>
using namespace std;
vector<int> a[100001];
int main(){

  // freopen("in","r",stdin);
  int n,o,dif;cin>>n;
  for(int i = 0 ; i < n; ++i){
    int x;cin>>x;
    a[x].push_back(i+1);
  }
  set<pair<int,int>> s;
  for(int i = 0 ; i < 100001 ; ++i){
    dif = 0;
    o = 1;
    for(int j = 1 ; j < (int)a[i].size() && o == 1 ; ++j){
      if(j == 1) dif = a[i][j] - a[i][j-1];
      else if(dif != (a[i][j] - a[i][j-1])){
        o = 0;
      }
    }
    if(o && (int)a[i].size() > 0) s.insert(make_pair(i,dif));
  }
  cout << s.size()<<'\n';
  for(auto i : s){
    cout << i.first << ' ' << i.second << '\n';
  }
  return 0;
}
