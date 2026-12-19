#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> ii;
typedef pair<ii,int> iii;

char g[20][20];
int dx[] = {1,-1,0,0},dy[] = {0,0,-1,1},N;
inline bool check(int y,int x){ return (N > y && N > x && x > -1 && y > -1);}

void paint(int y, int x, char num){
  g[y][x] = num;  queue<iii> q;
  q.push(iii(ii(y,x),num));

  while(!q.empty()){
    y = q.front().first.first;
    x = q.front().first.second;
    num = q.front().second;
    q.pop();
    for(int i = 0 ; i < 4 ; ++i){
      int xx = dx[i]+x,yy = dy[i]+y;
      if(check(yy,xx) && g[yy][xx] == ' '){
        g[yy][xx] = num-1;
        if(num != '1')
        q.push(iii(ii(yy,xx),num-1));
      }
    }
  }
}

int main(){

  int n;cin>>n;
  N = 2*n + 1;
  for(int i = 0 ; i <= N ; ++i) for(int j = 0 ; j <= N ; ++j) g[i][j] = ' ';

  paint(n,n,'0'+n);


  for(int i = 0 ; i < N ; ++i){
    int j = 0;
    for(; j < N && g[i][j] == ' '; ++j){
      if(j) cout << ' ';
      cout << " ";
    }
    for(; j < N && g[i][j] != ' '; ++j){
      if(j) cout << ' ';
      cout << g[i][j];
    }cout << '\n';
  }

  return 0;
}
