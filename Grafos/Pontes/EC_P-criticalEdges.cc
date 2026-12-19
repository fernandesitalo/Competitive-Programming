#include <bits/stdc++.h>
using namespace std;
const int maxn = 1000;
int n,m,low[maxn],num[maxn],cnt;
vector<int> g[maxn];
vector<pair<int,int>> ans;
void dfs(int u, int pai){
	num[u] = low[u] = cnt++;
	for(auto v : g[u]){
		if(num[v] == -1){
			dfs(v,u);
			if(low[v] > num[u]){
				ans.push_back({min(u,v),max(u,v)});
			}
			low[u] = min(low[u],low[v]);
		}
		else if(pai != v){
			low[u] = min(low[u],num[v]);
		}
	}
}

int main(){
	
	freopen("in","r",stdin);
	cin.sync_with_stdio(0);
	cin.tie(0);
	
	int t;
	cin >> t;
	for(int ct = 0 ; ct < t ; ++ct){
		cin >> n >> m;
		for(int i = 0 ; i <= n ; ++i) g[i].clear(),num[i] = -1;
		ans.clear();
		cnt = 0;
		for(int i = 0,a,b ; i < m ; ++i){
			cin >> a >> b;
			g[a].push_back(b);
			g[b].push_back(a);
		}
		
		for(int i = 1 ; i <= n ; ++i){
			if(num[i] == -1) dfs(i,i);
		}
		cout << "Caso #" << ct+1 << '\n';
		if(ans.size() == 0) cout << "Sin bloqueos\n";
		else{
			cout << ans.size() << '\n';
			sort(ans.begin(),ans.end());
			for(auto e : ans){
				cout << e.first << " " << e.second << '\n';
			}
		} 
	}
	return 0;
}
