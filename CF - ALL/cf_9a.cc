#include <bits/stdc++.h>
using namespace std;


int main(){

  int w,y;

  cin>>w>>y;

  int a = __gcd(w,y);

  cout << a << endl;
  return 0;

  w = max(w,y);

  int num = 6-w+1;

  if(num == 1 || num == 5) cout << num << "/6\n";
  else if(num == 2) cout << "1/3\n";
  else if(num == 3) cout << "1/2\n";
  else if(num == 4) cout << "2/3\n";
  else if(num == 6) cout << "1/1\n";
  else cout << "0/0\n";
  return 0;
}
