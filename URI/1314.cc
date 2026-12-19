#include <bits/stdc++.h>
#define NAOVISITADO -1
using namespace std;
typedef vector<int> vi;


int dfs_num[10001];
int dfs_low[10001];
int pai[10001];
int ordem_descoberta;

vector<vi> G,G2;


void pontes(int u){
	dfs_num[u] = dfs_low[u] = ordem_descoberta++;
	
	for(int i = 0 ; i < (int) G[u].size() ; ++i){
		int v = G[u][i];
		
		if(dfs_num[v] == NAOVISITADO){
			 pai[v] = u;
			  
			 pontes(v);
			 
			if(dfs_low[v] > dfs_num[u]){ // o minimo que dfs_low de v pode atingir deve ser maior que a ordem de descoberta do vertice atual
				G2[u].push_back(v);
				G2[v].push_back(u);
			} 
			
			dfs_low[u] = min(dfs_low[u],dfs_low[v]);
			
		}
		else if(v != pai[u]){
			dfs_low[u] = min(dfs_low[u],dfs_num[v]);	
		}
	}
}

int ans;
bool vis[10001];
int vtx_final;
void dfs(int u){
	
	if(u == vtx_final) ans++;
	
	vis[u] = true;
	
	for(int i = 0 ; i < (int) G2[u].size() ; ++i){
		int v = G2[u][i];
		if(!vis[v]){
			dfs(v);
		}
	}
}




int main(){
	
	//freopen("en","r",stdin);
	
	int n,m,q;
	while(scanf(" %d %d %d",&n,&m,&q),n|m|q){
		
		G.assign(n+1,vi());
		G2.assign(n+1,vi());
		
		int u,v;
		
		while(m--){
			scanf(" %d %d",&u,&v);
			G[u-1].push_back(v-1);
			G[v-1].push_back(u-1);
		}
		
		for(int i = 0 ; i < n ; ++i) pai[i] = i,dfs_num[i] = NAOVISITADO;
		
		ordem_descoberta = 0;
		
		
		for(int i = 0 ; i < n ; ++i)
			if(dfs_num[i] == NAOVISITADO)
				pontes(i);
		
		
		
		while(q--){
			scanf("%d %d",&v,&vtx_final);
			
			for(int i = 0 ; i < n ; ++i) vis[i] = false;
			
			//cout << "ASDASDAS"<<endl;
			
			vtx_final--;
			ans = 0;
			dfs(v-1);			
			puts(ans == 1?"Y":"N");
			
		}
		puts("-");
	
	}
	
}
