#include <bits/stdc++.h>
using namespace std;

/*
  dfs cria uma arvore geradora
  classificação de arestas no dfs

  > aresta normal   : desde normal na arvore EXPLORED->UNVISITED
  > area de volta   : volta no mesmo ramo da arvore EXPLORED->EXPLORED
  > aresta cruzada  : volta em em outro ramo (e nao no seu proprio ramo) EXPLORED->VISITED

*/

int const maxn = 400;

#define UNVISITED -1
#define VISITED 1
#define EXPLORED 2

int estado[maxn]; //  estado do vertice

// inicialemente todos estados começao com UNVISITED
void graphcheck(int u){

  estado[u] = EXPLORED;

  for(auto v : g[u]){

    if(estado[v] == UNVISITED){
      printf("ARESTA NORMAL: %d->%d\n",u,v);
      dfs(v);
    }
    else if(estado[v] == EXPLORED){
      printf("ARESTA DE VOLTA %d->%d\n",u,v);
    }
    else{ // estado[v] == VISITED
      printf("ARESTA CRUZADA  %d->%d\n",u,v);
    }
  }
  estado[u] = VISITED;
}



int main(){
  return 0;
}
