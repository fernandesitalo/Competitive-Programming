#include <bits/stdc++.h>
using namespace std;

int const maxn = 1e5+100;

int descoberta[maxn];
int low[maxn]; // esse low aqui e o minimo que é ancestral
int naPilha[maxn]; // se esta na pilha, entao eh ancestral do vertice atual
int tempo;

vector<int> PILHA;
vector<int> g[maxn];


/*

  o grafo eh DIRECIONADO

  COMPONENTES FORTEMENTE CONEXAS:
    - existe um caminho entre qualquer par de vertices na componente
    - eh um ciclo ou um vertice sozinho

*/

void dfs(int u){
  descoberta[u] = low[u] = tempo++

  PILHA.push_back(u);

  naPilha[u] = 1;
  for(int v : g[u]){
    if(descoberta[v] == -1){ // nao foi descoberto ainda
      dfs(v);
    }
    if(naPIlha[v] == 1){ // é um ancestral da chamada de dfs atual
      low[u] = min(low[u],low[v]);
    }
  }

  if(low[u] == descoberta[u]){
    printf("COMPONENTE: ");
    while(1){
      int v = PILHA.back(); PILHA.pop_back(); naPilha[v] = 0;
      printf("%d ",&v);
      if(v == u) break;
    }
    printf("\n");
  }
}

void ComponentesFortementeConexas(){
  memset(naPilha,0,sizeof naPilha);
  memset(descoberta,-1,sizeof descoberta);
  PILHA.clear();
  tempo = 1;

  for(int i = 1 ; i <= n ; ++i){
    if(descoberta[i] == -1){
      dfs(i);
    }
  }
}




int main(){



  return 0;
}
