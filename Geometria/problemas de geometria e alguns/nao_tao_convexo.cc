#include <bits/stdc++.h>
using namespace std;
typedef long double lf;
typedef long long ll;
#define pi acos(-1)
#define INF 0x3f3f3f3f3f3f3f

#define maxn 300

struct pt{
  ll x,y;
  lf th;
  pt(){}
  pt(ll x,ll y) : x(x),y(y){th = atan2(y,x);th += 0>th?2*pi:0;}
};

inline lf cross(pt a, pt b, pt p){
  return (a.y*p.x)+(a.x*b.y)+(b.x*p.y)-(a.x*p.y)-(b.y*p.x)-(a.y*b.x);
}

int N,B,L;

inline ll Area(vector<pt> P){
  ll A = 0;
  for(int i = 2 ; i < (int) P.size()-1 ; ++i){
    A += fabs(cross(P[0],P[i-1],P[i]));
  }
  return A;
}

vector<pt> MonotoneChain(vector<pt>& P){
  sort(P.begin(),P.end(), [&](const pt a, const pt b) {return (a.x == b.x ? a.y < b.y : a.x < b.x); } );
  vector<pt> ch;
  #define sz(T_)(int) T_.size()
  for(int i = 0 ; i < sz(P) ; ++i){
    while(sz(ch) >= 2 && cross(ch[sz(ch)-1],ch[sz(ch)-2],P[i]) > 0) ch.pop_back();
    ch.push_back(P[i]);
  }
  int casco = ch.size()+1;
  for(int i = sz(P)-1 ; i >= 0 ; --i){
    while(sz(ch) >= casco && cross(ch[sz(ch)-1],ch[sz(ch)-2],P[i]) > 0) ch.pop_back();
    ch.push_back(P[i]);
  }
  return ch;
}

ll areach[maxn][maxn];
pt P0;

void build(vector<pt> & Pts){

  sort(Pts.begin(),Pts.end(),[](const pt &a, const pt &b){return a.th < b.th;});
  int tam = Pts.size();
  for(int i = 0 ; i <= 2*tam ; ++i){
  for(int j = 0 ; j <= 2*tam ; ++j){
    areach[i][j] = INF;
  }}

  for(int i = 0 ; i < tam ; ++i){
    vector<pt> temp;
    temp.push_back(P0);
    temp.push_back(Pts[i]);
    for(int j = i+1 ; j < i + tam ; ++j){
      if(cross(Pts[j%tam],Pts[i],P0) < 0){
        temp.push_back( Pts[j%tam] );
        areach[i][j] = Area(MonotoneChain(temp));
      }
      else 
				break;
    }
  }
}


int vis[maxn][maxn],VIS;
ll memo[maxn][maxn];

ll go(int at, int elasticos){
  if(elasticos == 1) return areach[at][L-1];
  if(at == L) return elasticos == 0?0:INF;
  ll &ref = memo[at][elasticos];
  if(vis[at][elasticos] == VIS) return ref;
  vis[at][elasticos] = VIS;
  ref = INF;
  for(int i = at+1 ; i < L ; ++i){
    if(areach[at][i] != INF) ref = min(ref,go(i+1,elasticos-1)+areach[at][i]);
  }
  return ref;
}

int main(){
  //~ freopen("in","r",stdin);
  vector<pt> v;
  ll xx,yy;
  while(scanf(" %d %d",&B,&N) == 2 && (B || N)){
    v.clear();
    scanf(" %lld %lld",&P0.x,&P0.y);
    for(int i = 1 ; i < N ; ++i){
      scanf(" %lld %lld",&xx,&yy);
      v.push_back(pt(xx-P0.x,yy-P0.y));
    }
    P0.x = P0.y = 0;
    build(v);
    memset(vis,0,sizeof vis);
    ll ans = INF;
    VIS = 0;
    for(int i = 0 ; i < N-1 ; ++i){
      L = i+N-1;
      VIS++;
      ans = min(ans,go(i,B));
    }
    printf("%.2Lf\n",(lf)ans/2.);
  }
  return 0;
}
