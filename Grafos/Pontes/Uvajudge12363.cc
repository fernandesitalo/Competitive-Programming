#include <bits/stdc++.h>
using namespace std;
const int maxn =1e4+10;
int pai[maxn];
vector<int> g[maxn];
int num[maxn],low[maxn];
int findSet(int i){
	return pai[i] == i? i : pai[i] = findSet(pai[i]);
}
void join(int i, int j){
	int pi = findSet(i);
	int pj = findSet(j);
	if(pi!=pj){
		pai[pi] = pj;
	}
}

int cnt;
void dfs(int u, int p){
	low[u] = num[u] = cnt++;
	for(int v : g[u]){
		if(num[v] == -1){
			dfs(v,u);
						
			if(low[v] > num[u]){
				join(v,u); // eh ponte
			}
			low[u] = min(low[u],low[v]);
		}
		else {
			
			if(v != p){
				low[u] = min(low[u],num[v]);
			}
		}
	}
}


int main(){
	//~ freopen("in","r",stdin);
	cin.sync_with_stdio(0);
	cin.tie(0);
	
	int n,m,q;
	while(cin >> n >> m >> q && n|m|q){
		cnt = 0;
		for(int i = 0 ; i <= n ; ++i) g[i].clear(),pai[i] = i,num[i] = -1;
		for(int i = 0,a,b ; i < m ; ++i){
			cin >> a >> b;
			g[a].push_back(b);
			g[b].push_back(a);
		}
		for(int i = 1 ; i <= n ; ++i){
			if(num[i] == -1) dfs(i,i);
		}
		for(int i = 0,a,b ; i < q ; ++i){
			cin >> a >> b;
			cout << (findSet(a) == findSet(b) ? "Y":"N") << '\n';
		}
		cout << "-\n";
	}
	return 0;
}
