#include <bits/stdc++.h>
using namespace std;

#define go freopen("in","r",stdin);

/*
  imaginemos um cubo de dimensoes m^n

  para cada cubo dimensao i^n e um outro cubo (i-1)^n teremos o valor maximo de 'i' entre esses 2 cubos

  entao o valor maximo 'i' aparecera K vezes, onde K =  i^n - (i-1)^n

  .: resposta sera:  SOMATORIO [i,m]  = i*(i^n-(i-1)^n)/m^n

  onde i é a face que sera maxima .....

  valor experado consite no somatorios dos valores da variavel VEZES a probabilidade de cada valor em uma serie de sequencia

  lancando um dado de 6 lados n vezes, então, a probabilidade de sair um numero e ele ser maximo das n vezes é:
  :: (numero de lados)^(numero de vezes que o dado sera jogado)

*/

int main(){
  cout << setprecision(10) << fixed;
  int n,m;
  cin>>m>>n;
  double Ex = 0; // valor esperado da variavel

  double pre[100006];
  for(int i = 0 ; i <= m ; ++i){
    pre[i] = pow(i/(double)m,n);
  }

  for(int i = 1 ; i <= m ; ++i){
    Ex += i*(pre[i] - pre[i-1]);
  }

  cout << Ex << endl;
  return 0;
}
