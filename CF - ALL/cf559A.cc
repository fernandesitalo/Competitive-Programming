#include <bits/stdc++.h>
using  namespace std;
int main(){
  int a,b,c,d,e,f;
  cin>>a>>b>>c>>d>>e>>f;
  // triangulo grande(hexagono + pontas |são triangulo equilateros|) - "triangulos pequenos" (as pontas que vamos completar do hexagono)
  cout <<(a+b+c)*(a+b+c) -a*a-c*c-e*e << endl;
  return 0;
}
