#include <bits/stdc++.h>
using namespace std;



int main(){

  double a,b,c,d;

  cin>>a>>b>>c>>d;

  double pz = c/d,ps = a/b;


  double Pans = 0.0,Pant = 1.0,P = 1.0;



  while(fabs(Pans - Pant) > 1e-12){
    Pant = Pans;
    Pans += P*ps;
    P *= (1.0-ps)*(1.0-pz);
  }

  cout << setprecision(12) << fixed << Pans << '\n';

  return 0;
}
