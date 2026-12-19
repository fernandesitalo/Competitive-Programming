#include <bits/stdc++.h>
using namespace std;

bool f(string T, string S){
  int j = 0;
  for(int i = 0 ; T[i] && S[j] ; ++i){
    if(T[i] == S[j]) j++;
  }
  return !(S[j]);
}


int main(){

  string T,S;
  cin>>T;
  long long n = 1;
  vector<string> v;
  while(2000000000 >= n*n){
    stringstream ss;
    ss << (n*n);
    ss>>S;
    v.push_back(S);
    n++;
  }

  for(int i = v.size()-1 ; i >= 0 ; --i){
    if(f(T,v[i])){
      return cout << (T.size() - v[i].size()),0;
    }
  }

  return cout << "-1",0;

  return 0;
}
