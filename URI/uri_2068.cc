#include<bits/stdc++.h>
using namespace std;


int main(){

  long long hi,hf,t;

  while(cin>>hi>>hf>>t){
    hf *= 60;
    hi *= 60;
    long long x = (hf-hi)-t;
    long long num = (hf-hi)*(hf-hi) - x*x;
    long long den = (hf-hi)*(hf-hi);
    long long mdc = __gcd(num,den);
    cout << num/mdc << "/"<<den/mdc << endl;
  }
  return 0;
}
