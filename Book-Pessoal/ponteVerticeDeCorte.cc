#include <bits/stdc++.h>
using namespace std;


int const maxn = 1e5+100;

vector<int> g[maxn];

int descoberta[maxn]; // tempo de descoberta
int low[maxn];        // low[i] = menor decoberta que o vertice i consegue atingir - atravez de uma aresta de retorno , eh obvio
int pai[maxn];
int verticeArticulacao[maxn];
int root;
int filhosRaiz;
int tempo;
int n;


/*
  VERTICE DE CORTE:
  - eh raiz e tem pelo menos 2 filhos
  - n eh raiz e o low do seu filho eh maior ou igual a seu proprio low
*/

/*
  PONTES:
  - uma aresta (u -> v) eh ponte se e somente se low[v] > low[u]
*/


void dfs(int u){
  descoberta[u] = low[u] = tempo++;

  for(int v : g[u]){
    if(descoberta[v] == -1){ // n visitado
      pai[v] = u;
      dfs(v);
      if(u == root) filhosRaiz++;

      if(low[u] < low[v]){ // (u/t=1) --> (v/t=2)
        cout << "É PONTE: " << u << " -> " << v << '\n';
      }
      if(low[u] <= low[v]){ // algum descendente do vertice (v) volta no maximo em (u)
        verticeArticulacao[u] = true;
      }

      low[u] = min(low[u],low[v]); //atualiza somente depois de fazer as verificacoes
    }
    else if(pai[u] != v){ // provavelmente sera um ancestral
      low[u] = min(low[u],descoberta[v]);
    }
  }
}

void pontesVerticesDeCorte(){
  memset(low,0,sizeof low);
  memset(descoberta,-1,sizeof descoberta);
  memset(verticeArticulacao,0,sizeof verticeArticulacao);

  tempo = 1;
  for(int i = 1 ; i<= n ; ++i){
    if(descoberta[i] == -1){
      root = i;
      filhosRaiz = 0;
      dfs(i);
      verticeArticulacao[i] = (filhosRaiz > 1);
    }
  }
}



int main(){

  return 0;
}
