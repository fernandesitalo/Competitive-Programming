#include <bits/stdc++.h>
using namespace std;

const int maxn = 1e4+100;

vector<int> g[maxn];
int low[maxn],num[maxn],t[maxn];
int n,m,cnt;
void dfs(int u,int pai){
	num[u] = low[u] = cnt++;
	for(auto v : g[u]){
		if(num[v] == -1){
			if(!u) filhos++; 
			dfs(v,u);
			
			if(low[v] > num[u]){
				t[u]++;
				t[v]++;
			}
			
			low[u] = min(low[u],low[v]);	// atualiza o low deste vertice.
											// low[v] sera menor que v se existir uma aresta de volta.
		}
		else{ // aresta de volta da arvore feita pelo dfs
			if(v != pai)
				low[u] = min(low[u],num[v]);
		}
	}
	
}

int main(){
	
	cin.sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	//~ freopen("in","r",stdin);
	
	
	while(cin >> n >> m && n != 0 && m != 0){
		for(int i = 0 ; i < n ; ++i) g[i].clear(),t[i] = 0;
		int a,b;
		while(cin >> a >> b && a != -1 && b != -1){
			g[a].push_back(b);
			g[b].push_back(a);
		}
		cnt = 0;
		memset(num,-1,sizeof num);
		dfs(0,0);
		vector<pair<int,int>> ans;
		for(int u = 0 ; u < n ; ++u){
			ans.push_back({u,t[u] + (t[u]!=(int)g[u].size())});
			
 		}
		sort(ans.begin(),ans.end(),[&](pair<int,int> a,pair<int,int> b){
			if(a.second == b.second) return a.first < b.first;
			return a.second > b.second;
		});
		for(int i = 0 ; i < m ; ++i){
			cout << ans[i].first << " " << ans[i].second << '\n';
		}
		cout << '\n';
	}
	
	return 0;
}
