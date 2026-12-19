#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e5;
int a[maxn],r[maxn],l[maxn];
int main(){

  int n; // tamanho do array
  cin >> n;
  for(int i = 0 ; i < n ; ++i){
    cin >> a[i];
  }
  stack<int> S;
  for(int i = 0 ; i < n ; ++i){
    while(!S.empty() && a[S.top()] >= a[i]) S.pop();
    if(S.empty()) l[i] = 0;
    else l[i] = S.top()+1;
    S.push(i);
  }

  while(!S.empty()) S.pop();

  for(int i = n-1 ; i >= 0 ; --i){
    while(!S.empty() && a[S.top()] >= a[i]) S.pop();
    if(S.empty()) r[i] = n-1;
    else r[i] = S.top()-1;
    S.push(i);
  }
  // vetor 'l' na posicao i contem ate onde o elemento eh menor p/ ESQUERDA
  // vetor 'r' na posicao i contem ate onde o elemento eh menor p/ DIREITA
  return 0;
}
