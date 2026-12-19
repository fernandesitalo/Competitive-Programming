#include<bits/stdc++.h>
using namespace std;

int main(){
  int n,t;
  while(cin>>n>>t){
    string str; cin>>str;
    for(int i = 0 ; i < t ; ++i){
      for(int j = 1 ; j < (int)str.size() ; ++j){
        if(str[j-1] < str[j]){
          swap(str[j-1],str[j]);
          j++;
        }
      }
    }
    cout << str << '\n';
  }
  return 0;
}
