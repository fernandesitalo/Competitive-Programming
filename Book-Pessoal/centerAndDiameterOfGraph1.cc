#include <bits/stdc++.h>
using namespace std;
int const maxn = 1e5+100;

/*
  rodar dfs/bfs de qlqer vertice, e deste pegar o vertice mais distante, chamaremos este de vertex1
  rodar dfs/bfs a partir de vertex1, pegar o vertice mais distante e chama-lo de vertex2
  reconstruir o caminho de vertex2 ate vertex1
  centro do graph: o/os vertices centrais do caminho
  diametro do grap: o tamanho do caminho é o diametro do grafo
*/

// essa implementação pode estar ruim..

vector<int> g[maxn];
int dist[maxn],pai[maxn];

void dfs(int u){
  for(auto i : g[u]){
    if(dist[i] == -1){
      dist[i] = dist[u]+1;
      pai[i] = u;
      dfs(i);
    }
  }
}

int main(){

  int n; // n vertices
  // leitura do graph

  memset(dist,-1,sizeof dist);
  dist[1] = 0;
  dfs(1);
  int ma = -1,vertex1,vertex2;
  for(int i = 1 ; i <= n ; ++i){
    if(dist[i] > ma){
      ma = dist[i];
      vertex1 = i;
    }
    dist[i] = -1;// clear array of distance
  }
  dist[vertex1] = 0;
  dfs(vertex1);
  ma = -1;
  for(int i = 1 ; i <= n ; ++i){
    if(dist[i] > ma){
      ma = dist[i];
      vertex2 = i;
    }
  }

  vector<int> path;
  for(int at = vertex2: at != vertex1 ; ++at){
    path.push_back(at);
  }
  path.push_back(vertex1);

  // elementos centrais do vector path sao os centros do grafo
  // path.size() é o diametro do grafo

  return 0;
}
