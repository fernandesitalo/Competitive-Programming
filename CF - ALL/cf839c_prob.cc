#include <bits/stdc++.h>
using namespace std;


vector<int> G[100002];
double Pans;

void dfs(int u, int p, double P, int tam){
  if(G[u].size() == 1 && u != 1) Pans += (P*tam);
  double n = G[u].size() - (u != 1);
  for(auto i : G[u]){
    if(i == p) continue;
    dfs(i,u,P*1.0/n,tam+1);
  }
}

int main(){

  cout <<setprecision(10) << fixed ;

  int n;
  cin>>n;
  for(int i = 1 ; i < n ; ++i){
    int u,v;
    cin>>u>>v;
    G[u].push_back(v);
    G[v].push_back(u);
  }
  Pans = 0;
  dfs(1,1,1.0,0);
  cout << Pans << '\n';



  return 0;
}
