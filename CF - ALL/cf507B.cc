#include<bits/stdc++.h>
using namespace std;

int main(){
  double r,x,y,xx,yy;
  cin>>r>>x>>y>>xx>>yy;
  cout << ceil(hypot(xx-x,yy-y)/(2.0*r)) << '\n';
  return 0;
}
