#include <bits/stdc++.h>
using namespace std;


int f[40];
vector<int> v;
int main(){

  string s;
  cin>>s;
  for(int i = 0 ; s[i] ; ++i) f[s[i]-'a']++;

  for(int i = 0 ; i < 30 ; ++i){
    if(f[i] > 0){
      v.push_back(f[i]);
    }
  }

  bool p = 0;
  while(1){
    p = !p;
    sort(v.begin(),v.end());
    bool o = 1;
    int q = 0;

    for(int i = 0 ; i < (int)v.size() && o; ++i){
      if(v[i]%2){
        if(++q > 1){
          o = 0;
        }
      }
    }
    if(o) {
      cout << (p? "First\n" : "Second\n");
      exit(0);
    }
    v.back()--;
  }
  return 0;
}
