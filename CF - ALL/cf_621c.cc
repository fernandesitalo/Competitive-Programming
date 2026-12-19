#include <bits/stdc++.h>
using namespace std;


int main(){

  long long n,p;
  cin>>n>>p;
  vector<pair<long long, long long> > v(n,pair<long long, long long> () );
  for(int i = 0 ; i < n ; ++i){
    cin>>v[i].first>>v[i].second;
  }

  double ans = 0;

  for(int i = 0 ; i < n ; ++i){
    int e = (i+1)%n;
    long long ai = v[i].second/p - (v[i].first-1)/p;
    long long ae = v[e].second/p - (v[e].first-1)/p;

    double prob = (1.0 -((v[i].second-v[i].first+1.0-ai)/(double)(v[i].second-v[i].first+1.0)) * ((v[e].second-v[e].first+1.0-ae)/(double)(v[e].second-v[e].first+1.0)) );

    ans += prob*2000.0;

    // ans += prob*((v[i].second-v[i].first+1)*((v[e].second-v[e].first+1)))*2000.0 * prob;
  }

  cout << setprecision(20) << fixed << ans << endl;
  return 0;
}
