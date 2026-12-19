#include <bits/stdc++.h>
using namespace std;
int const maxn = 10090;
typedef pair<int,int> ii;
typedef pair<ii,int> iii;
#define pb push_back
#define INF 0x3f3f3f3f

vector<ii> G[maxn];
int c,v,a,b,w;

int dijsktra(){

  int dist[2][maxn];
  memset(dist,INF,sizeof dist);

  priority_queue<iii,vector<iii>,greater<iii> > pq;
  pq.push(iii(ii(0,1),0));
  dist[0][1] = 0;
  for( ;pq.size(); ){
    int d = pq.top().first.first;
    int u = pq.top().first.second;
    int p = pq.top().second; //paridade
    pq.pop();
    if(d > dist[p][u]) continue;
    for(auto i : G[u]){
      if(dist[!p][i.first] > dist[p][u] + i.second){
        dist[!p][i.first] = dist[p][u] + i.second;
        pq.push(iii(ii(dist[p][u] + i.second,i.first),!p));
      }
    }
  }
  if(dist[0][c] == INF) return -1;
  return dist[0][c];
}

int main(){
  // freopen("in","r",stdin);
  cin.sync_with_stdio(0), cin.tie(0);
  cin>>c>>v;
  while(v--) cin>>a>>b>>w,G[a].pb(ii(b,w)),G[b].pb(ii(a,w));
  return cout << dijsktra() << '\n',0;
}
