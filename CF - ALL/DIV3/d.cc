#include <bits/stdc++.h>
using namespace std;


int soma;
bool vis[212345];
int grau[212345];

vector<int> G[212345];

bool ciclo;
void dfs(int u){
  if(G[u].size() != 2) ciclo = false;
  for(auto i : G[u]){
    if(!vis[i]){
      vis[i] = 1;
      dfs(i);
    }
  }
}

int main(){

  int n,m;
  cin>>n>>m;

  for(int i = 0 ; i < m ; ++i){
    int u,v;
    cin>>u>>v;
    G[u].push_back(v);
    G[v].push_back(u);
  }


  int ans = 0;
  for(int i = 1 ; i <= n; ++i){
    if(!vis[i]){
      ciclo = true;
      dfs(i);
      if(ciclo) ans++;
    }
  }
  cout << ans << '\n';

  return 0;
}
