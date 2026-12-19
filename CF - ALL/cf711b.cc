#include<bits/stdc++.h>
using namespace std;

long long g[501][501],sumx[501],sumy[501];
int main(){

  int n;cin>>n;
  if(n == 1) return !printf("90\n");
  int x,y;


  for(int i = 0 ; i < n ; ++i){
    sumy[i] = 0;
    for(int j = 0 ; j < n ; ++j){
      cin>>g[i][j];
      sumy[i] += g[i][j];
      if(g[i][j] == 0){
        x = j;
        y = i;
      }
    }
  }
  for(int j = 0 ; j < n ; ++j){
    sumx[j] = 0;
    for(int i = 0 ; i < n ; ++i){
      sumx[j] += g[i][j];
    }
  }

  set<long long> s;
  for(int i = 0 ; i < n ; ++i){
    if(i != y){
      s.insert(sumy[i]);
    }
  }

  if(s.size() != 1) return !printf("-1\n");

  long long py = *s.begin();
  s.clear();

  for(int i = 0 ; i < n ; ++i){
    if(i != x){
      s.insert(sumx[i]);
    }
  }

  if(s.size() != 1) return !printf("-1\n");

  long long px = *s.begin();

  long long xxx = py - sumy[y];

  if(xxx <= 0 || sumx[x]+xxx != px || py != px)  return !printf("-1\n");

  g[y][x] = xxx;

  long long a = 0,b = 0;
  for(int i = 0 ; i < n ; ++i){
    a += g[i][i];
    b += g[i][n-(i+1)];
  }

  if(a!=b || a != px)  return !printf("-1\n");
  cout <<xxx<<'\n';
  return 0;
}
