#include<bits/stdc++.h>
using namespace std;

int m[1100][1100];

int main(){


  // freopen("in","r",stdin);
  int l,c;cin>>l>>c;

  for(int i = 0 ; i < l ; ++i){
    string s;cin>>s;
    for(int j = 0 ; c > j ; ++j){
      m[i][j] = (s[j] == 'C'?0:1);
    }
  }
  int t;cin>>t;

  long long q[] = {0,0};

  long long ans = -1;

  for(int i = 0 ; i <= l-t ; ++i){

    q[1] = 0;
    q[0] = 0;

    for(int j = i ; j < i+t ; ++j){ // monta janela
      for(int u = 0 ; u < t ; ++u){
        q[ m[j][u] ] ++;
      }
    }

     if(q[0]&&q[1]) ans = max(ans,q[0]*25+q[1]*12);

    int ct = t;


    while(c > ct){

      if(q[0]&&q[1]) ans = max(ans,q[0]*25+q[1]*12);

      for(int j = i ; j < i+t ; ++j){
        q[ m[j][ct-t] ]--;
        q[ m[j][ct] ]++;
      }
      ct++;
      if(q[0]&&q[1]) ans = max(ans,q[0]*25+q[1]*12);
    }

  }

  cout << ans << '\n';

  return 0;
}


