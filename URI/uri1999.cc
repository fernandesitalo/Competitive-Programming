#include <bits/stdc++.h>
using namespace std;

int main(){
  cin.sync_with_stdio(0);cin.tie(0);


  int N;
  while(cin>>N,N!=-1){
    set<vector<int> > s;


    for(int a = 0 ; a <= N ; ++a){
      for(int b = 0 ; b <= N ; ++b){
        double c = (N - a*b)/(double)(a+b);

        if(c >= 0 && c == (int)c)  {
          vector<int> aux;
          aux.push_back(a),aux.push_back(b),aux.push_back(c);
          sort(aux.begin(),aux.end());
          s.insert(aux);
        }

        if(c > N || c < 0) break;
      }
    }
    cout << s.size() << endl;

    // for(auto i : s){
      // cout << i[0] << " " << i[1] << " " << i[2] << endl;
    // }

  }

  return 0;
}
