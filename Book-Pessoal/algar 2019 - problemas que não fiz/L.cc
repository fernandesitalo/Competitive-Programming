#include<bits/stdc++.h>
using namespace std;

// meet in the middle
// A = k/2
// B = k-A
// sair de x e explorar todos caminhos de tamanho A, no ultimo nó armazenar o custo
// sair de y e explorar todos caminhos de tamanho B e para esse cara armazenar a resposta maxima


int adj[21][21],A,B,n,m,k,resp_parcial[21];

void dfs1(int x, int custo ,int dist){
  if(dist == A){
    resp_parcial[x] += custo;
  }
  else{
    for(int i = 1 ; i <= n ; ++i){
      if(adj[x][i] != -1){
        dfs1(i,custo*adj[x][i],dist+1);
      }
    }
  }
}

long long ans;
void dfs2(int y, int custo ,int dist){
  ans += (resp_parcial[y]*custo);
  if(B > dist){
    for(int i = 1 ; i <= n ; ++i){
      if(adj[y][i] != -1){
        dfs2(i,custo*adj[y][i],dist+1);
      }
    }
  }
}



int main(){
  freopen("in","r",stdin);
  cin >> n >> m >> k;
  A = k/2;
  B = k-A;
  for(int i = 1 ; i <= 20; ++i) for(int j = 1 ; j <= 20 ; ++j)  adj[i][j] = -1;
  for(int i = 0,a,b,w ; i < m ; ++i){
    cin >> a >> b >> w;
    adj[a][b] = adj[b][a] = w;
  }
  int q,y,x;
  cin >> q;
  while(q--){
    cin >> x >> y;
    for(int i = 0 ; i < 21 ; ++i) resp_parcial[i] = 0;
    ans = 0;
    dfs1(x,1,0);
    dfs2(y,1,0);
    cout << ans << '\n';
  }

  return 0;
}
