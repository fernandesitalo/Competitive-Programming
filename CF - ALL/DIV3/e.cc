#include <bits/stdc++.h>
using namespace std;

int v[212345],n;

int main(){
  freopen("in","r",stdin);

  cin>>n;

  for(int i = 0 ; i < n ; ++i) cin>>v[i];
  map<int,int> dp;

  int ultm = 0;
  int ans = 0;

  for(int i = 0 ; i < n ; ++i){
    int num = v[i];
    dp[num] = dp[num-1] + 1;

    if(dp[num] > ans){
      ans = dp[num];
      ultm = num;
    }

  }

  vector<int> A;
  for(int i = n-1 ; i >= 0 ; --i){
    if(v[i] == ultm){
        ultm--;
        A.push_back(i+1);
    }
  }

  reverse(A.begin(),A.end());

  cout << A.size() << '\n';
  for(auto i : A){
    cout << i << " ";
  }cout << '\n';

  return 0;
}
