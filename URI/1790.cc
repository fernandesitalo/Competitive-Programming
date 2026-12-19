#include <bits/stdc++.h>
#define NAOVISITADO -1
using namespace std;
typedef vector<int> vi;


vector<vi> G;


int dfs_num[51];
int dfs_low[51];
int pai[51];

int ordem_descoberta;

int qtd_pontes;


void Pontes(int u){
	
	dfs_num[u] = dfs_low[u] = ordem_descoberta++;
	
	for(int i = 0 ; i < (int) G[u].size() ; ++i){
		int v = G[u][i];
		if(dfs_num[v] == NAOVISITADO){   		/// não foi visitado ainda
			pai[v] = u;
			Pontes(v);	
		
			if(dfs_low[v] > dfs_num[u]){ 	// se o vtx v atingir um numero menor que dfs_num, significa que ele 
				qtd_pontes++; 				// acessa um ancestral de u, entao temos um ciclo portanto nao é ponte
			}
			
			dfs_low[u] = min(dfs_low[u],dfs_low[v]);
 
		} 
		else if(v != pai[u]){  /// já foi visitado .: atualizar o low, deve ser diferente do pai(caso da aresta de volta)
			dfs_low[u] = min(dfs_low[u],dfs_num[v]);
		}
	
	}
	
}




int main(){
	
	//freopen("en","r",stdin);
	
	int n,m;
	
	while(scanf(" %d %d",&n,&m)!= EOF){
		
		G.assign(n+1,vi());
		
		for(int i = 0 ; i < n ; ++i){
			pai[i] = i;
			dfs_num[i] = -1;
		}

		
		int v,u;
		while(m--){
			scanf(" %d %d",&u,&v);
			G[u-1].push_back(v-1);
			G[v-1].push_back(u-1);
		}
		
		qtd_pontes = 0;
		ordem_descoberta = 0;
		
		for(int i = 0 ; i < n ; ++i){
			if(dfs_num[i] == NAOVISITADO)
				Pontes(i);
		}
		
		cout << qtd_pontes << endl;
	}

}
