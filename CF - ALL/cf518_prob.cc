#include <bits/stdc++.h>
using namespace std;


bool vis[2010][2010];
double E[2010][2010];

int N,T;
double p;


/*
  VALOR ESPERADO DA VARIAVEL PESSOAS

  Ep = SOMATORIO (0 a N de i)  probabilidade(pi) * pi;

*/


double F(int t, int qtd){ // instante t, qtd pessoas

  if(t == T || qtd == N){
    return qtd;
  }

  if(vis[t][qtd]) return E[t][qtd];

  vis[t][qtd] = true;

  return E[t][qtd] = F(t+1,qtd+1)*p + F(t+1,qtd)*(1.0-p);
}

int main(){

  cout << setprecision(12) << fixed ;

  memset(vis,false,sizeof vis);

  cin>>N>>p>>T;

  cout << F(0,0) << '\n';

  return 0;
}
