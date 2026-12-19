#include <bits/stdc++.h>
using namespace std;

#define maxn 11234
#define f first
#define sf second.first
#define ss second.second
#define pb push_back

typedef pair<int,int> ii;
typedef pair<int,ii> iii;



int main(){

  double pmaior,psmaior;


  cin.sync_with_stdio(0),cin.tie(0);
  int n,aux;
  cin >>n;

  int tot = 0;

  vector<int> v;

  for(int i = 0 ; i < n ; ++i){
    cin>>aux;
    v.pb(aux);
    tot += aux;
  }

  sort(v.begin(),v.end());

  pmaior = (v[n-1]*100.0/(double)tot);
  psmaior = (v[n-2]*100.0/(double)tot);

  if(pmaior >= 45.0000 || (pmaior >= 40.0000 && (pmaior - psmaior) >= 10.0000)) cout << "1\n";
  else cout << "2\n";
  return 0;
}
