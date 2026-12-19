  #include <bits/stdc++.h>
  using namespace std;

  int v[11234];

  int main(){

    // freopen("in","r",stdin);

    int n,l;
    cin>>n>>l;
    for(int i = 0 ; i < n; ++i) cin>>v[i];
    sort(v,v+n);

    double r = max(v[0] - 0 , l - v[n-1]);


    for(int i = 1 ; i < n ; ++i){
      r = max(r,(double)(v[i] - v[i-1])/2.0);
    }

    cout << setprecision(20) << fixed << r << endl;

    return 0;
  }
