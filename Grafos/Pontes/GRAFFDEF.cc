#include <bits/stdc++.h>
using namespace std;
const int maxn = 5e5+10;
int num[maxn],low[maxn],cnt;
long long dn,nm,n,m;
vector<int> g[maxn],h[maxn];

int pai[maxn],sz[maxn];

void init(int k){
	for(int i = 0 ; i <= k ;++i){
		pai[i] = i;
		sz[i] = 1;
	}
}
int findSet(int i){
	return pai[i] == i? i : pai[i] = findSet(pai[i]);
}
void join(int i, int j){
	int pi = findSet(i);
	int pj = findSet(j);
	
	if(pi!=pj){
		pai[pi] = pj;
		sz[pj] += sz[pi];
	}
}



int dfs(int u, int p){
	low[u] = num[u] = cnt++;
	int ret = 1;
	for(int v : g[u]){
		if(num[v] == -1){
			int temp = dfs(v,u);
						
			if(low[v] <= num[u]){ // conecta os que n sao pontes
				join(v,u);
			}
			ret += temp;
			low[u] = min(low[u],low[v]);
		}
		else {
			
			if(v != p){
				low[u] = min(low[u],num[v]);
			}
		}
	}
	return ret;
}

int qtd[maxn];
bool vis[maxn];
int dfs2(int u){
	vis[u] = 1;
	int ret = qtd[u];
	for(int v : h[u]){
		if(vis[v] == 0){
			int temp = dfs2(v);
			dn += (long long)temp * (long long)qtd[u];
			ret += temp;
		}
	}
	return ret;
}

int a[maxn],b[maxn];
int main(){
	//~ freopen("in","r",stdin);
	cin.sync_with_stdio(0);
	cin.tie(0);
	
	cin >> n >> m;
	init(n+1);
	for(int i = 0 ; i < m ; ++i){
		cin >> a[i] >> b[i];
		g[a[i]].push_back(b[i]);
		g[b[i]].push_back(a[i]);
	}
	memset(num,-1,sizeof num);
	cnt = 0;
	for(int i = 1 ; i <= n ; ++i){
		if(num[i] == -1) dfs(i,i);
	}
	
	set<int> st;
	long long nq = 0; // não quero.. combinacao 2 a 2 dentro de cada vertice da bridge tree
	for(int i = 1 ; i <= n ; ++i){
		int p = findSet(i);
		if(!st.count(p)){
			st.insert(p);
			nq += (long long)(sz[p])*(long long)(sz[p]-1) / 2LL;
		}
	}
	nm = n * (n-1LL) / 2LL;
	cout << fixed << setprecision(5) << (nm-nq) / (double) nm << '\n';
	return 0;
}
