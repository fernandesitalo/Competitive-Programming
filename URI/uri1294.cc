#include <bits/stdc++.h>
using namespace std;

#define EPS 1e-9

double pontoMax(double l, double w){ // deriva e iguala a zero

  double b = -2*(2*w+2*l);

  double delta = b*b - 4*12*l*w;

  double x = (-b - sqrt(delta))/(double)(2*12);

  return x;
}


int main(){

  cout << setprecision(3) << fixed;

  double l,w;

  while(cin>>l>>w){
    cout << pontoMax(l,w) << " " << 0.0 << " " << min(l,w)*0.5 <<    '\n';
  }

  return 0;
}
