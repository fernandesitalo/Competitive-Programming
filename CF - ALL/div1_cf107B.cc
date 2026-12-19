#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> ii;


long double C(int n, int k){
  if(k < 0) return 0;
  long double comb = 1.0;
  for(int i = 1 ; i <= k ;++i){
    comb *= n;
    comb /= i;
    n--;
  }
  return comb;
}

int s[1100];
int main(){
  // freopen("in","r",stdin);
  int n,m,h;
  cin>>n>>m>>h;
  int sum = 0;

  for(int i = 1 ; i <= m ; ++i){
    cin>>s[i];
    sum += s[i];
  }

  if(n > sum) return cout << "-1\n",0;

  long double q = n-1 > (sum-s[h]) ? 0 : C(sum-s[h],n-1);
  long double p = 0;
  for(int i = 1 ; i <= s[h]-1 ; ++i){ // pelo menos i caras alem de Herr wafa
    p += C(s[h]-1,i)*C(sum-s[h],n-(i+1));
  }
  cout << setprecision(10) << fixed << p / (p+q) << '\n';
  return 0;
}
