#include <bits/stdc++.h>
using namespace std;
#define vai freopen("in","r",stdin);

int dx[] = {-1, 1,-1,1,1,0,-1,0};
int dy[] = {1 ,-1,-1,1,0,1,0,-1};
int L,C;
char field[101][101],s[101];
int check(int l, int c){
  return (L > l && C > c && c >= 0 && l >= 0);
}

int main(){
  vai;
  scanf(" %d %d",&L,&C);
  for(int i = 0 ; i < L ; ++i){
    scanf("%s",s);
    for(int j = 0; j < C ; ++j){
      field[i][j] = s[j];
      if(s[j] == '.') field[i][j] = '0';
    }
  }

  for(int i = 0 ; i < L ; ++i){
    for(int j = 0; j < C ; ++j){
      if(field[i][j] != '*' && field[i][j] != '.'){
        int cont = 0;
        for(int k = 0 ; k < 8 ; ++k){
          int ll = i+dy[k];
          int cc = j+dx[k];
          if(check(ll,cc) && field[ll][cc] == '*') cont++;
        }
        if( ('0'+cont) != field[i][j]){
          return !printf("NO\n");
        }
      }
    }
  }
  return !printf("YES\n");
  return 0;
}
