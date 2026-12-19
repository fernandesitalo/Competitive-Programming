#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
map<int,int> f;
int main(){

  freopen("in","r",stdin);

  int n;cin>>n;
  for(int i = 0 ; i < n*n ; ++i){
    int x;cin>>x;
    f[x]++;
  }

  priority_queue<ii> v;
  vector<int> ans;
  for(auto i : f){
    if(i.second%2){
      ans.push_back(i.first);
      v.push(ii(i.first,i.second-1));
    }else v.push(ii(i.first,i.second));
  }


  while(n > (int)v.size()){
    ii aux = v.top();
    if(aux.second >= 2){
      ans.push_back(aux.first);
      ans.push_back(aux.first);
      v.push(ii(aux.first,aux.second-2));
    }
  }

  for(int i = 0 ; i < n ; ++i) cout << ans[i] << ' '; cout << '\n';
  return 0;
}
