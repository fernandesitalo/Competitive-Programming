#include "bits/stdc++.h"
using namespace std;

#define open freopen("in","r",stdin);
#define pb push_back
#define EPS 1e-10


typedef long long ll;
typedef pair<int,int> ii;

#define first fst
#define second scd


int f[20],N,Q;
map<ll,bool> m;

void dfs(ll n, int idx,int dif){
  if(m.count(n)) return;
  if(idx == N || dif == Q){
    cout << n << endl;
    m[n] = 1;
  }
  for(ll i = 0 ; i < 10 ; ++i){
    if(f[i] > 0){
      f[i]--;
      dfs(n*10LL+i,idx+1, dif | (1<<i));
      f[i]++;
    }
  }
}

int main(){
  string s; cin>>s;

  for(int i = 0 ; s[i] ; ++i){
    f[s[i]-'0']++;
  }
  N = s.size();
  for(int i = 0 ; i < 10 ; ++i){
    if(f[i] > 0) Q |= (1<<i);
  }

  for(int i = 1 ; i<10 ; ++i){
    if(f[i] == 0) continue;
    f[i]--;
    dfs(i,1,1<<i);
    f[i]++;
  }

  cout << m.size() << endl;
  return 0;
}
