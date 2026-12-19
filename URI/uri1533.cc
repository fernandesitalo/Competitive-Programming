#include <bits/stdc++.h>
using namespace std;

#define abre freopen("in","r",stdin);

typedef pair<int,int> ii;

int main(){

  // abre;

  int n;

  while(cin>>n,n){

    vector<ii> v;

    int aux;
    for(int i = 0 ; i < n ; ++i){
      cin>>aux;
      v.push_back(ii(aux,i+1));
    }

    sort(v.rbegin(),v.rend());

    cout << v[1].second << endl;
  }

}
