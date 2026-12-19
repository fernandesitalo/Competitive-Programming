#include "bits/stdc++.h"
using namespace std;

#define open freopen("in","r",stdin);
#define pb push_back
#define EPS 1e-10


typedef long long ll;
typedef pair<int,int> ii;

#define first fst
#define second scd

int arr[2000100], pd[2000100],n;
int f(int idx){

  if(idx >= n) return 0;

  if(pd[idx] != -1) return pd[idx];

  if(arr[idx] + arr[idx+1] + arr[idx+2] == 6) pd[idx] = f(idx+3)+2;

  if(arr[idx]+arr[idx+1] >= 3) pd[idx] = max(pd[idx],f(idx+2)+1);

  return pd[idx] = max(pd[idx],f(idx+1));

}

int main(){
  memset(pd,-1,sizeof pd);
  string a,b; cin>>a>>b;
  n = a.size();
  for(int i = 0 ; a[i] ; ++i){
    arr[i] = (a[i]=='0') + (b[i] == '0');
  }
  cout << f(0) << '\n';
  return 0;
}
