#include <bits/stdc++.h>
using namespace std;

/*
  remover folhas de grau zero ate que reste apenas 2 ou menos vertices, e estes seram o centro do grafo
*/


int const manx = 1e5+100;

vector<int> g[maxn];
int n;                // numero de vertices
int degree[maxn];     // degrau de cada vertice - obtido na leitura do grafo
int level[maxn];      // level do vertice, as folhas tem level 0
int maxlevel;         // o centro tem o maior level
int diametro,raio;
set<int> center;      // armazena os vertices centrais

// lembrar de limpar: grafo

void bfs(){
  // init
  center.clear();
  maxlevel = 0;

  queue<int> q;

  for(int i = 1 ; i <= n ; ++i){
    if(degree[i] == 1){
      q.push(i);
      level[i] = 0; // folhas tem level 0
    }
  }
  // se esta na queue e pq é folha

  while(!q.empty()){
    int u = q.front();
    q.pop();
    // vou "remover" o vertice folha u
    for(auto v : g[u]){
      degree[v]--;

      if(degree[v] == 1){
        q.push(v);
        level[v] = level[u]+1;
        maxlevel = max(level[v],maxlevel);
      }

    }
  }

  for(int i = 1 ; i <= n;  ++i){
    if(level[i] == maxlevel){
      center.insert(i);
    }
  }

  diametro = 2*maxlevel - center.size() - 1;
  raio = (diametro+1)/2;
}

int main(){


  return 0;
}
