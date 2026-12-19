#include <bits/stdc++.h>
using namespace std;


int main(){

  int n,k;
  cin>>n>>k;

  char m[4][n+1];
  for(int i = 0 ; i < 4 ; ++i) for(int j = 0 ; j <= n ; ++j ) m[i][j] = '.';

  if(k%2){// impar

    int ln = 1,l = 1,r = n-2;

    int i;
    for(i = 0 ; i < k/2 && (n-1)*(n-1) > (i+1)*2; i++){
      m[ln][l] = m[ln][r] = '#';
      l++,r--;
      if(l == r){
        ln++,r = n-2, l = 1;
      }
    }

    ln = 1;
    for(i *= 2 ; k > i ;i++) m[ln++][n/2] = '#';


  }else{
    for(int i = 0 ; i < k/2 ; i++){
      m[1][i+1] = m[2][i+1] = '#';
    }
  }
    cout << "YES\n";
    for(int i = 0 ; i < 4 ; ++i, puts("") ) for(int j = 0 ; j < n ; ++j )cout << m[i][j];

  return 0;
}
