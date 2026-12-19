#include<bits/stdc++.h>
using namespace std;

int main(){

  // freopen("in","r",stdin);
  string s,r;
  getline(cin,s);

  stringstream ss(s);
  string a;

  vector<string> b;

  while(ss>>a){
    if(a.size() <= 3) b.push_back(a);
    else{
      if(tolower(a[0]) == tolower(a[2]) && tolower(a[1]) == tolower(a[3])){
        b.push_back( string(a.begin()+2,a.end()) );
      }else b.push_back(a);
    }
  }

  for(int i = 0 ; i < (int)b.size() ; ++i){
    if(i) cout << ' ';
    cout << b[i];
  }cout << '\n';

  return 0;
}
