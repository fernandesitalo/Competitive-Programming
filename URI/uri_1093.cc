#include <bits/stdc++.h>
using namespace std;


double gambler(int n1, int n2,int at){
  if(at == 3){
    return n1/(double)(n1+n2);
  }

  double P = (at)/6.0;
  P = (1.0-P)/P;

  return ( (1.0 - pow(P,n1) )/(1.0 - pow(P,n1+n2)) );
}


int main(){
  int ev1,ev2,d,at;

  while(cin>>ev1>>ev2>>at>>d,ev1||ev2||d||at){

    int n1 = 0,n2 = 0;

    while(ev1 > 0) n1++,ev1 -= d;
    while(ev2 > 0) n2++,ev2 -= d;

    double p = gambler(n1,n2,at);

    cout << setprecision(1) << fixed << p*100.0 << endl;
  }
  return 0;
}
