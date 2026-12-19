#include <bits/stdc++.h>
using namespace std;

int mdc(int a, int b){
  int aux;
  while( b != 0 ){
    aux = a%b;
    a = b;
    b = resto;
  }
  return a;
}

int mdc(int a, int b){
  if(b == 0) return a;
  return mdc(b,a%b);
}

int main(){  return 0; }
