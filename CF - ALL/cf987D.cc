#include<bits/stdc++.h>
using namespace std;

int n,m,k,s,d[110][110000];
vector<int> a[110];
vector<int> G[110000];

int main(){
  freopen("in","r",stdin);

  cin>>n>>m>>k>>s;
  for(int i = 0 ; i < n ; ++i){
    int e;
    cin>>e;
    a[e-1].push_back(i);
  }

  for(int i = 0 ; i < m ; ++i){
    int a,b;
    cin>>a>>b;a--,b--;
    G[a].push_back(b);
    G[b].push_back(a);
  }
  for(int i = 0 ; i < k ; ++i) for(int j = 0 ; j < n ; ++j) d[i][j] = 1e7;
  queue<int> q;
  for(int i = 0 ; i < k ; ++i){
    for(auto u : a[i]){
      q.push(u);
      d[i][u] = 0;
    }
    while(!q.empty()){
      int u = q.front();q.pop();

      for(auto v : G[u]){

        if(d[i][v] > d[i][u]+1){
          d[i][v] = d[i][u]+1;
          q.push(v);
        }
      }
    }
  }

  int v[k+1];
  for(int i = 0 ; i < n ; ++i){
    for(int j = 0 ; j < k ; ++j) v[j] = d[j][i];
    sort(v,v+k);
    int ans = 0;
    for(int j = 0 ; j < s ; ++j) ans += v[j];
    cout << ans << ' ';
  }cout << '\n';

  return 0;
}
