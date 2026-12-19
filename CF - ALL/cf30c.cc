#include<bits/stdc++.h>
using namespace std;

typedef pair<int,int> ii;
typedef pair<ii,double> iii;

map<int,vector<iii>> T; // instante - alvo
vector<int> tt;

map<ii,double> memo;

double E(int pos, int qtd){ // instante atual

  if(pos >= (int) tt.size()) return qtd;

  int t = tt[pos];

  ii h(pos,qtd);

  if(memo.find(h) != memo.end()) return memo[h];

  double r = 0;

  for(auto i : T[t]){
    double p = i.second;
    r = max(r,p*E(pos+1,qtd+1)+(1.-p)*E(pos+1,qtd));
  }

  return memo[h] = r;
}



int main(){

  cout <<setprecision(20) << fixed;
  int n;
  cin>>n;
  int x,y,t;
  double p;
  for(int i = 0 ; i < n ; ++i){
    cin>>x>>y>>t>>p;
    T[t].push_back(iii(ii(x,y),p));
  }

  for(auto i : T) tt.push_back(i.first);

  cout << E(0,0) << '\n';
  return 0;
}
