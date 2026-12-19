#include<bits/stdc++.h>
using namespace std;

#define maxn 1123

int memo[2][maxn][maxn],v[maxn];


int F(int j,int l, int r){
  if(l == r) return j?!(v[l]%2):(v[l]%2);

  int &ref = memo[j][l][r];
  if(ref != -1) return ref;

  if(j) return ref = max(!(v[l]%2) + F(!j,l+1,r), !(v[r]%2) + F(!j,l,r-1));
  return ref = min((v[l]%2) + F(!j,l+1,r), (v[r]%2) + F(!j,l,r-1));
}


int main(){
  // freopen("in","r",stdin);
  int n;
  while(cin>>n,n){
    for(int i = 0 ; i < 2*n ; ++i) cin>>v[i];
    memset(memo,-1,sizeof memo);
    cout << F(1,0,2*n-1)/2 << endl;
  }
}
