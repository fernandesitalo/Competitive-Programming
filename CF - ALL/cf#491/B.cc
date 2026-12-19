#include <bits/stdc++.h>
using namespace std;


int main(){

  int n; cin>>n;
  priority_queue<int,vector<int>,greater<int> >pq;


  int sum = 0;
  for(int i = 0 ; i < n ; ++i){
    int x;
    cin>>x;
    pq.push(x);
    sum += x;
  }

  int ans = 0;

  while( (sum/(n*1.)) < 4.5 ){
    int a = pq.top();
    pq.pop();
    pq.push(5);
    sum += -a + 5;
    ans++;
  }

  cout << ans << '\n';







  return 0;
}
