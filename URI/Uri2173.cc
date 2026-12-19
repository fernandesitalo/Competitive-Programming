#include <bits/stdc++.h>
using namespace std;

#define maxn 11234
#define f first
#define sf second.first
#define ss second.second
#define pb push_back

typedef pair<int,int> ii;
typedef pair<int,ii> iii;

vector<iii> G;

int pai[maxn],n,m;

void init(int n){
  for(int i = 0 ; i <= n ; ++i) pai[i] = i;
}
int findSet(int i){ return pai[i] == i? i : pai[i] = findSet(pai[i]) ; }
void une(int i,int j){
  int si = findSet(i);
  int sj = findSet(j);
  if(si != sj) pai[si] = sj;
}
bool isSameSet(int i, int j){ return findSet(i) == findSet(j); }


int kruskal(){
  init(n);
  int cost = 0;
  for(int i = 0 ; i < m ; ++i){
    if(!isSameSet(G[i].sf,G[i].ss)){
      une(G[i].sf,G[i].ss);
      cost += G[i].f;
    }
  }
  return cost;
}

int Max(){
  sort(G.rbegin(),G.rend());
  return kruskal();
}

int Min(){
  reverse(G.begin(),G.end());
  return kruskal();
}


int main(){

  // freopen("in","r",stdin);

  cin.sync_with_stdio(0),cin.tie(0);

  while(cin>>n>>m && (n||m)){
    G.clear();

    for(int i = 0 ; i < m ; ++i){
      int a,c,b;
      cin>>a>>b>>c;
      G.pb(iii(c,ii(a,b)));
    }
    cout << Max() - Min() << '\n';
  }

  return 0;
}
