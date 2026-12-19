#include<bits/stdc++.h>
using namespace std;

double p[101][101];
int e,b,n,q;

double dp[101][101];
bool vis[101][101];
double P(int att, int q){

  if(q == 0) return p[att][e];

  if(vis[att][q] == true) return dp[att][q];
  vis[att][q] = true;
  double r = 0;

  for(int i = 0 ; i < n ; ++i){
    if(i != e){
      r += p[att][i]*P(i,q-1);
    }
  }

  return dp[att][q] = r;
}


int main(){
  freopen("in","r",stdin);

  int ct = 1;
  while(cin>>n,n){

    memset(vis,false,sizeof vis);

    cin>>b>>e>>q; // begin, end, quantidade

    b--;e--;

    for(int i = 0 ; i < n ; ++i)
    for(int j = 0 ; j < n ; ++j) cin >> p[i][j];

    double prob = 0.0;

    for(int i = q-1 ; i >= 0 ; --i){
      prob += P(b,i);
    }


    cout << "Instancia " << ct++ << endl;
    cout <<setprecision(6) << fixed <<  1.0 - prob << "\n\n";
  }

  return 0;
}
