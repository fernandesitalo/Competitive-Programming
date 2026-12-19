#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
#define open freopen("in","r",stdin);
#define fast_io cin.sync_with_stdio(0),cin.tie(0);
#define pb push_back
#define sz(a_) (int)a_.size()
#define EPS 1e-8
#define ROP 0
#define inf 0x3f3f3f3f
#define infll 0x3f3f3f3f3f3f3f3fll
#define PI 2*acos(0)
#define deg_to_rad(theta_) (PI*theta_/180.)
#define F first
#define S second
#define endl '\n'
typedef long long ll;
typedef pair<int,int> ii;
typedef vector<int> vi;
int x[111];

int main(){
  fast_io;
  open;
  int n,vb,vs,xx,yy; cin>>n>>vb>>vs;
  for(int i = 0 ; i < n ; ++i) cin>>x[i];
  cin>>xx>>yy;
  int ans = 1;
  double time_ = infll,dist = infll;
  for(int i = 1 ; i < n ; ++i){
    double d = hypot(x[i]-xx,-yy);
    double t = min(d/vb,d/vs);
    if(time_ > t && dist > d){
      ans = i+1;
      time_=t;
      dist = d;
    }
  }
  cout << ans << endl;
  return 0;
}

