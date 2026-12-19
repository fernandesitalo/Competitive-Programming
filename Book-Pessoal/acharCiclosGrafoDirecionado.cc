#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;

vector<int> g[maxn];
int tempo[maxn];
int tt;
int N;
int VIS;
int vis[maxn];

// O(m + n)

void dfs(int u){
  vis[u] = VIS;
  for(int v : g[u]){
    if(vis[v] == VIS) continue;
    dfs(v);
  }
  tempo[u] = tt++;
}

bool temciclo(){
  VIS++;
  tt = 1;

  for(int i = 1 ; i <= N ; ++i){
     if(vis[i]!=VIS) dfs(i);
  }

  for(int u = 1 ; u <= N ; ++u){
    for(int v : g[u])
      if(tempo[u] < tempo[v]) return true;
  }
  return false;
}


int main(){
  int M;
  cin>>N>>M;
  for(int i = 0,a,b ; i < M ; ++i){
    cin>>a>>b;
    g[a].push_back(b);
  }
  cout << temciclo() << '\n';

  return 0;
}
