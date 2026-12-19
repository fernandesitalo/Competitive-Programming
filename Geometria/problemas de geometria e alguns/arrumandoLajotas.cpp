/*
	two pointers + tsp
	
	o quão maximo consigo chegar 2 lajotas uma da outra ? two pointers
	o quao minimo consigo permitar todas afim de fazer a mais curta? tsp
	
*/

#include <bits/stdc++.h>
using namespace std;

typedef long double lf;

struct pt{
  lf x,y;
  pt (lf x,lf y) : x(x),y(y){}
  pt(){}
  pt operator + (const lf s) const{
    return pt(x+s,y);
  }
};

#define inf 0x3f3f3f3f3f3f3f3f
#define pb push_back
#define sz(T_) (int) T_.size()

vector<pt> P[15];
int ini[15];
lf mini[15],maxi[15],tam[15];

lf getX(pt a, pt b, lf Y){
  return (a.y*b.x + a.x*Y - b.x*Y-a.x*b.y)/(a.y-b.y);
}

lf offset = 2e9;
lf H;

lf getVal(int a, int b){
  vector<pt> &A = P[a];
  vector<pt> &B = P[b];

  // separa
  vector<pt> L,R;
  int i,j;
  for(i = ini[a] ; A[i].y < H ; ++i){
    L.pb(A[i]);
  }
  L.pb(A[i]);

  R.pb(B[0]+offset);
  for(i = sz(B)-1 ; B[i].y < H ; --i){
    R.pb(B[i]+offset);
  }
  R.pb(B[i]+offset);
  //

  i = 1;
  j = 0;

  lf ans = min(R[0].x-L[0].x,R.back().x-L.back().x);
  // two pointers
  while(j != sz(R) && i != sz(L)){
    if(L[i].y >= R[j].y){
      ans = min(ans,R[j].x - getX(L[i],L[i-1],R[j].y));
      j++;
    }else{
      ans = min(ans,getX(R[j],R[j-1],L[i].y) - L[i].x);
      i++;
    }
  }
  
  return (tam[a]+tam[b]+ans) -(maxi[b]+offset-mini[a]) ;
}


lf calc[16][16];
lf memo[15][1<<15];
bool vis[15][1<<15];
int OK;
int N;

lf go(int at, int mask){ // tsp
  if(mask == OK) return 0;
  if(vis[at][mask] == 1)return memo[at][mask];
  vis[at][mask] = 1;
  lf &ref = memo[at][mask] = 0;
  for(int i = 0 ; i < N ; ++i){
    if(!(mask&(1<<i))){
      ref = max(ref,go(i,mask|(1<<i)) + calc[at][i]);
    }
  }
  return ref;
}


int main(){
   //freopen("in","r",stdin);

  scanf("%d\n",&N);
  H = 0;

  lf tot = 0;

  for(int i = 0 ; i  < N ; ++i){
    int k;
    scanf("%d",&k);
    lf xx,yy,mi = inf,ma = -inf;
    bool alface = true;
    for(int j = 0 ; j < k ;++j){
      scanf("%Lf%Lf",&xx,&yy);
      H = max(H,yy);
      mi = min(mi,xx);
      ma = max(ma,xx);
      if(yy != 0 && alface) alface = false, ini[i] = j-1;
      P[i].pb(pt(xx,yy));
    }
    mini[i] = mi;
    maxi[i] = ma;
    tam[i] = ma-mi;
    tot += tam[i];
  }

  for(int i = 0 ; i < N ; ++i){
    for(int j = 0 ; j < N ; ++j){
      if(i==j) continue;
      calc[i][j] = getVal(i,j);
    }
  }
  OK = (1<<(N))-1;

  lf parc = 0;
  for(int i = 0 ; i < N ; ++i){
    parc = max(parc,go(i,1<<i));
  }

  printf("%.3Lf\n",(lf)(tot-parc));


  return 0;
}
