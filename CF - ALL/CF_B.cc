#include <bits/stdc++.h>
using namespace std;
string s;

int solve(int a,int b){

  vector<int> v;

  for(int i = 0 ; i < (int)s.size() ;i++){

    int c= 0;
    while(s[i] && s[i] == '.')c++,i++;

    if(c){
      v.push_back(c);
    }
  }
  sort(v.begin(),v.end());

  if(b > a) swap(a,b);

  for(int i = 0 ; i < (int)v.size() ; ++i){

    // cerr << v[i] << '\n';

    if(a >= (v[i]%2)+(v[i]/2)) a -= (v[i]%2)+(v[i]/2);
    else a = 0;

    if(b >= (v[i]/2)) b -= (v[i]/2);
    else b = 0;

    if(b > a) swap(a,b);
  }


  // cerr << a << "  " << b << endl;
  return (a+b);

}
int main(){
  int n,a,b;
  cin>>n>>a>>b;
  cin>>s;
  cout << (a+b) - solve(a,b) << '\n';
  return 0;
}


