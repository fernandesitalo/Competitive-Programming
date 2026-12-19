#include <bits/stdc++.h>
using namespace std;

long long v[200];
int pai[200];
bool foi[200];
int n;

vector<long long> ans;

int s;

void bk(int jafoi,int idx){

  // cout << " >> " << jafoi << "\n";
  if(jafoi == n){
    for(int i = idx ; pai[i] != i ; i = pai[i]) ans.push_back(v[i]);
    ans.push_back(v[s]);
    throw 1.0;
  }

  for(int i = 0 ; i < n ; ++i){
    if(i == idx) continue;
    if((v[idx]*2 == v[i] || v[idx]/3.0 == v[i]) && foi[i] == false){
      pai[i] = idx;
      bk(jafoi+1,i);
      pai[i] = i;
    }
  }
}


int main(){
  freopen("in","r",stdin);
  cin>>n;

  for(int i = 0 ; i <= n ; ++i) pai[i] = i,foi[i] = false;
  for(int i = 0 ; i < n ; ++i) cin>>v[i];

  try{
    for(s = 0 ; s < n ; ++s)
      bk(1,s);
  }
  catch(...){
    for(int i = ans.size()-1 ; i >= 0 ; i--){
      cout << ans[i]<< " ";
    }cout << "\n";
  }
  return 0;
}
