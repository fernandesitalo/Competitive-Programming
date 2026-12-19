#include <bits/stdc++.h>
using namespace std;

int const maxn = 500;
vector<int>  g[maxn];

//ZERAR VARIAVEIS ANTES DE CHAMAR A FUNCAO
// PASSAR POR TODOS VERTICES, PODE SER QUE TENHA COMPONENTES!

bool isbipartide;
int zero,one,cor[maxn];

// se um vertice eh '1'  todos seus vizinhos devem ser '0'

void dfs(int u, bool c){ // vertice atual e cor para pintar esse vertice
  c ? one++ : zero++;
  for(auto v : g[u]){
    if(cor[v] == -1){
      dfs(v,!c);
    }
    else if(cor[v] == cor[u]){
      isbipartide = false;
    }
  }
}


int main(){

  return 0;
}
